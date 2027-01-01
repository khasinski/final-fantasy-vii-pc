//! Final Fantasy VII PC 1998 / Steam (`save00.ff7`..`save09.ff7`), `.mcs`, and raw `SaveWork` (4340 B) formats.
//!
//! PC `.ff7` container layout:
//! - 9-byte header: `[0x71, 0x73, 0x27, 0x06, 0x00, ...]` (or 9 zero bytes)
//! - 15 consecutive `SaveWork` slots (15 x 4340 = 65,100 bytes), total 65,109 bytes.

use crate::card_dir::{pack_mc_block, unpack_mc_block, MC_BLOCK_SIZE};
use crate::save::{Ff7Save, SAVE_SIZE};
use anyhow::{anyhow, bail, Context, Result};
use std::fs;
use std::path::Path;

pub const PC_HEADER_SIZE: usize = 9;
pub const PC_SLOTS: usize = 15;
pub const PC_FILE_SIZE: usize = PC_HEADER_SIZE + PC_SLOTS * SAVE_SIZE; // 65,109 bytes
pub const MCS_HEADER_SIZE: usize = 128;

#[derive(Debug, Clone)]
pub struct PcSaveFile {
    pub data: Vec<u8>, // 65,109 bytes
}

impl PcSaveFile {
    pub fn empty() -> Self {
        let mut data = vec![0u8; PC_FILE_SIZE];
        data[0..4].copy_from_slice(&[0x71, 0x73, 0x27, 0x06]);
        Self { data }
    }

    pub fn open(path: &Path) -> Result<Self> {
        let raw = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
        if raw.len() < PC_FILE_SIZE {
            bail!("PC .ff7 file too small: {} bytes (expected {})", raw.len(), PC_FILE_SIZE);
        }
        Ok(Self { data: raw[..PC_FILE_SIZE].to_vec() })
    }

    pub fn save_to_file(&self, path: &Path) -> Result<()> {
        fs::write(path, &self.data).with_context(|| format!("writing {}", path.display()))
    }

    pub fn slot_occupied(&self, slot: u8) -> bool {
        if (slot as usize) >= PC_SLOTS {
            return false;
        }
        let off = PC_HEADER_SIZE + (slot as usize) * SAVE_SIZE;
        let slice = &self.data[off..off + SAVE_SIZE];
        // A non-empty FF7 slot has a non-zero checksum or non-zero leader level.
        slice[0..4] != [0, 0, 0, 0] || slice[4] != 0
    }

    pub fn list_occupied_slots(&self) -> Vec<u8> {
        (0..PC_SLOTS as u8).filter(|&s| self.slot_occupied(s)).collect()
    }

    pub fn read_slot(&self, slot: u8) -> Result<Ff7Save> {
        if (slot as usize) >= PC_SLOTS {
            bail!("PC .ff7 slot must be 0..14 (got {})", slot);
        }
        let off = PC_HEADER_SIZE + (slot as usize) * SAVE_SIZE;
        Ff7Save::from_bytes(&self.data[off..off + SAVE_SIZE])
    }

    pub fn write_slot(&mut self, slot: u8, save: &mut Ff7Save) -> Result<()> {
        if (slot as usize) >= PC_SLOTS {
            bail!("PC .ff7 slot must be 0..14 (got {})", slot);
        }
        save.finalize();
        let off = PC_HEADER_SIZE + (slot as usize) * SAVE_SIZE;
        self.data[off..off + SAVE_SIZE].copy_from_slice(&save.raw);
        Ok(())
    }
}

/// Reads a single-slot file: raw 4340 B `SaveWork`, 8192 B PS1 block, or 8320 B `.mcs`.
pub fn read_single_save(path: &Path) -> Result<Ff7Save> {
    let raw = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
    if raw.len() == SAVE_SIZE {
        return Ff7Save::from_bytes(&raw);
    }
    if raw.len() == MC_BLOCK_SIZE {
        return unpack_mc_block(&raw);
    }
    if raw.len() == MCS_HEADER_SIZE + MC_BLOCK_SIZE {
        return unpack_mc_block(&raw[MCS_HEADER_SIZE..]);
    }
    Err(anyhow!(
        "unrecognized single save size {} bytes in {} (expected {}, {}, or {})",
        raw.len(),
        path.display(),
        SAVE_SIZE,
        MC_BLOCK_SIZE,
        MCS_HEADER_SIZE + MC_BLOCK_SIZE
    ))
}

pub fn write_raw_save(path: &Path, save: &mut Ff7Save) -> Result<()> {
    save.finalize();
    fs::write(path, save.raw).with_context(|| format!("writing {}", path.display()))
}

pub fn write_single_mc_block(path: &Path, slot: u8, save: &mut Ff7Save) -> Result<()> {
    save.finalize();
    let existing = fs::read(path).ok();
    let block = pack_mc_block(save, existing.as_deref(), slot);
    fs::write(path, block).with_context(|| format!("writing {}", path.display()))
}
