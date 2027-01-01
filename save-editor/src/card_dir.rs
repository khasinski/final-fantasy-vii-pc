//! `final-fantasy-vii-pc` host memory card folders (`bu00/`, `bu10/` or a folder containing `B*FF7-S01`..`S15`).
//!
//! Each slot file is an 8192-byte `MemcardSaveFile` (`MemcardFileHeader` 0x200 + `SaveWork` 0x10F4 + 0xD0C pad).

use crate::save::{Ff7Save, SaveRegion, SAVE_SIZE};
use anyhow::{anyhow, bail, Context, Result};
use std::fs;
use std::path::{Path, PathBuf};

pub const MC_BLOCK_SIZE: usize = 8192;
pub const MC_HEADER_SIZE: usize = 0x200; // 512 bytes (MemcardFileHeader)

#[derive(Debug, Clone)]
pub struct CardDirEntry {
    pub slot: u8, // 0..14
    pub region: SaveRegion,
    pub filename: String,
    pub path: PathBuf,
}

/// Builds a valid 512-byte PS1 memory-card file header ("SC") for an FF7 save block.
pub fn build_mc_file_header(slot: u8) -> [u8; MC_HEADER_SIZE] {
    let mut hdr = [0u8; MC_HEADER_SIZE];
    hdr[0] = b'S';
    hdr[1] = b'C';
    hdr[2] = 0x11; // 1 icon frame
    hdr[3] = 0x01; // 1 block (8 KiB)
    // Shift-JIS title: "FF7 SAVE XX" in full-width ASCII
    let title = format!("FF7 SAVE {:02}", slot + 1);
    let mut pos = 4;
    for ch in title.chars() {
        if pos + 2 > 0x44 {
            break;
        }
        let sjis: [u8; 2] = match ch {
            '0'..='9' => [0x82, 0x4F + (ch as u8 - b'0')],
            'A'..='Z' => [0x82, 0x60 + (ch as u8 - b'A')],
            ' ' => [0x81, 0x40],
            _ => [0x81, 0x40],
        };
        hdr[pos] = sjis[0];
        hdr[pos + 1] = sjis[1];
        pos += 2;
    }
    hdr
}

/// Packs a `Ff7Save` into an 8192-byte PS1 memory-card block, preserving an existing 512-byte header if supplied.
pub fn pack_mc_block(save: &Ff7Save, existing_block: Option<&[u8]>, slot: u8) -> [u8; MC_BLOCK_SIZE] {
    let mut block = [0u8; MC_BLOCK_SIZE];
    if let Some(prev) = existing_block {
        if prev.len() >= MC_HEADER_SIZE && prev[0] == b'S' && prev[1] == b'C' {
            block[..MC_HEADER_SIZE].copy_from_slice(&prev[..MC_HEADER_SIZE]);
        } else {
            block[..MC_HEADER_SIZE].copy_from_slice(&build_mc_file_header(slot));
        }
    } else {
        block[..MC_HEADER_SIZE].copy_from_slice(&build_mc_file_header(slot));
    }
    block[MC_HEADER_SIZE..MC_HEADER_SIZE + SAVE_SIZE].copy_from_slice(&save.raw);
    block
}

/// Unpacks a `Ff7Save` from an 8192-byte PS1 memory-card block.
pub fn unpack_mc_block(block: &[u8]) -> Result<Ff7Save> {
    if block.len() < MC_HEADER_SIZE + SAVE_SIZE {
        bail!("PS1 memory card block too small: {} bytes", block.len());
    }
    Ff7Save::from_bytes(&block[MC_HEADER_SIZE..MC_HEADER_SIZE + SAVE_SIZE])
}

/// Lists all FF7 save files in a card directory (either directly in `dir`, or inside `dir/bu00` if `dir` is a root).
pub fn list_card_dir_saves(dir: &Path) -> Result<Vec<CardDirEntry>> {
    let scan_dir = resolve_card_dir(dir);
    let mut out = Vec::new();
    if !scan_dir.is_dir() {
        return Ok(out);
    }
    for entry in fs::read_dir(&scan_dir).with_context(|| format!("reading {}", scan_dir.display()))? {
        let entry = entry?;
        let path = entry.path();
        if !path.is_file() {
            continue;
        }
        let Some(name) = path.file_name().and_then(|n| n.to_str()) else {
            continue;
        };
        if let Some((region, slot)) = SaveRegion::detect_from_filename(name) {
            out.push(CardDirEntry {
                slot,
                region,
                filename: name.to_owned(),
                path,
            });
        }
    }
    out.sort_by_key(|e| (e.slot, e.filename.clone()));
    Ok(out)
}

/// If `dir` contains a `bu00` subfolder and no direct FF7 save files, descends into `bu00`.
pub fn resolve_card_dir(dir: &Path) -> PathBuf {
    let bu00 = dir.join("bu00");
    if bu00.is_dir() {
        let has_direct = fs::read_dir(dir)
            .ok()
            .into_iter()
            .flatten()
            .flatten()
            .any(|e| {
                e.file_name()
                    .to_str()
                    .and_then(SaveRegion::detect_from_filename)
                    .is_some()
            });
        if !has_direct {
            return bu00;
        }
    }
    dir.to_path_buf()
}

pub fn find_slot_in_card_dir(dir: &Path, slot: u8) -> Result<CardDirEntry> {
    let saves = list_card_dir_saves(dir)?;
    saves
        .into_iter()
        .find(|e| e.slot == slot)
        .ok_or_else(|| anyhow!("no FF7 save in slot {} inside {}", slot + 1, dir.display()))
}

pub fn read_card_dir_save(dir: &Path, slot: u8) -> Result<(Ff7Save, CardDirEntry)> {
    let entry = find_slot_in_card_dir(dir, slot)?;
    let bytes = fs::read(&entry.path).with_context(|| format!("reading {}", entry.path.display()))?;
    let save = unpack_mc_block(&bytes)?;
    Ok((save, entry))
}

pub fn write_card_dir_save(dir: &Path, slot: u8, region: SaveRegion, save: &mut Ff7Save) -> Result<PathBuf> {
    if slot >= 15 {
        bail!("PS1 memory card slot must be 0..14 (got {})", slot);
    }
    save.finalize();
    let target_dir = resolve_card_dir(dir);
    fs::create_dir_all(&target_dir).with_context(|| format!("creating {}", target_dir.display()))?;
    let path = target_dir.join(region.slot_filename(slot));
    let existing = fs::read(&path).ok();
    let block = pack_mc_block(save, existing.as_deref(), slot);
    fs::write(&path, block).with_context(|| format!("writing {}", path.display()))?;
    Ok(path)
}
