//! Discovery of memory cards and save files, automatic backups (last 40 versions), and formatting helpers.

use crate::card_dir::{list_card_dir_saves, read_card_dir_save, write_card_dir_save};
use crate::ff7_pc::{read_single_save, write_raw_save, write_single_mc_block, PcSaveFile, PC_FILE_SIZE};
use crate::mc_ps1::{Ps1MemCard, PS1_MC_SIZE};
use crate::save::{Ff7Save, SaveRegion, SAVE_SIZE};
use anyhow::{anyhow, Context, Result};
use std::fs;
use std::path::{Path, PathBuf};
use std::time::{SystemTime, UNIX_EPOCH};

const MAX_BACKUPS: usize = 40;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ContainerKind {
    CardDir,
    Ps1Mcr,
    PcFf7,
    SingleBlock,
    RawSave,
}

#[derive(Debug, Clone)]
pub struct DiscoveredSource {
    pub label: String,
    pub path: PathBuf,
    pub kind: ContainerKind,
}

#[derive(Debug, Clone)]
pub struct SlotSummary {
    pub slot: u8,
    pub region: SaveRegion,
    pub leader_name: String,
    pub leader_level: u8,
    pub gil: u32,
    pub play_seconds: u32,
    pub place_name: String,
    pub disc: u8,
    pub checksum_ok: bool,
}

pub fn detect_kind(path: &Path) -> Result<ContainerKind> {
    if path.is_dir() {
        return Ok(ContainerKind::CardDir);
    }
    let meta = fs::metadata(path).with_context(|| format!("reading metadata of {}", path.display()))?;
    let len = meta.len() as usize;
    let ext = path
        .extension()
        .and_then(|e| e.to_str())
        .map(|s| s.to_ascii_lowercase())
        .unwrap_or_default();
    if ext == "ff7" || len == PC_FILE_SIZE {
        return Ok(ContainerKind::PcFf7);
    }
    if matches!(ext.as_str(), "mcr" | "mcd" | "srm" | "mc" | "gme" | "vmp") || len >= PS1_MC_SIZE {
        return Ok(ContainerKind::Ps1Mcr);
    }
    if len == SAVE_SIZE {
        return Ok(ContainerKind::RawSave);
    }
    Ok(ContainerKind::SingleBlock)
}

pub fn list_slots(path: &Path, kind: ContainerKind) -> Result<Vec<SlotSummary>> {
    let mut out = Vec::new();
    match kind {
        ContainerKind::CardDir => {
            for e in list_card_dir_saves(path)? {
                if let Ok((save, _)) = read_card_dir_save(path, e.slot) {
                    out.push(summarize(e.slot, e.region, &save));
                }
            }
        }
        ContainerKind::Ps1Mcr => {
            let mc = Ps1MemCard::open(path)?;
            for e in mc.list_ff7_saves() {
                if let Ok(save) = mc.read_block(e.block) {
                    out.push(summarize(e.slot, e.region, &save));
                }
            }
        }
        ContainerKind::PcFf7 => {
            let pc = PcSaveFile::open(path)?;
            for slot in pc.list_occupied_slots() {
                if let Ok(save) = pc.read_slot(slot) {
                    out.push(summarize(slot, SaveRegion::Usa, &save));
                }
            }
        }
        ContainerKind::SingleBlock | ContainerKind::RawSave => {
            let save = read_single_save(path)?;
            let region = path
                .file_name()
                .and_then(|n| n.to_str())
                .and_then(SaveRegion::detect_from_filename)
                .map(|(r, _)| r)
                .unwrap_or(SaveRegion::Usa);
            out.push(summarize(0, region, &save));
        }
    }
    Ok(out)
}

fn summarize(slot: u8, region: SaveRegion, save: &Ff7Save) -> SlotSummary {
    let lead = save.party_ids()[0] as usize;
    let leader_name = if lead < 9 {
        save.char_name(lead)
    } else {
        "Cloud".into()
    };
    let leader_level = if lead < 9 { save.char_level(lead) } else { 1 };
    SlotSummary {
        slot,
        region,
        leader_name,
        leader_level,
        gil: save.gil(),
        play_seconds: save.play_seconds(),
        place_name: save.place_name(),
        disc: save.disc(),
        checksum_ok: save.checksum_valid(),
    }
}

pub fn load_slot(path: &Path, kind: ContainerKind, slot: u8) -> Result<(Ff7Save, SaveRegion)> {
    match kind {
        ContainerKind::CardDir => {
            let (save, entry) = read_card_dir_save(path, slot)?;
            Ok((save, entry.region))
        }
        ContainerKind::Ps1Mcr => {
            let mc = Ps1MemCard::open(path)?;
            let (save, entry) = mc.read_slot(slot)?;
            Ok((save, entry.region))
        }
        ContainerKind::PcFf7 => {
            let pc = PcSaveFile::open(path)?;
            Ok((pc.read_slot(slot)?, SaveRegion::Usa))
        }
        ContainerKind::SingleBlock | ContainerKind::RawSave => {
            let save = read_single_save(path)?;
            let region = path
                .file_name()
                .and_then(|n| n.to_str())
                .and_then(SaveRegion::detect_from_filename)
                .map(|(r, _)| r)
                .unwrap_or(SaveRegion::Usa);
            Ok((save, region))
        }
    }
}

pub fn save_slot(
    path: &Path,
    kind: ContainerKind,
    slot: u8,
    region: SaveRegion,
    save: &mut Ff7Save,
    make_backup: bool,
) -> Result<()> {
    match kind {
        ContainerKind::CardDir => {
            let resolved = crate::card_dir::resolve_card_dir(path);
            let target = resolved.join(region.slot_filename(slot));
            if make_backup && target.is_file() {
                let _ = create_backup(&target);
            }
            write_card_dir_save(path, slot, region, save)?;
        }
        ContainerKind::Ps1Mcr => {
            if make_backup && path.is_file() {
                let _ = create_backup(path);
            }
            let mut mc = if path.is_file() {
                Ps1MemCard::open(path)?
            } else {
                Ps1MemCard::empty()
            };
            mc.write_slot(slot, region, save)?;
            mc.save_to_file(path)?;
        }
        ContainerKind::PcFf7 => {
            if make_backup && path.is_file() {
                let _ = create_backup(path);
            }
            let mut pc = if path.is_file() {
                PcSaveFile::open(path)?
            } else {
                PcSaveFile::empty()
            };
            pc.write_slot(slot, save)?;
            pc.save_to_file(path)?;
        }
        ContainerKind::SingleBlock => {
            if make_backup && path.is_file() {
                let _ = create_backup(path);
            }
            write_single_mc_block(path, slot, save)?;
        }
        ContainerKind::RawSave => {
            if make_backup && path.is_file() {
                let _ = create_backup(path);
            }
            write_raw_save(path, save)?;
        }
    }
    Ok(())
}

/// Auto-discovers `final-fantasy-vii-pc` memory card folders and common emulator cards.
pub fn discover_sources() -> Vec<DiscoveredSource> {
    let mut found = Vec::new();
    let mut push_if_exists = |label: String, path: PathBuf, kind: ContainerKind| {
        if path.exists() && !found.iter().any(|s: &DiscoveredSource| s.path == path) {
            found.push(DiscoveredSource { label, path, kind });
        }
    };

    // 1. FF7_CARDS env var
    if let Ok(env_dir) = std::env::var("FF7_CARDS") {
        let p = PathBuf::from(env_dir);
        if p.join("bu00").is_dir() {
            push_if_exists("FF7 PC — Card 1 (FF7_CARDS/bu00)".into(), p.join("bu00"), ContainerKind::CardDir);
        } else {
            push_if_exists("FF7 PC — Cards (FF7_CARDS)".into(), p, ContainerKind::CardDir);
        }
    }

    // 2. Local portable memory-cards/bu00..bu10
    if let Ok(cwd) = std::env::current_dir() {
        for rel in ["memory-cards/bu00", "memory-cards/bu10", "bu00", "bu10"] {
            let p = cwd.join(rel);
            if p.is_dir() {
                push_if_exists(format!("Local ({rel})"), p, ContainerKind::CardDir);
            }
        }
    }

    // 3. OS-standard user data folders (macOS / Linux / Windows)
    let home = std::env::var_os("HOME")
        .or_else(|| std::env::var_os("USERPROFILE"))
        .map(PathBuf::from);
    if let Some(home) = home {
        let port_roots = [
            home.join("Library/Application Support/final-fantasy-vii-pc/memory-cards"),
            home.join("Library/Application Support/Final Fantasy VII/memory-cards"),
            home.join(".local/share/final-fantasy-vii-pc/memory-cards"),
            home.join("AppData/Roaming/final-fantasy-vii-pc/memory-cards"),
        ];
        for root in port_roots {
            for (slot_name, label) in [("bu00", "FF7 PC — Memory Card 1"), ("bu10", "FF7 PC — Memory Card 2")] {
                let p = root.join(slot_name);
                if p.is_dir() {
                    push_if_exists(label.into(), p, ContainerKind::CardDir);
                }
            }
        }

        // DuckStation memory cards
        for ds in [
            home.join("Library/Application Support/DuckStation/memcards"),
            home.join(".local/share/duckstation/memcards"),
            home.join("Documents/DuckStation/memcards"),
        ] {
            if let Ok(rd) = fs::read_dir(&ds) {
                for entry in rd.flatten() {
                    let p = entry.path();
                    if p.is_file() {
                        if let Some(ext) = p.extension().and_then(|e| e.to_str()) {
                            if matches!(ext.to_ascii_lowercase().as_str(), "mcd" | "mcr") {
                                let name = p.file_name().unwrap_or_default().to_string_lossy();
                                push_if_exists(format!("DuckStation ({name})"), p, ContainerKind::Ps1Mcr);
                            }
                        }
                    }
                }
            }
        }
    }

    found
}

pub fn backup_dir() -> PathBuf {
    let base = std::env::var_os("HOME")
        .or_else(|| std::env::var_os("USERPROFILE"))
        .map(PathBuf::from)
        .unwrap_or_else(|| PathBuf::from("."));
    #[cfg(target_os = "macos")]
    {
        base.join("Library/Application Support/ff7-save-editor/backups")
    }
    #[cfg(target_os = "windows")]
    {
        base.join("AppData/Roaming/ff7-save-editor/backups")
    }
    #[cfg(not(any(target_os = "macos", target_os = "windows")))]
    {
        base.join(".local/share/ff7-save-editor/backups")
    }
}

pub fn create_backup(src: &Path) -> Result<PathBuf> {
    let dir = backup_dir();
    fs::create_dir_all(&dir)?;
    let ts = SystemTime::now().duration_since(UNIX_EPOCH).unwrap_or_default().as_secs();
    let stem = src.file_name().and_then(|n| n.to_str()).unwrap_or("save");
    let dst = dir.join(format!("{ts}_{stem}.bak"));
    fs::copy(src, &dst)?;
    prune_backups(&dir);
    Ok(dst)
}

fn prune_backups(dir: &Path) {
    let Ok(rd) = fs::read_dir(dir) else {
        return;
    };
    let mut files: Vec<PathBuf> = rd.flatten().map(|e| e.path()).filter(|p| p.is_file()).collect();
    files.sort();
    while files.len() > MAX_BACKUPS {
        if let Some(old) = files.first().cloned() {
            let _ = fs::remove_file(old);
            files.remove(0);
        }
    }
}

pub fn list_backups() -> Vec<PathBuf> {
    let dir = backup_dir();
    let Ok(rd) = fs::read_dir(&dir) else {
        return Vec::new();
    };
    let mut files: Vec<PathBuf> = rd.flatten().map(|e| e.path()).filter(|p| p.is_file()).collect();
    files.sort();
    files.reverse();
    files
}

pub fn restore_backup(bak: &Path, dst: &Path) -> Result<()> {
    if !bak.is_file() {
        return Err(anyhow!("backup file not found: {}", bak.display()));
    }
    fs::copy(bak, dst).with_context(|| format!("restoring {} to {}", bak.display(), dst.display()))?;
    Ok(())
}

pub fn thousands(n: u64) -> String {
    let s = n.to_string();
    let mut out = String::with_capacity(s.len() + s.len() / 3);
    for (i, ch) in s.chars().enumerate() {
        if i > 0 && (s.len() - i) % 3 == 0 {
            out.push(',');
        }
        out.push(ch);
    }
    out
}
