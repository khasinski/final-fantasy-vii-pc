#ifndef MAGIC_EVENT_FILES_H
#define MAGIC_EVENT_FILES_H

// MAGIC/*.LZS in g_BattleEventFiles order. BATTLE_EVENT_LOAD_FILE uses these IDs,
// which differ from the indices of the same files in g_BattleMagicFiles.
enum BattleEventFile {
    EVENT_FILE_VAHAMUT1,
    EVENT_FILE_ALEX1,
    EVENT_FILE_ODIN1,   // Cloud layers
    EVENT_FILE_TUPON1,  // Textures after the world turns
    EVENT_FILE_KUJATA1, // Textures for the final phases
    EVENT_FILE_VAHA2_1, // Sky plane and flares
    EVENT_FILE_VAHA2_2, // Land and orbs
    EVENT_FILE_VAHA0_1, // Stars, nebulae and lens flares
    EVENT_FILE_VAHA0_2, // Hole in the clouds
    EVENT_FILE_VAHA0_3, // Smoke and shock wave
    EVENT_FILE_VAHA0_4, // Blast models and texture
    EVENT_FILE_KNIGHT1, // Scene textures
    EVENT_FILE_KNIGHT2, // First of thirteen knights
    EVENT_FILE_KNIGHT3,
    EVENT_FILE_KNIGHT4,
    EVENT_FILE_KNIGHT5,
    EVENT_FILE_KNIGHT6,
    EVENT_FILE_KNIGHT7,
    EVENT_FILE_KNIGHT8,
    EVENT_FILE_KNIGHT9,
    EVENT_FILE_KNIGHT10,
    EVENT_FILE_KNIGHT11,
    EVENT_FILE_KNIGHT12,
    EVENT_FILE_KNIGHT13,
    EVENT_FILE_KNIGHT14, // Last knight
    EVENT_FILE_KNIGHT15, // Final textures
    EVENT_FILE_TIFATIFA, // Final Heaven pillar
    EVENT_FILE_LASTBOSS, // Flight sequence
    EVENT_FILE_VAHA0_5,
};

#endif
