//! PlayStation 1 Memory Card 128 KiB image reader/writer (`.mcr`, `.mcd`, `.srm`, `.mc`, `.gme`).
//!
//! Layout:
//! - Block 0 (8192 B):
//!   - Frame 0 (128 B): "MC" header + XOR checksum at 0x7F
//!   - Frames 1..15 (128 B each): directory entries for blocks 1..15
//!     - 0x00..0x04: state (0x51 = single-block in use, 0xA0 = free)
//!     - 0x04..0x08: size in bytes (u32 LE, 8192)
//!     - 0x08..0x0A: next block (0xFFFF = none)
//!     - 0x0A..0x1F: product/save filename (ASCII, NUL-padded, e.g. `BASCUS-94163FF7-S01`)
//!     - 0x7F: XOR checksum of bytes 0x00..0x7E
//! - Blocks 1..15 (8192 B each): `MemcardSaveFile` blocks.
//! - `.gme` (DexDrive) prepends a 3904-byte header before the 128 KiB image.

use crate::card_dir::{pack_mc_block, unpack_mc_block, MC_BLOCK_SIZE};
use crate::save::{Ff7Save, SaveRegion};
use anyhow::{anyhow, bail, Context, Result};
use std::fs;
use std::path::Path;

pub const PS1_MC_SIZE: usize = 128 * 1024; // 131,072 bytes (16 blocks x 8192)
pub const GME_HEADER_SIZE: usize = 3904;

#[derive(Debug, Clone)]
pub struct Ps1McEntry {
    pub block: u8, // 0..14 (corresponding to physical blocks 1..15)
    pub slot: u8,  // FF7 slot number 0..14
    pub region: SaveRegion,
    pub filename: String,
}

#[derive(Debug, Clone)]
pub struct Ps1MemCard {
    pub gme_header: Option<Vec<u8>>,
    pub data: Vec<u8>, // 131,072 bytes
}

fn frame_xor(frame: &[u8]) -> u8 {
    frame[..127].iter().fold(0u8, |acc, &b| acc ^ b)
}

impl Ps1MemCard {
    pub fn empty() -> Self {
        let mut data = vec![0u8; PS1_MC_SIZE];
        data[0] = b'M';
        data[1] = b'C';
        data[127] = frame_xor(&data[0..128]);
        for i in 1..=15 {
            let off = i * 128;
            data[off] = 0xA0; // free
            data[off + 8] = 0xFF;
            data[off + 9] = 0xFF;
            data[off + 127] = frame_xor(&data[off..off + 128]);
        }
        Self { gme_header: None, data }
    }

    pub fn open(path: &Path) -> Result<Self> {
        let raw = fs::read(path).with_context(|| format!("reading {}", path.display()))?;
        Self::from_bytes(&raw)
    }

    pub fn from_bytes(raw: &[u8]) -> Result<Self> {
        if raw.len() >= GME_HEADER_SIZE + PS1_MC_SIZE && &raw[..12] == b"123-456-STD\0" {
            let gme_header = Some(raw[..GME_HEADER_SIZE].to_vec());
            let data = raw[GME_HEADER_SIZE..GME_HEADER_SIZE + PS1_MC_SIZE].to_vec();
            return Ok(Self { gme_header, data });
        }
        if raw.len() < PS1_MC_SIZE {
            bail!("PS1 memory card image too small: {} bytes (expected {})", raw.len(), PS1_MC_SIZE);
        }
        if raw[0] != b'M' || raw[1] != b'C' {
            bail!("Not a valid PS1 memory card image (missing 'MC' header)");
        }
        Ok(Self {
            gme_header: None,
            data: raw[..PS1_MC_SIZE].to_vec(),
        })
    }

    pub fn save_to_file(&self, path: &Path) -> Result<()> {
        let mut out = Vec::with_capacity(self.gme_header.as_ref().map_or(0, |h| h.len()) + PS1_MC_SIZE);
        if let Some(hdr) = &self.gme_header {
            out.extend_from_slice(hdr);
        }
        out.extend_from_slice(&self.data);
        fs::write(path, out).with_context(|| format!("writing {}", path.display()))
    }

    pub fn list_ff7_saves(&self) -> Vec<Ps1McEntry> {
        let mut out = Vec::new();
        for idx in 0..15u8 {
            let off = (idx as usize + 1) * 128;
            let state = self.data[off];
            if state != 0x51 {
                continue;
            }
            let name_bytes = &self.data[off + 10..off + 31];
            let end = name_bytes.iter().position(|&b| b == 0).unwrap_or(name_bytes.len());
            let name = String::from_utf8_lossy(&name_bytes[..end]).into_owned();
            if let Some((region, slot)) = SaveRegion::detect_from_filename(&name) {
                out.push(Ps1McEntry {
                    block: idx,
                    slot,
                    region,
                    filename: name,
                });
            }
        }
        out
    }

    pub fn read_block(&self, block: u8) -> Result<Ff7Save> {
        if block >= 15 {
            bail!("invalid PS1 MC block {}", block);
        }
        let start = (block as usize + 1) * MC_BLOCK_SIZE;
        unpack_mc_block(&self.data[start..start + MC_BLOCK_SIZE])
    }

    pub fn find_by_slot(&self, slot: u8) -> Option<Ps1McEntry> {
        self.list_ff7_saves().into_iter().find(|e| e.slot == slot)
    }

    pub fn read_slot(&self, slot: u8) -> Result<(Ff7Save, Ps1McEntry)> {
        let entry = self
            .find_by_slot(slot)
            .ok_or_else(|| anyhow!("no FF7 save in slot {} on PS1 memory card", slot + 1))?;
        let save = self.read_block(entry.block)?;
        Ok((save, entry))
    }

    /// Writes `save` into `slot` (0..14), reusing its existing block if present or picking a free block.
    pub fn write_slot(&mut self, slot: u8, region: SaveRegion, save: &mut Ff7Save) -> Result<u8> {
        if slot >= 15 {
            bail!("invalid FF7 slot {}", slot);
        }
        save.finalize();
        let target_block = if let Some(existing) = self.find_by_slot(slot) {
            existing.block
        } else {
            // Prefer the matching physical block if free, else any free block.
            let pref_off = (slot as usize + 1) * 128;
            if self.data[pref_off] == 0xA0 || self.data[pref_off] == 0x00 {
                slot
            } else {
                (0..15u8)
                    .find(|&b| {
                        let st = self.data[(b as usize + 1) * 128];
                        st == 0xA0 || st == 0x00
                    })
                    .ok_or_else(|| anyhow!("PS1 memory card is full (all 15 blocks in use)"))?
            }
        };

        let start = (target_block as usize + 1) * MC_BLOCK_SIZE;
        let existing = self.data[start..start + MC_BLOCK_SIZE].to_vec();
        let packed = pack_mc_block(save, Some(&existing), slot);
        self.data[start..start + MC_BLOCK_SIZE].copy_from_slice(&packed);

        // Update directory frame for this block
        let dir_off = (target_block as usize + 1) * 128;
        let frame = &mut self.data[dir_off..dir_off + 128];
        frame.fill(0);
        frame[0] = 0x51; // first & only block in use
        frame[4..8].copy_from_slice(&(MC_BLOCK_SIZE as u32).to_le_bytes());
        frame[8] = 0xFF;
        frame[9] = 0xFF;
        let fname = region.slot_filename(slot);
        let fbytes = fname.as_bytes();
        let copy_len = fbytes.len().min(20);
        frame[10..10 + copy_len].copy_from_slice(&fbytes[..copy_len]);
        frame[127] = frame_xor(frame);
        Ok(target_block)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn ps1_mc_roundtrip() {
        let mut mc = Ps1MemCard::empty();
        let mut save = Ff7Save::blank();
        save.set_gil(777_777);
        save.set_char_name(0, "Tifa");
        let blk = mc.write_slot(2, SaveRegion::Pal, &mut save).unwrap();
        assert_eq!(blk, 2);

        let parsed = Ps1MemCard::from_bytes(&mc.data).unwrap();
        let entries = parsed.list_ff7_saves();
        assert_eq!(entries.len(), 1);
        assert_eq!(entries[0].slot, 2);
        assert_eq!(entries[0].region, SaveRegion::Pal);
        assert_eq!(entries[0].filename, "BESCES-00867FF7-S03");
        let (loaded, _) = parsed.read_slot(2).unwrap();
        assert!(loaded.checksum_valid());
        assert_eq!(loaded.gil(), 777_777);
        assert_eq!(loaded.char_name(0), "Tifa");
    }
}
