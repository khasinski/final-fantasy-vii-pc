#ifndef SAVEVARS_H
#define SAVEVARS_H

// Named offsets into Savemap.memory_bank_1..5 shared across main, menus, and overlays.

// memory_bank_1
#define BANK1_JOIN_LEVEL 2
#define BANK1_BATTLES_LO 24
#define BANK1_BATTLES_HI 25
#define BANK1_BATTLE_ESCAPES_LO 26
#define BANK1_BATTLE_ESCAPES_HI 27
#define BANK1_MENU_VISIBLE_LO 28
#define BANK1_MENU_VISIBLE_HI 29
#define BANK1_MENU_LOCKED_LO 30
#define BANK1_MENU_LOCKED_HI 31
#define MENU_PHS_AND_SAVE 0x300 // bits of the two words above
#define BANK1_KEY_ITEMS 0x40
#define BANK1_MAGIC_TYPES_SHOWN 75 // bit 0: summon, bit 1: enemy skill
#define BANK1_COUNTDOWN 95         // the world map sets 1 when it starts one; bit 1: counts up
#define BANK1_MIXED_FLAGS 0x7A
#define BANK1_ULTIMATE_WEAPON_DEFEATED 0x01
#define BANK1_ENEMY_MARKERS 0x40 // toggled with R2 in battle
#define BANK1_UNDERWATER 0x80
// What the field scripts and CONDOR tell each other
#define BANK1_CONDOR_STAGE 0xA9
#define BANK1_CONDOR_ALLIES 0xAA
#define BANK1_CONDOR_DEFEATED 0xAB
#define BANK1_CONDOR_LOST 0xAC
#define BANK1_CONDOR_ENEMIES 0xAF
#define BANK1_CONDOR_KIND_SET 0xB3
#define BANK1_HIGHWAY_HP 0x174 // the five gauges, behind the end of the bank: in bank 2 from 0x74, low byte first

#define MATERIA_FOUND_SUMMON 1
#define MATERIA_FOUND_ENEMY_SKILL 2

// memory_bank_2
#define BANK2_FIELD_PARTY 9 // 3 bytes: the party of the field scripts
#define BANK2_HIGHWAY_ARCADE 0x73
#define BANK2_YUFFIE_ENCOUNTER 0x85 // bit 0 allows the forest and jungle battles with Yuffie

// memory_bank_3
#define BANK3_CHOCOBO_NAME 0          // 6 bytes; NAMEMENU also writes an end mark to the next one
#define BANK3_HIGHWAY_SCORE 0x6B      // low byte first
#define BANK3_HIGHWAY_HIGH_SCORE 0x6D // low byte first
#define BANK3_EQUIPMENT_LOCKED 0x6F
#define EQUIPMENT_LOCKED 1

// memory_bank_4
#define BANK4_DISC_NUMBER 0
#define BANK4_SAVE_CRYSTAL_FLAGS 0x60
#define BANK4_PLACE_NAME 104
#define PLACE_NAME_LENGTH 24         // with the end mark
#define BANK4_LAST_WORLD_BATTLE 0xB4 // scene id, two bytes without the battle flags
#define BANK4_CHOCOBO_RATING 0xFC

// memory_bank_5
#define BANK5_MASTER_MATERIA_READY 111 // answer of BGINMENU_CheckMasterMateria

#endif
