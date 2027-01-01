//! Static FF7 lookup tables: regions, characters, items, weapons, armors, accessories, materia, and warp presets.

use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub enum SaveRegion {
    Usa,
    Pal,
    PalFr,
    PalDe,
    PalEs,
    Jp,
    JpInt,
}

impl SaveRegion {
    pub const ALL: [SaveRegion; 7] = [
        SaveRegion::Usa,
        SaveRegion::Pal,
        SaveRegion::PalFr,
        SaveRegion::PalDe,
        SaveRegion::PalEs,
        SaveRegion::Jp,
        SaveRegion::JpInt,
    ];

    pub fn code(self) -> &'static str {
        match self {
            Self::Usa => "usa",
            Self::Pal => "pal",
            Self::PalFr => "pal-fr",
            Self::PalDe => "pal-de",
            Self::PalEs => "pal-es",
            Self::Jp => "jp",
            Self::JpInt => "jp-int",
        }
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::Usa => "USA (SCUS-94163)",
            Self::Pal => "Europe / PAL EN (SCES-00867)",
            Self::PalFr => "France / PAL FR (SCES-00868)",
            Self::PalDe => "Germany / PAL DE (SCES-00869)",
            Self::PalEs => "Spain / PAL ES (SCES-00900)",
            Self::Jp => "Japan (SLPS-00700)",
            Self::JpInt => "Japan International (SLPS-01057)",
        }
    }

    /// Exact PS1 memory-card filename prefix used by `savemenu.c`.
    pub fn file_prefix(self) -> &'static str {
        match self {
            Self::Usa => "BASCUS-94163FF7-S",
            Self::Pal => "BESCES-00867FF7-S",
            Self::PalFr => "BESCES-00868FF7-S",
            Self::PalDe => "BESCES-00869FF7-S",
            Self::PalEs => "BESCES-00900FF7-S",
            Self::Jp => "BISLPS-00700FF7-S",
            Self::JpInt => "BISLPS-01057FF7-S",
        }
    }

    /// Formats a 0-based slot (0..14) as `BASCUS-94163FF7-S01`..`S15`.
    pub fn slot_filename(self, slot: u8) -> String {
        format!("{}{:02}", self.file_prefix(), slot + 1)
    }

    pub fn from_code(s: &str) -> Option<Self> {
        match s.to_ascii_lowercase().as_str() {
            "usa" | "us" | "ntsc-u" => Some(Self::Usa),
            "pal" | "eu" | "europe" | "en" | "pal-en" => Some(Self::Pal),
            "pal-fr" | "fr" | "france" => Some(Self::PalFr),
            "pal-de" | "de" | "germany" => Some(Self::PalDe),
            "pal-es" | "es" | "spain" | "pal-es-rev1" => Some(Self::PalEs),
            "jp" | "jpn" | "japan" | "ntsc-j" => Some(Self::Jp),
            "jp-int" | "jp_int" | "int" | "intl" | "international" => Some(Self::JpInt),
            _ => None,
        }
    }

    pub fn detect_from_filename(name: &str) -> Option<(Self, u8)> {
        for r in Self::ALL {
            if let Some(rest) = name.strip_prefix(r.file_prefix()) {
                if let Ok(num) = rest.parse::<u8>() {
                    if (1..=15).contains(&num) {
                        return Some((r, num - 1));
                    }
                }
            }
        }
        None
    }
}

pub const CHARACTER_NAMES: [&str; 9] = [
    "Cloud",
    "Barret",
    "Tifa",
    "Aerith",
    "Red XIII",
    "Yuffie",
    "Cait Sith",
    "Vincent",
    "Cid",
];

pub const STAT_NAMES: [&str; 6] = ["Strength", "Vitality", "Magic", "Spirit", "Dexterity", "Luck"];

/// Materia color categories matching FF7's kernel.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MateriaKind {
    Magic,
    Support,
    Command,
    Independent,
    Summon,
}

#[derive(Debug, Clone, Copy)]
pub struct MateriaInfo {
    pub id: u8,
    pub name: &'static str,
    pub kind: MateriaKind,
    pub master_ap: u32,
}

pub const MATERIA_LIST: &[MateriaInfo] = &[
    MateriaInfo { id: 0, name: "MP Plus", kind: MateriaKind::Independent, master_ap: 50_000 },
    MateriaInfo { id: 1, name: "HP Plus", kind: MateriaKind::Independent, master_ap: 50_000 },
    MateriaInfo { id: 2, name: "Speed Plus", kind: MateriaKind::Independent, master_ap: 100_000 },
    MateriaInfo { id: 3, name: "Magic Plus", kind: MateriaKind::Independent, master_ap: 50_000 },
    MateriaInfo { id: 4, name: "Luck Plus", kind: MateriaKind::Independent, master_ap: 100_000 },
    MateriaInfo { id: 5, name: "EXP Plus", kind: MateriaKind::Independent, master_ap: 150_000 },
    MateriaInfo { id: 6, name: "Gil Plus", kind: MateriaKind::Independent, master_ap: 150_000 },
    MateriaInfo { id: 7, name: "Enemy Away", kind: MateriaKind::Independent, master_ap: 50_000 },
    MateriaInfo { id: 8, name: "Enemy Lure", kind: MateriaKind::Independent, master_ap: 50_000 },
    MateriaInfo { id: 9, name: "Chocobo Lure", kind: MateriaKind::Independent, master_ap: 30_000 },
    MateriaInfo { id: 10, name: "Pre-Emptive", kind: MateriaKind::Independent, master_ap: 80_000 },
    MateriaInfo { id: 11, name: "Long Range", kind: MateriaKind::Independent, master_ap: 80_000 },
    MateriaInfo { id: 12, name: "Mega All", kind: MateriaKind::Independent, master_ap: 160_000 },
    MateriaInfo { id: 13, name: "Counter Attack", kind: MateriaKind::Independent, master_ap: 100_000 },
    MateriaInfo { id: 14, name: "Slash-All", kind: MateriaKind::Command, master_ap: 130_000 },
    MateriaInfo { id: 15, name: "Double Cut", kind: MateriaKind::Command, master_ap: 100_000 },
    MateriaInfo { id: 16, name: "Cover", kind: MateriaKind::Independent, master_ap: 40_000 },
    MateriaInfo { id: 17, name: "Underwater", kind: MateriaKind::Independent, master_ap: 0 },
    MateriaInfo { id: 18, name: "HP<->MP", kind: MateriaKind::Independent, master_ap: 80_000 },
    MateriaInfo { id: 19, name: "W-Magic", kind: MateriaKind::Command, master_ap: 250_000 },
    MateriaInfo { id: 20, name: "W-Summon", kind: MateriaKind::Command, master_ap: 250_000 },
    MateriaInfo { id: 21, name: "W-Item", kind: MateriaKind::Command, master_ap: 250_000 },
    MateriaInfo { id: 23, name: "All", kind: MateriaKind::Support, master_ap: 35_000 },
    MateriaInfo { id: 24, name: "Counter", kind: MateriaKind::Support, master_ap: 200_000 },
    MateriaInfo { id: 25, name: "Magic Counter", kind: MateriaKind::Support, master_ap: 300_000 },
    MateriaInfo { id: 26, name: "MP Turbo", kind: MateriaKind::Support, master_ap: 120_000 },
    MateriaInfo { id: 27, name: "MP Absorb", kind: MateriaKind::Support, master_ap: 100_000 },
    MateriaInfo { id: 28, name: "HP Absorb", kind: MateriaKind::Support, master_ap: 100_000 },
    MateriaInfo { id: 29, name: "Elemental", kind: MateriaKind::Support, master_ap: 80_000 },
    MateriaInfo { id: 30, name: "Added Effect", kind: MateriaKind::Support, master_ap: 100_000 },
    MateriaInfo { id: 31, name: "Sneak Attack", kind: MateriaKind::Support, master_ap: 150_000 },
    MateriaInfo { id: 32, name: "Final Attack", kind: MateriaKind::Support, master_ap: 160_000 },
    MateriaInfo { id: 33, name: "Added Cut", kind: MateriaKind::Support, master_ap: 200_000 },
    MateriaInfo { id: 34, name: "Steal as well", kind: MateriaKind::Support, master_ap: 200_000 },
    MateriaInfo { id: 35, name: "Quadra Magic", kind: MateriaKind::Support, master_ap: 200_000 },
    MateriaInfo { id: 36, name: "Steal", kind: MateriaKind::Command, master_ap: 50_000 },
    MateriaInfo { id: 37, name: "Sense", kind: MateriaKind::Command, master_ap: 40_000 },
    MateriaInfo { id: 39, name: "Throw", kind: MateriaKind::Command, master_ap: 60_000 },
    MateriaInfo { id: 40, name: "Morph", kind: MateriaKind::Command, master_ap: 100_000 },
    MateriaInfo { id: 41, name: "Deathblow", kind: MateriaKind::Command, master_ap: 40_000 },
    MateriaInfo { id: 42, name: "Manipulate", kind: MateriaKind::Command, master_ap: 40_000 },
    MateriaInfo { id: 43, name: "Mime", kind: MateriaKind::Command, master_ap: 100_000 },
    MateriaInfo { id: 44, name: "Enemy Skill", kind: MateriaKind::Command, master_ap: 0 },
    MateriaInfo { id: 48, name: "Master Command", kind: MateriaKind::Command, master_ap: 0 },
    MateriaInfo { id: 49, name: "Fire", kind: MateriaKind::Magic, master_ap: 35_000 },
    MateriaInfo { id: 50, name: "Ice", kind: MateriaKind::Magic, master_ap: 35_000 },
    MateriaInfo { id: 51, name: "Lightning", kind: MateriaKind::Magic, master_ap: 35_000 },
    MateriaInfo { id: 52, name: "Earth", kind: MateriaKind::Magic, master_ap: 40_000 },
    MateriaInfo { id: 53, name: "Poison", kind: MateriaKind::Magic, master_ap: 38_000 },
    MateriaInfo { id: 54, name: "Gravity", kind: MateriaKind::Magic, master_ap: 40_000 },
    MateriaInfo { id: 55, name: "Seal", kind: MateriaKind::Magic, master_ap: 20_000 },
    MateriaInfo { id: 56, name: "Mystify", kind: MateriaKind::Magic, master_ap: 25_000 },
    MateriaInfo { id: 57, name: "Transform", kind: MateriaKind::Magic, master_ap: 24_000 },
    MateriaInfo { id: 58, name: "Exit", kind: MateriaKind::Magic, master_ap: 30_000 },
    MateriaInfo { id: 59, name: "Time", kind: MateriaKind::Magic, master_ap: 42_000 },
    MateriaInfo { id: 60, name: "Barrier", kind: MateriaKind::Magic, master_ap: 45_000 },
    MateriaInfo { id: 62, name: "Destruct", kind: MateriaKind::Magic, master_ap: 45_000 },
    MateriaInfo { id: 63, name: "Contain", kind: MateriaKind::Magic, master_ap: 60_000 },
    MateriaInfo { id: 64, name: "Full Cure", kind: MateriaKind::Magic, master_ap: 100_000 },
    MateriaInfo { id: 65, name: "Shield", kind: MateriaKind::Magic, master_ap: 100_000 },
    MateriaInfo { id: 66, name: "Ultima", kind: MateriaKind::Magic, master_ap: 100_000 },
    MateriaInfo { id: 67, name: "Master Magic", kind: MateriaKind::Magic, master_ap: 0 },
    MateriaInfo { id: 68, name: "Restore", kind: MateriaKind::Magic, master_ap: 40_000 },
    MateriaInfo { id: 69, name: "Heal", kind: MateriaKind::Magic, master_ap: 60_000 },
    MateriaInfo { id: 70, name: "Revive", kind: MateriaKind::Magic, master_ap: 55_000 },
    MateriaInfo { id: 71, name: "Comet", kind: MateriaKind::Magic, master_ap: 60_000 },
    MateriaInfo { id: 73, name: "Choco/Mog", kind: MateriaKind::Summon, master_ap: 35_000 },
    MateriaInfo { id: 74, name: "Shiva", kind: MateriaKind::Summon, master_ap: 50_000 },
    MateriaInfo { id: 75, name: "Ifrit", kind: MateriaKind::Summon, master_ap: 60_000 },
    MateriaInfo { id: 76, name: "Ramuh", kind: MateriaKind::Summon, master_ap: 70_000 },
    MateriaInfo { id: 77, name: "Titan", kind: MateriaKind::Summon, master_ap: 80_000 },
    MateriaInfo { id: 78, name: "Odin", kind: MateriaKind::Summon, master_ap: 80_000 },
    MateriaInfo { id: 79, name: "Leviathan", kind: MateriaKind::Summon, master_ap: 100_000 },
    MateriaInfo { id: 80, name: "Bahamut", kind: MateriaKind::Summon, master_ap: 120_000 },
    MateriaInfo { id: 81, name: "Kujata", kind: MateriaKind::Summon, master_ap: 140_000 },
    MateriaInfo { id: 82, name: "Alexander", kind: MateriaKind::Summon, master_ap: 150_000 },
    MateriaInfo { id: 83, name: "Phoenix", kind: MateriaKind::Summon, master_ap: 180_000 },
    MateriaInfo { id: 84, name: "Neo Bahamut", kind: MateriaKind::Summon, master_ap: 200_000 },
    MateriaInfo { id: 85, name: "Hades", kind: MateriaKind::Summon, master_ap: 250_000 },
    MateriaInfo { id: 86, name: "Typhon", kind: MateriaKind::Summon, master_ap: 250_000 },
    MateriaInfo { id: 87, name: "Bahamut ZERO", kind: MateriaKind::Summon, master_ap: 250_000 },
    MateriaInfo { id: 88, name: "Knights of Round", kind: MateriaKind::Summon, master_ap: 500_000 },
    MateriaInfo { id: 89, name: "Master Summon", kind: MateriaKind::Summon, master_ap: 0 },
];

pub fn materia_info(id: u8) -> Option<&'static MateriaInfo> {
    MATERIA_LIST.iter().find(|m| m.id == id)
}

pub fn materia_name(id: u8) -> String {
    if id == 0xFF {
        return "(Empty)".into();
    }
    materia_info(id)
        .map(|m| m.name.to_owned())
        .unwrap_or_else(|| format!("Materia #{id}"))
}

/// Core FF7 item names (0..127 = consumables/greens/sources, 128..255 = weapons, 256..287 = armors, 288..319 = accessories).
pub const CONSUMABLE_NAMES: &[(&str, u16)] = &[
    ("Potion", 0),
    ("Hi-Potion", 1),
    ("X-Potion", 2),
    ("Ether", 3),
    ("Turbo Ether", 4),
    ("Elixir", 5),
    ("Megalixir", 6),
    ("Phoenix Down", 7),
    ("Antidote", 8),
    ("Soft", 9),
    ("Maiden's Kiss", 10),
    ("Cornucopia", 11),
    ("Echo Screen", 12),
    ("Hyper", 13),
    ("Tranquilizer", 14),
    ("Remedy", 15),
    ("Smoke Bomb", 16),
    ("Speed Drink", 17),
    ("Hero Drink", 18),
    ("Vaccine", 19),
    ("Grenade", 20),
    ("Shrapnel", 21),
    ("Right Arm", 22),
    ("Hourglass", 23),
    ("Kiss of Death", 24),
    ("Spider Web", 25),
    ("Dream Powder", 26),
    ("Mute Mask", 27),
    ("War Gong", 28),
    ("Loco Weed", 29),
    ("Fire Fang", 30),
    ("Fire Veil", 31),
    ("Antarctic Wind", 32),
    ("Ice Crystal", 33),
    ("Bolt Plume", 34),
    ("Swift Bolt", 35),
    ("Earth Drum", 36),
    ("Earth Mallet", 37),
    ("Deadly Waste", 38),
    ("M-Tentacles", 39),
    ("Stardust", 40),
    ("Vampire Fang", 41),
    ("Ghost Hand", 42),
    ("Vagyrisk Claw", 43),
    ("Light Curtain", 44),
    ("Lunar Curtain", 45),
    ("Mirror", 46),
    ("Holy Torch", 47),
    ("Bird Wing", 48),
    ("Dragon Scales", 49),
    ("Impaler", 50),
    ("Shrivel", 51),
    ("Eye Drop", 52),
    ("Molotov", 53),
    ("S-Mine", 54),
    ("8inch Cannon", 55),
    ("Graviball", 56),
    ("T/S Bomb", 57),
    ("Ink", 58),
    ("Dazers", 59),
    ("Dragon Fang", 60),
    ("Cauldron", 61),
    ("Sylkis Greens", 62),
    ("Reagan Greens", 63),
    ("Mimett Greens", 64),
    ("Curiel Greens", 65),
    ("Pahsana Greens", 66),
    ("Tantal Greens", 67),
    ("Krakka Greens", 68),
    ("Gysahl Greens", 69),
    ("Tent", 70),
    ("Power Source", 71),
    ("Guard Source", 72),
    ("Magic Source", 73),
    ("Mind Source", 74),
    ("Speed Source", 75),
    ("Luck Source", 76),
    ("Zeio Nut", 77),
    ("Carob Nut", 78),
    ("Porov Nut", 79),
    ("Pram Nut", 80),
    ("Lasan Nut", 81),
    ("Saraha Nut", 82),
    ("Luchile Nut", 83),
    ("Pepio Nut", 84),
    ("Battery", 85),
    ("Tissue", 86),
    ("Omnislash", 87),
    ("Catastrophe", 88),
    ("Final Heaven", 89),
    ("Great Gospel", 90),
    ("Cosmo Memory", 91),
    ("All Creation", 92),
    ("Chaos", 93),
    ("Highwind", 94),
    ("1/35 Soldier", 95),
    ("Super Sweeper", 96),
    ("Masamune Blade", 97),
    ("Save Crystal", 98),
    ("Combat Diary", 99),
    ("Autograph", 100),
    ("Gambler", 101),
    ("Desert Rose", 102),
    ("Earth Harp", 103),
    ("Guide Book", 104),
];

pub const WEAPON_NAMES: [&str; 128] = [
    // Cloud (0..15)
    "Buster Sword", "Mythril Saber", "Hardedge", "Butterfly Edge", "Enhance Sword", "Organics",
    "Crystal Sword", "Force Stealer", "Rune Blade", "Murasame", "Nail Bat", "Yoshiyuki",
    "Apocalypse", "Heaven's Cloud", "Ragnarok", "Ultima Weapon",
    // Tifa (16..31)
    "Leather Glove", "Metal Knuckle", "Mythril Claw", "Grand Glove", "Tiger Fang", "Diamond Knuckle",
    "Dragon Claw", "Crystal Glove", "Motor Drive", "Platinum Fist", "Kaiser Knuckle", "Work Glove",
    "Powersoul", "Master Fist", "God's Hand", "Premium Heart",
    // Barret (32..47)
    "Gatling Gun", "Assault Gun", "Cannon Ball", "Atomic Scissors", "Heavy Vulcan", "Chainsaw",
    "Microlaser", "A-M Cannon", "W Machine Gun", "Drill Arm", "Solid Bazooka", "Rocket Punch",
    "Enemy Launcher", "Pile Banger", "Max Ray", "Missing Score",
    // Red XIII (48..61)
    "Mythril Clip", "Diamond Pin", "Silver Barrette", "Gold Barrette", "Adaman Clip", "Crystal Comb",
    "Magic Comb", "Plus Barrette", "Centclip", "Hairpin", "Seraph Comb", "Behemoth Horn",
    "Spring Gun Clip", "Limited Moon",
    // Aerith (62..72)
    "Guard Stick", "Mythril Rod", "Full Metal Staff", "Striking Staff", "Prism Staff", "Aurora Rod",
    "Wizard Staff", "Wizer Staff", "Fairy Tale", "Umbrella", "Princess Guard",
    // Cid (73..86)
    "Spear", "Slash Lance", "Trident", "Mast Ax", "Partisan", "Viper Halberd",
    "Javelin", "Grow Lance", "Mop", "Dragoon Lance", "Scimitar", "Flayer",
    "Spirit Lance", "Venus Gospel",
    // Yuffie (87..100)
    "4-point Shuriken", "Boomerang", "Pinwheel", "Razor Ring", "Hawkeye", "Crystal Cross",
    "Wind Slash", "Twin Viper", "Spiral Shuriken", "Superball", "Magic Shuriken", "Rising Sun",
    "Oritsuru", "Conformer",
    // Cait Sith (101..113)
    "Yellow M-phone", "Green M-phone", "Blue M-phone", "Red M-phone", "Crystal M-phone", "White M-phone",
    "Black M-phone", "Silver M-phone", "Trumpet Shell", "Gold M-phone", "Battle Trumpet", "Starlight Phone",
    "HP Shout",
    // Vincent (114..126)
    "Quicksilver", "Shotgun", "Shortbarrel", "Lariat", "Winchester", "Peacemaker",
    "Buntline", "Long Barrel R", "Silver Rifle", "Sniper CR", "Supershot ST", "Outsider",
    "Death Penalty",
    // Sephiroth (127)
    "Masamune",
];

pub const ARMOR_NAMES: [&str; 32] = [
    "Bronze Bangle", "Iron Bangle", "Titan Bangle", "Mythril Armlet", "Carbon Bangle", "Silver Armlet",
    "Gold Armlet", "Diamond Bangle", "Crystal Bangle", "Platinum Bangle", "Rune Armlet", "Edincoat",
    "Wizard Bracelet", "Adaman Bangle", "Gigas Armlet", "Imperial Guard", "Aegis Armlet", "Fourth Bracelet",
    "Warrior Bangle", "Shinra Beta", "Shinra Alpha", "Four Slots", "Fire Armlet", "Aurora Armlet",
    "Bolt Armlet", "Dragon Armlet", "Minerva Band", "Escort Guard", "Mystile", "Ziedrich",
    "Precious Watch", "Chocobracelet",
];

pub const ACCESSORY_NAMES: [&str; 32] = [
    "Power Wrist", "Protect Vest", "Earring", "Talisman", "Choco Feather", "Amulet",
    "Champion Belt", "Poison Ring", "Tough Ring", "Circlet", "Star Pendant", "Silver Glasses",
    "Headband", "Fairy Ring", "Jem Ring", "White Cape", "Sprint Shoes", "Peace Ring",
    "Ribbon", "Fire Ring", "Ice Ring", "Bolt Ring", "Tetra Elemental", "Safety Bit",
    "Fury Ring", "Curse Ring", "Protect Ring", "Cat's Bell", "Reflect Ring", "Water Ring",
    "Sneak Glove", "HypnoCrown",
];

pub fn item_name(id: u16) -> String {
    if id < 128 {
        if let Some((name, _)) = CONSUMABLE_NAMES.iter().find(|(_, cid)| *cid == id) {
            return (*name).to_owned();
        }
        return format!("Item #{id}");
    }
    if id < 256 {
        return WEAPON_NAMES[(id - 128) as usize].to_owned();
    }
    if id < 288 {
        return ARMOR_NAMES[(id - 256) as usize].to_owned();
    }
    if id < 320 {
        return ACCESSORY_NAMES[(id - 288) as usize].to_owned();
    }
    format!("Unknown #{id}")
}

pub fn weapon_name(id: u8) -> &'static str {
    WEAPON_NAMES.get(id as usize).copied().unwrap_or("Unknown")
}

/// Valid weapon ID range (inclusive) for each `CharacterId` (0..=8).
/// Equipping another character's weapon causes broken weapon models / attack animations in battle.
pub fn character_weapon_range(char_id: usize) -> std::ops::RangeInclusive<u8> {
    match char_id {
        0 => 0..=15,    // Cloud
        1 => 32..=47,   // Barret
        2 => 16..=31,   // Tifa
        3 => 62..=72,   // Aerith
        4 => 48..=61,   // Red XIII
        5 => 87..=100,  // Yuffie
        6 => 101..=113, // Cait Sith
        7 => 114..=126, // Vincent
        8 => 73..=86,   // Cid
        _ => 0..=15,
    }
}

pub fn armor_name(id: u8) -> &'static str {
    ARMOR_NAMES.get(id as usize).copied().unwrap_or("Unknown")
}

pub fn accessory_name(id: u8) -> &'static str {
    if id == 0xFF {
        return "(None)";
    }
    ACCESSORY_NAMES.get(id as usize).copied().unwrap_or("Unknown")
}

/// Curated field/world warp presets (field IDs from FF7 retail `field_files.c`).
#[derive(Debug, Clone, Copy)]
pub struct WarpPreset {
    pub slug: &'static str,
    pub label: &'static str,
    pub module: u16, // 1 = Field, 3 = World Map
    pub location_id: u16,
    pub disc: u8,
    pub place_name: &'static str,
}

pub const WARP_PRESETS: &[WarpPreset] = &[
    WarpPreset { slug: "sector1-station", label: "Midgar — Sector 1 Train Station", module: 1, location_id: 116, disc: 1, place_name: "Sector 1 Station" },
    WarpPreset { slug: "reactor1-entrance", label: "Midgar — No. 1 Reactor Entrance", module: 1, location_id: 118, disc: 1, place_name: "No. 1 Reactor" },
    WarpPreset { slug: "sector7-slums", label: "Midgar — Sector 7 Slums (7th Heaven)", module: 1, location_id: 131, disc: 1, place_name: "Sector 7 Slums" },
    WarpPreset { slug: "aerith-church", label: "Midgar — Sector 5 Church", module: 1, location_id: 147, disc: 1, place_name: "Sector 5 Slums" },
    WarpPreset { slug: "wall-market", label: "Midgar — Wall Market", module: 1, location_id: 162, disc: 1, place_name: "Wall Market" },
    WarpPreset { slug: "shinra-hq", label: "Midgar — Shinra Building Lobby", module: 1, location_id: 194, disc: 1, place_name: "Shinra Bldg." },
    WarpPreset { slug: "world-midgar", label: "World Map — Outside Midgar", module: 3, location_id: 1, disc: 1, place_name: "Midgar Area" },
    WarpPreset { slug: "kalm", label: "Kalm Town", module: 1, location_id: 245, disc: 1, place_name: "Kalm" },
    WarpPreset { slug: "chocobo-farm", label: "Chocobo Farm", module: 1, location_id: 263, disc: 1, place_name: "Chocobo Farm" },
    WarpPreset { slug: "under-junon", label: "Under Junon", module: 1, location_id: 277, disc: 1, place_name: "Junon" },
    WarpPreset { slug: "costa-del-sol", label: "Costa del Sol", module: 1, location_id: 344, disc: 1, place_name: "Costa del Sol" },
    WarpPreset { slug: "gold-saucer", label: "Gold Saucer — Entrance", module: 1, location_id: 391, disc: 1, place_name: "Gold Saucer" },
    WarpPreset { slug: "cosmo-canyon", label: "Cosmo Canyon — Gate", module: 1, location_id: 452, disc: 1, place_name: "Cosmo Canyon" },
    WarpPreset { slug: "nibelheim", label: "Nibelheim", module: 1, location_id: 472, disc: 1, place_name: "Nibelheim" },
    WarpPreset { slug: "rocket-town", label: "Rocket Town", module: 1, location_id: 506, disc: 1, place_name: "Rocket Town" },
    WarpPreset { slug: "wutai", label: "Wutai Village", module: 1, location_id: 547, disc: 1, place_name: "Wutai" },
    WarpPreset { slug: "temple-ancients", label: "Temple of the Ancients", module: 1, location_id: 583, disc: 1, place_name: "Temple of Ancients" },
    WarpPreset { slug: "forgotten-capital", label: "Forgotten Capital", module: 1, location_id: 625, disc: 1, place_name: "Forgotten Capital" },
    WarpPreset { slug: "northern-crater", label: "Northern Crater (Disc 3)", module: 1, location_id: 722, disc: 3, place_name: "Northern Cave" },
];

pub fn find_preset(slug: &str) -> Option<&'static WarpPreset> {
    WARP_PRESETS.iter().find(|p| p.slug.eq_ignore_ascii_case(slug))
}
