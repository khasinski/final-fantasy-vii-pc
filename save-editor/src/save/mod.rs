//! Final Fantasy VII `SaveWork` (0x10F4 = 4340 bytes) binary model, checksum, and high-level editing.
//!
//! Offsets match `include/PREVIEWS/game.h` (`SaveHeader`, `SavePartyMember`, `SaveWork`) 1:1.

pub mod tables;
pub mod text;

use anyhow::{bail, Result};
use serde::{Deserialize, Serialize};
pub use tables::*;
pub use text::{decode_ff7_text, encode_ff7_text};

pub const SAVE_SIZE: usize = 0x10F4; // 4340 bytes
pub const NUM_CHARACTERS: usize = 9;
pub const MAX_INVENTORY: usize = 320;
pub const MAX_MATERIA: usize = 200;

const OFF_HEADER: usize = 0x0000;
const OFF_PARTY_MEMBERS: usize = 0x0054;
const PARTY_MEMBER_STRIDE: usize = 0x84;
const OFF_PARTY_IDS: usize = 0x04F8;
const OFF_INVENTORY: usize = 0x04FC;
const OFF_MATERIA: usize = 0x077C;
const OFF_GIL: usize = 0x0B7C;
const OFF_TIME: usize = 0x0B80;
const OFF_CURRENT_MODULE: usize = 0x0B94;
const OFF_LOCATION_ID: usize = 0x0B96;
const OFF_FIELD_X: usize = 0x0B9A;
const OFF_FIELD_Y: usize = 0x0B9C;
const OFF_FIELD_TRIANGLE: usize = 0x0B9E;
const OFF_FIELD_DIR: usize = 0x0BA0;
const OFF_BANK1: usize = 0x0BA4; // plot progression at +0x00 (u16)
const OFF_BANK3: usize = 0x0DA4; // Gold Saucer GP at +0x16 (u16)
const OFF_BANK4: usize = 0x0EA4; // BANK4_DISC_NUMBER at +0x00 (u8)
const OFF_PHS_LOCK: usize = 0x10A4;
const OFF_PHS_VIS: usize = 0x10A6;
const OFF_BATTLE_SPEED: usize = 0x10D8;
const OFF_BATTLE_MSG_SPEED: usize = 0x10D9;
const OFF_CONFIG: usize = 0x10DA;
const OFF_FIELD_MSG_SPEED: usize = 0x10EC;

/// Exact FF7 `SaveCalcChecksum` from `src/PREVIEWS/overlays/savemenu/savemenu.c:569`.
pub fn calc_checksum(data: &[u8]) -> u32 {
    let mut sum: u32 = 0xFFFF;
    for &b in data {
        sum ^= (b as u32) << 8;
        for _ in 0..8 {
            if (sum & 0x8000) != 0 {
                sum = ((sum << 1) ^ 0x1021) & 0xFFFF;
            } else {
                sum = (sum << 1) & 0xFFFF;
            }
        }
    }
    (!sum) & 0xFFFF
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Ff7Save {
    pub raw: [u8; SAVE_SIZE],
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub struct InvSlot {
    pub id: u16,
    pub qty: u8,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub struct MateriaSlot {
    pub id: u8,
    pub ap: u32,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct CharacterSnapshot {
    pub index: usize,
    pub name: String,
    pub level: u8,
    pub exp: u32,
    pub hp_cur: u16,
    pub hp_max: u16,
    pub hp_base: u16,
    pub mp_cur: u16,
    pub mp_max: u16,
    pub mp_base: u16,
    pub stats: [u8; 6],
    pub bonuses: [u8; 6],
    pub limit_level: u8,
    pub limit_charge: u8,
    pub limit_learn: u16,
    pub kill_count: u16,
    pub weapon: u8,
    pub armor: u8,
    pub accessory: u8,
    pub back_row: bool,
    pub status_flags: u8,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SaveSnapshotJson {
    pub gil: u32,
    pub play_seconds: u32,
    pub disc: u8,
    pub plot_progression: u16,
    pub gp: u16,
    pub current_module: u16,
    pub current_location_id: u16,
    pub place_name: String,
    pub party_ids: [u8; 3],
    pub phs_visibility: u16,
    pub phs_locking: u16,
    pub menu_colors: [[u8; 3]; 4],
    pub characters: Vec<CharacterSnapshot>,
    pub inventory: Vec<(usize, InvSlot)>,
    pub materia: Vec<(usize, MateriaSlot)>,
}

impl Ff7Save {
    pub fn from_bytes(bytes: &[u8]) -> Result<Self> {
        if bytes.len() < SAVE_SIZE {
            bail!("FF7 save data too short: {} bytes (expected {})", bytes.len(), SAVE_SIZE);
        }
        let mut raw = [0u8; SAVE_SIZE];
        raw.copy_from_slice(&bytes[..SAVE_SIZE]);
        Ok(Self { raw })
    }

    /// Creates a clean blank valid save (useful for tests and scratch saves).
    pub fn blank() -> Self {
        let mut s = Self { raw: [0u8; SAVE_SIZE] };
        // Default FF7 classic blue window gradient
        s.set_menu_colors([[0, 0, 176], [0, 0, 128], [0, 0, 80], [0, 0, 32]]);
        s.set_party_ids([0, 0xFF, 0xFF]);
        for i in 0..NUM_CHARACTERS {
            let base = OFF_PARTY_MEMBERS + i * PARTY_MEMBER_STRIDE;
            s.raw[base] = i as u8;
            s.set_char_name(i, CHARACTER_NAMES[i]);
            s.set_char_level(i, 7);
            s.set_char_hp(i, 314, 314, 314);
            s.set_char_mp(i, 54, 54, 54);
            s.set_char_stats(i, [20, 16, 19, 17, 16, 14]);
            s.set_char_limit_level(i, 1);
            s.set_char_limit_learn(i, 1);
            s.set_char_weapon(i, *character_weapon_range(i).start());
            s.set_char_accessory(i, 0xFF);
            s.set_char_back_row(i, false);
            for slot in 0..8 {
                s.set_char_weapon_materia(i, slot, None);
                s.set_char_armor_materia(i, slot, None);
            }
        }
        for i in 0..MAX_INVENTORY {
            s.set_inventory_slot(i, None);
        }
        for i in 0..MAX_MATERIA {
            s.set_materia_slot(i, None);
        }
        s.set_disc(1);
        s.set_current_module(1);
        s.set_location_id(116);
        s.set_place_name("Sector 1 Station");
        s.set_phs_visibility(1);
        s.set_battle_speed(128);
        s.set_battle_msg_speed(128);
        s.set_field_msg_speed(128);
        s.finalize();
        s
    }

    pub fn stored_checksum(&self) -> u32 {
        self.u32(OFF_HEADER)
    }

    pub fn computed_checksum(&self) -> u32 {
        calc_checksum(&self.raw[4..SAVE_SIZE])
    }

    pub fn checksum_valid(&self) -> bool {
        self.stored_checksum() == self.computed_checksum()
    }

    /// Synchronizes `SaveHeader` (preview shown on the Load screen) with live fields and recomputes the checksum.
    pub fn finalize(&mut self) {
        let party = self.party_ids();
        let lead = party[0] as usize;
        if lead < NUM_CHARACTERS {
            self.raw[0x04] = self.char_level(lead);
            self.raw[0x05] = party[0];
            self.raw[0x06] = party[1];
            self.raw[0x07] = party[2];
            let name = encode_ff7_text(&self.char_name(lead), 16);
            self.raw[0x08..0x18].copy_from_slice(&name);
            let (hp, hp_max, _) = self.char_hp(lead);
            let (mp, mp_max, _) = self.char_mp(lead);
            self.set_u16(0x18, hp);
            self.set_u16(0x1A, hp_max);
            self.set_u16(0x1C, mp);
            self.set_u16(0x1E, mp_max);
        }
        let gil = self.gil();
        let time = self.play_seconds();
        self.set_u32(0x20, gil);
        self.set_u32(0x24, time);
        let crc = self.computed_checksum();
        self.set_u32(0x00, crc);
    }

    // ---- Low-level helpers ----
    fn u16(&self, off: usize) -> u16 {
        u16::from_le_bytes([self.raw[off], self.raw[off + 1]])
    }
    fn i16(&self, off: usize) -> i16 {
        i16::from_le_bytes([self.raw[off], self.raw[off + 1]])
    }
    fn u32(&self, off: usize) -> u32 {
        u32::from_le_bytes([self.raw[off], self.raw[off + 1], self.raw[off + 2], self.raw[off + 3]])
    }
    fn set_u16(&mut self, off: usize, v: u16) {
        self.raw[off..off + 2].copy_from_slice(&v.to_le_bytes());
    }
    fn set_i16(&mut self, off: usize, v: i16) {
        self.raw[off..off + 2].copy_from_slice(&v.to_le_bytes());
    }
    fn set_u32(&mut self, off: usize, v: u32) {
        self.raw[off..off + 4].copy_from_slice(&v.to_le_bytes());
    }

    // ---- Global fields ----
    pub fn gil(&self) -> u32 {
        self.u32(OFF_GIL)
    }
    pub fn set_gil(&mut self, v: u32) {
        self.set_u32(OFF_GIL, v.min(999_999_999));
    }

    pub fn play_seconds(&self) -> u32 {
        self.u32(OFF_TIME)
    }
    pub fn set_play_seconds(&mut self, v: u32) {
        self.set_u32(OFF_TIME, v);
    }

    pub fn place_name(&self) -> String {
        decode_ff7_text(&self.raw[0x28..0x48])
    }
    pub fn set_place_name(&mut self, name: &str) {
        let enc = encode_ff7_text(name, 0x20);
        self.raw[0x28..0x48].copy_from_slice(&enc);
    }

    pub fn menu_colors(&self) -> [[u8; 3]; 4] {
        let mut out = [[0u8; 3]; 4];
        for i in 0..4 {
            out[i] = [self.raw[0x48 + i * 3], self.raw[0x48 + i * 3 + 1], self.raw[0x48 + i * 3 + 2]];
        }
        out
    }
    pub fn set_menu_colors(&mut self, colors: [[u8; 3]; 4]) {
        for i in 0..4 {
            self.raw[0x48 + i * 3..0x48 + i * 3 + 3].copy_from_slice(&colors[i]);
        }
    }

    pub fn party_ids(&self) -> [u8; 3] {
        [self.raw[OFF_PARTY_IDS], self.raw[OFF_PARTY_IDS + 1], self.raw[OFF_PARTY_IDS + 2]]
    }
    pub fn set_party_ids(&mut self, ids: [u8; 3]) {
        self.raw[OFF_PARTY_IDS..OFF_PARTY_IDS + 3].copy_from_slice(&ids);
    }

    pub fn current_module(&self) -> u16 {
        self.u16(OFF_CURRENT_MODULE)
    }
    pub fn set_current_module(&mut self, v: u16) {
        self.set_u16(OFF_CURRENT_MODULE, v);
    }

    pub fn location_id(&self) -> u16 {
        self.u16(OFF_LOCATION_ID)
    }
    pub fn set_location_id(&mut self, v: u16) {
        self.set_u16(OFF_LOCATION_ID, v);
    }

    pub fn field_pos(&self) -> (i16, i16, u16, u8) {
        (self.i16(OFF_FIELD_X), self.i16(OFF_FIELD_Y), self.u16(OFF_FIELD_TRIANGLE), self.raw[OFF_FIELD_DIR])
    }
    pub fn set_field_pos(&mut self, x: i16, y: i16, tri: u16, dir: u8) {
        self.set_i16(OFF_FIELD_X, x);
        self.set_i16(OFF_FIELD_Y, y);
        self.set_u16(OFF_FIELD_TRIANGLE, tri);
        self.raw[OFF_FIELD_DIR] = dir;
    }

    pub fn disc(&self) -> u8 {
        self.raw[OFF_BANK4]
    }
    pub fn set_disc(&mut self, disc: u8) {
        self.raw[OFF_BANK4] = disc.clamp(1, 3);
    }

    pub fn plot_progression(&self) -> u16 {
        self.u16(OFF_BANK1)
    }
    pub fn set_plot_progression(&mut self, v: u16) {
        self.set_u16(OFF_BANK1, v);
    }

    pub fn gp(&self) -> u16 {
        self.u16(OFF_BANK3 + 0x16)
    }
    pub fn set_gp(&mut self, v: u16) {
        self.set_u16(OFF_BANK3 + 0x16, v.min(10_000));
    }

    pub fn phs_locking(&self) -> u16 {
        self.u16(OFF_PHS_LOCK)
    }
    pub fn set_phs_locking(&mut self, v: u16) {
        self.set_u16(OFF_PHS_LOCK, v);
    }
    pub fn phs_visibility(&self) -> u16 {
        self.u16(OFF_PHS_VIS)
    }
    pub fn set_phs_visibility(&mut self, v: u16) {
        self.set_u16(OFF_PHS_VIS, v);
    }

    pub fn battle_speed(&self) -> u8 {
        self.raw[OFF_BATTLE_SPEED]
    }
    pub fn set_battle_speed(&mut self, v: u8) {
        self.raw[OFF_BATTLE_SPEED] = v;
    }
    pub fn battle_msg_speed(&self) -> u8 {
        self.raw[OFF_BATTLE_MSG_SPEED]
    }
    pub fn set_battle_msg_speed(&mut self, v: u8) {
        self.raw[OFF_BATTLE_MSG_SPEED] = v;
    }
    pub fn field_msg_speed(&self) -> u8 {
        self.raw[OFF_FIELD_MSG_SPEED]
    }
    pub fn set_field_msg_speed(&mut self, v: u8) {
        self.raw[OFF_FIELD_MSG_SPEED] = v;
    }
    pub fn config(&self) -> u16 {
        self.u16(OFF_CONFIG)
    }
    pub fn set_config(&mut self, v: u16) {
        self.set_u16(OFF_CONFIG, v);
    }

    // ---- Characters (0..9) ----
    fn cbase(i: usize) -> usize {
        OFF_PARTY_MEMBERS + i.min(NUM_CHARACTERS - 1) * PARTY_MEMBER_STRIDE
    }

    pub fn char_name(&self, i: usize) -> String {
        let b = Self::cbase(i);
        decode_ff7_text(&self.raw[b + 0x10..b + 0x1C])
    }
    pub fn set_char_name(&mut self, i: usize, name: &str) {
        let b = Self::cbase(i);
        let enc = encode_ff7_text(name, 12);
        self.raw[b + 0x10..b + 0x1C].copy_from_slice(&enc);
    }

    pub fn char_level(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x01]
    }
    pub fn set_char_level(&mut self, i: usize, lv: u8) {
        self.raw[Self::cbase(i) + 0x01] = lv.clamp(1, 99);
    }

    pub fn char_stats(&self, i: usize) -> [u8; 6] {
        let b = Self::cbase(i) + 0x02;
        [self.raw[b], self.raw[b + 1], self.raw[b + 2], self.raw[b + 3], self.raw[b + 4], self.raw[b + 5]]
    }
    pub fn set_char_stats(&mut self, i: usize, stats: [u8; 6]) {
        let b = Self::cbase(i) + 0x02;
        self.raw[b..b + 6].copy_from_slice(&stats);
    }

    pub fn char_bonuses(&self, i: usize) -> [u8; 6] {
        let b = Self::cbase(i) + 0x08;
        [self.raw[b], self.raw[b + 1], self.raw[b + 2], self.raw[b + 3], self.raw[b + 4], self.raw[b + 5]]
    }
    pub fn set_char_bonuses(&mut self, i: usize, bonuses: [u8; 6]) {
        let b = Self::cbase(i) + 0x08;
        self.raw[b..b + 6].copy_from_slice(&bonuses);
    }

    pub fn char_limit_level(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x0E]
    }
    pub fn set_char_limit_level(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x0E] = v.clamp(1, 4);
    }

    pub fn char_limit_charge(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x0F]
    }
    pub fn set_char_limit_charge(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x0F] = v;
    }

    pub fn char_weapon(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x1C]
    }
    pub fn set_char_weapon(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x1C] = v.min(127);
    }

    pub fn char_armor(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x1D]
    }
    pub fn set_char_armor(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x1D] = v.min(31);
    }

    pub fn char_accessory(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x1E]
    }
    pub fn set_char_accessory(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x1E] = if v >= 32 { 0xFF } else { v };
    }

    pub fn char_status_flags(&self, i: usize) -> u8 {
        self.raw[Self::cbase(i) + 0x1F]
    }
    pub fn set_char_status_flags(&mut self, i: usize, v: u8) {
        self.raw[Self::cbase(i) + 0x1F] = v;
    }

    pub fn char_back_row(&self, i: usize) -> bool {
        self.raw[Self::cbase(i) + 0x20] == 0xFE
    }
    pub fn set_char_back_row(&mut self, i: usize, back: bool) {
        self.raw[Self::cbase(i) + 0x20] = if back { 0xFE } else { 0xFF };
    }

    pub fn char_limit_learn(&self, i: usize) -> u16 {
        self.u16(Self::cbase(i) + 0x22)
    }
    pub fn set_char_limit_learn(&mut self, i: usize, mask: u16) {
        self.set_u16(Self::cbase(i) + 0x22, mask);
    }

    pub fn char_kill_count(&self, i: usize) -> u16 {
        self.u16(Self::cbase(i) + 0x24)
    }
    pub fn set_char_kill_count(&mut self, i: usize, v: u16) {
        self.set_u16(Self::cbase(i) + 0x24, v);
    }

    pub fn char_hp(&self, i: usize) -> (u16, u16, u16) {
        let b = Self::cbase(i);
        (self.u16(b + 0x2C), self.u16(b + 0x38), self.u16(b + 0x2E))
    }
    pub fn set_char_hp(&mut self, i: usize, cur: u16, max: u16, base: u16) {
        let b = Self::cbase(i);
        self.set_u16(b + 0x2C, cur.min(9999));
        self.set_u16(b + 0x2E, base.min(9999));
        self.set_u16(b + 0x38, max.min(9999));
    }

    pub fn char_mp(&self, i: usize) -> (u16, u16, u16) {
        let b = Self::cbase(i);
        (self.u16(b + 0x30), self.u16(b + 0x3A), self.u16(b + 0x32))
    }
    pub fn set_char_mp(&mut self, i: usize, cur: u16, max: u16, base: u16) {
        let b = Self::cbase(i);
        self.set_u16(b + 0x30, cur.min(999));
        self.set_u16(b + 0x32, base.min(999));
        self.set_u16(b + 0x3A, max.min(999));
    }

    pub fn char_exp(&self, i: usize) -> u32 {
        self.u32(Self::cbase(i) + 0x3C)
    }
    pub fn set_char_exp(&mut self, i: usize, v: u32) {
        self.set_u32(Self::cbase(i) + 0x3C, v);
    }

    fn decode_materia_word(word: u32) -> Option<MateriaSlot> {
        let id = (word & 0xFF) as u8;
        if id == 0xFF {
            None
        } else {
            Some(MateriaSlot { id, ap: (word >> 8) & 0x00FF_FFFF })
        }
    }
    fn encode_materia_word(slot: Option<MateriaSlot>) -> u32 {
        match slot {
            None => 0xFFFF_FFFF,
            Some(m) => (m.id as u32) | ((m.ap.min(0x00FF_FFFF)) << 8),
        }
    }

    pub fn char_weapon_materia(&self, i: usize, slot: usize) -> Option<MateriaSlot> {
        Self::decode_materia_word(self.u32(Self::cbase(i) + 0x40 + slot.min(7) * 4))
    }
    pub fn set_char_weapon_materia(&mut self, i: usize, slot: usize, m: Option<MateriaSlot>) {
        self.set_u32(Self::cbase(i) + 0x40 + slot.min(7) * 4, Self::encode_materia_word(m));
    }

    pub fn char_armor_materia(&self, i: usize, slot: usize) -> Option<MateriaSlot> {
        Self::decode_materia_word(self.u32(Self::cbase(i) + 0x60 + slot.min(7) * 4))
    }
    pub fn set_char_armor_materia(&mut self, i: usize, slot: usize, m: Option<MateriaSlot>) {
        self.set_u32(Self::cbase(i) + 0x60 + slot.min(7) * 4, Self::encode_materia_word(m));
    }

    // ---- Inventory (320 slots) ----
    pub fn inventory_slot(&self, idx: usize) -> Option<InvSlot> {
        let w = self.u16(OFF_INVENTORY + idx.min(MAX_INVENTORY - 1) * 2);
        if w == 0xFFFF {
            None
        } else {
            Some(InvSlot { id: w & 0x01FF, qty: ((w >> 9) & 0x7F) as u8 })
        }
    }
    pub fn set_inventory_slot(&mut self, idx: usize, slot: Option<InvSlot>) {
        let w = match slot {
            None => 0xFFFF,
            Some(s) => (s.id & 0x01FF) | (((s.qty.clamp(1, 99)) as u16) << 9),
        };
        self.set_u16(OFF_INVENTORY + idx.min(MAX_INVENTORY - 1) * 2, w);
    }

    // ---- Materia stock (200 slots) ----
    pub fn materia_slot(&self, idx: usize) -> Option<MateriaSlot> {
        Self::decode_materia_word(self.u32(OFF_MATERIA + idx.min(MAX_MATERIA - 1) * 4))
    }
    pub fn set_materia_slot(&mut self, idx: usize, slot: Option<MateriaSlot>) {
        self.set_u32(OFF_MATERIA + idx.min(MAX_MATERIA - 1) * 4, Self::encode_materia_word(slot));
    }

    // ---- High-level actions ----
    pub fn heal_all(&mut self) {
        for i in 0..NUM_CHARACTERS {
            let (_, hp_max, hp_base) = self.char_hp(i);
            let (_, mp_max, mp_base) = self.char_mp(i);
            self.set_char_hp(i, hp_max, hp_max, hp_base);
            self.set_char_mp(i, mp_max, mp_max, mp_base);
            self.set_char_status_flags(i, 0);
        }
    }

    pub fn max_party(&mut self) {
        for i in 0..NUM_CHARACTERS {
            self.set_char_level(i, 99);
            self.set_char_hp(i, 9999, 9999, 9999);
            self.set_char_mp(i, 999, 999, 999);
            self.set_char_stats(i, [255; 6]);
            self.set_char_limit_level(i, 4);
            self.set_char_limit_charge(i, 255);
            self.set_char_limit_learn(i, 0x02DB);
        }
    }

    pub fn unlock_all_limits(&mut self) {
        for i in 0..NUM_CHARACTERS {
            self.set_char_limit_learn(i, 0x02DB);
            self.set_char_limit_level(i, 4);
        }
    }

    pub fn unlock_all_phs(&mut self) {
        self.set_phs_visibility(0x01FF);
        self.set_phs_locking(0x0000);
    }

    pub fn give_all_items(&mut self, qty: u8) {
        let mut slot = 0;
        for &(_, id) in CONSUMABLE_NAMES {
            if slot >= MAX_INVENTORY {
                break;
            }
            self.set_inventory_slot(slot, Some(InvSlot { id, qty: qty.clamp(1, 99) }));
            slot += 1;
        }
    }

    pub fn give_all_materia(&mut self, mastered: bool) {
        for (slot, m) in MATERIA_LIST.iter().enumerate() {
            if slot >= MAX_MATERIA {
                break;
            }
            let ap = if mastered { m.master_ap } else { 0 };
            self.set_materia_slot(slot, Some(MateriaSlot { id: m.id, ap }));
        }
    }

    pub fn apply_preset(&mut self, preset: &WarpPreset) {
        self.set_current_module(preset.module);
        self.set_location_id(preset.location_id);
        self.set_disc(preset.disc);
        self.set_place_name(preset.place_name);
        self.set_field_pos(0, 0, 0, 0);
    }

    pub fn to_snapshot(&self) -> SaveSnapshotJson {
        let characters = (0..NUM_CHARACTERS)
            .map(|i| {
                let (hp_cur, hp_max, hp_base) = self.char_hp(i);
                let (mp_cur, mp_max, mp_base) = self.char_mp(i);
                CharacterSnapshot {
                    index: i,
                    name: self.char_name(i),
                    level: self.char_level(i),
                    exp: self.char_exp(i),
                    hp_cur,
                    hp_max,
                    hp_base,
                    mp_cur,
                    mp_max,
                    mp_base,
                    stats: self.char_stats(i),
                    bonuses: self.char_bonuses(i),
                    limit_level: self.char_limit_level(i),
                    limit_charge: self.char_limit_charge(i),
                    limit_learn: self.char_limit_learn(i),
                    kill_count: self.char_kill_count(i),
                    weapon: self.char_weapon(i),
                    armor: self.char_armor(i),
                    accessory: self.char_accessory(i),
                    back_row: self.char_back_row(i),
                    status_flags: self.char_status_flags(i),
                }
            })
            .collect();
        let inventory = (0..MAX_INVENTORY)
            .filter_map(|i| self.inventory_slot(i).map(|s| (i, s)))
            .collect();
        let materia = (0..MAX_MATERIA)
            .filter_map(|i| self.materia_slot(i).map(|m| (i, m)))
            .collect();
        SaveSnapshotJson {
            gil: self.gil(),
            play_seconds: self.play_seconds(),
            disc: self.disc(),
            plot_progression: self.plot_progression(),
            gp: self.gp(),
            current_module: self.current_module(),
            current_location_id: self.location_id(),
            place_name: self.place_name(),
            party_ids: self.party_ids(),
            phs_visibility: self.phs_visibility(),
            phs_locking: self.phs_locking(),
            menu_colors: self.menu_colors(),
            characters,
            inventory,
            materia,
        }
    }

    pub fn apply_snapshot(&mut self, snap: &SaveSnapshotJson) {
        self.set_gil(snap.gil);
        self.set_play_seconds(snap.play_seconds);
        self.set_disc(snap.disc);
        self.set_plot_progression(snap.plot_progression);
        self.set_gp(snap.gp);
        self.set_current_module(snap.current_module);
        self.set_location_id(snap.current_location_id);
        self.set_place_name(&snap.place_name);
        self.set_party_ids(snap.party_ids);
        self.set_phs_visibility(snap.phs_visibility);
        self.set_phs_locking(snap.phs_locking);
        self.set_menu_colors(snap.menu_colors);
        for c in &snap.characters {
            if c.index < NUM_CHARACTERS {
                self.set_char_name(c.index, &c.name);
                self.set_char_level(c.index, c.level);
                self.set_char_exp(c.index, c.exp);
                self.set_char_hp(c.index, c.hp_cur, c.hp_max, c.hp_base);
                self.set_char_mp(c.index, c.mp_cur, c.mp_max, c.mp_base);
                self.set_char_stats(c.index, c.stats);
                self.set_char_bonuses(c.index, c.bonuses);
                self.set_char_limit_level(c.index, c.limit_level);
                self.set_char_limit_charge(c.index, c.limit_charge);
                self.set_char_limit_learn(c.index, c.limit_learn);
                self.set_char_kill_count(c.index, c.kill_count);
                self.set_char_weapon(c.index, c.weapon);
                self.set_char_armor(c.index, c.armor);
                self.set_char_accessory(c.index, c.accessory);
                self.set_char_back_row(c.index, c.back_row);
                self.set_char_status_flags(c.index, c.status_flags);
            }
        }
        for i in 0..MAX_INVENTORY {
            self.set_inventory_slot(i, None);
        }
        for &(i, s) in &snap.inventory {
            if i < MAX_INVENTORY {
                self.set_inventory_slot(i, Some(s));
            }
        }
        for i in 0..MAX_MATERIA {
            self.set_materia_slot(i, None);
        }
        for &(i, m) in &snap.materia {
            if i < MAX_MATERIA {
                self.set_materia_slot(i, Some(m));
            }
        }
    }
}

pub fn format_play_time(seconds: u32) -> String {
    let h = seconds / 3600;
    let m = (seconds % 3600) / 60;
    let s = seconds % 60;
    format!("{h:02}:{m:02}:{s:02}")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn checksum_and_snapshot_roundtrip() {
        let mut save = Ff7Save::blank();
        assert!(save.checksum_valid());
        save.set_gil(1_234_567);
        save.set_char_name(0, "Zack");
        save.set_char_level(0, 50);
        save.set_inventory_slot(0, Some(InvSlot { id: 5, qty: 42 }));
        save.set_materia_slot(0, Some(MateriaSlot { id: 88, ap: 500_000 }));
        save.finalize();
        assert!(save.checksum_valid());
        assert_eq!(save.gil(), 1_234_567);

        let snap = save.to_snapshot();
        let json = serde_json::to_string(&snap).unwrap();
        let parsed: SaveSnapshotJson = serde_json::from_str(&json).unwrap();
        let mut restored = Ff7Save::blank();
        restored.apply_snapshot(&parsed);
        restored.finalize();
        assert!(restored.checksum_valid());
        assert_eq!(restored.gil(), 1_234_567);
        assert_eq!(restored.char_name(0), "Zack");
        assert_eq!(restored.inventory_slot(0), Some(InvSlot { id: 5, qty: 42 }));
        assert_eq!(restored.materia_slot(0), Some(MateriaSlot { id: 88, ap: 500_000 }));
    }
}
