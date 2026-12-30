#ifndef WORLD_SAVEMAP_H
#define WORLD_SAVEMAP_H

#include "../world_features.h"
#include "world_private.h"
#include <savevars.h>

#define NUM_SAVED_ACTORS 6

// A snow marker is absent when the whole XZ pair is zero.
typedef union {
    s32 packed;
    struct {
        u16 x;
        u16 z;
    } pos;
} WorldSavedFlag;

// Tail of memory bank 4, starting at BANK4_LAST_WORLD_BATTLE (0xB4).
typedef struct {
    /* 0x00 */ u16 lastBattle; // scene without the flags that MAIN receives
    /* 0x02 */ u16 bridgeBlocked;
    /* 0x04 */ WorldSavedActor actors[NUM_SAVED_ACTORS];
    /* 0x34 */ WorldSavedFlag snowFlags[NUM_SNOW_FLAGS];
    /* 0x40 */ s32 bridges;
    /* 0x44 */ u16 camera;    // bits 0..11 rotation, 12..13 view, 14..15 minimap mode
    /* 0x46 */ u8 reserved46; // no separate access in the WORLD reader or writer
    /* 0x47 */ u8 nextFlag;
    /* 0x48 */ u8 chocoboRating; // BANK4_CHOCOBO_RATING
    /* 0x49 */ u8 model;
    /* 0x4A */ u8 map;
    /* 0x4B */ u8 checksum; // sum of bytes 0x80..0xFF in bank 4 must be zero modulo 256
} WorldMapSave;             // size: 0x4C

#define WORLD_SAVE (*(WorldMapSave*)&Savemap.memory_bank_4[BANK4_LAST_WORLD_BATTLE])

// SCRIPT_ENTER_FIELD packs the one-based entrance number and a choice of two spawn points.
#define WORLD_ENTRANCE_CODE(number, side) (((number) << 8) | (side))
#define WORLD_ENTRANCE_INDEX(code) ((((((code) >> 8) - 1) << 1) & 0x1FE) | ((code) & 1))

// FIELD walkmesh units. FieldEntityInitPos converts XY to 12 fractional bits and finds Z on this triangle.
typedef struct {
    /* 0x0 */ DVECTOR fieldPos;
    /* 0x4 */ u16 triangle;
    /* 0x6 */ u16 fieldId;
    /* 0x8 */ u8 directions[4]; // WORLD reads the first of four identical bytes
} WorldEntrance;                // size: 0xC

extern WorldEntrance g_WorldEntrances[];

VECTOR g_WorldSavedPosition;
s32 g_WorldHighwindRefitted;
WorldSavedActor* g_WorldSavedActors;

s32 g_WorldExit;
s32 g_WorldExitField;
s32 g_WorldExitBattle;
#ifdef WORLD_BATTLE_HAS_TIMER
s32 g_WorldCountdownOn;
#endif

void WorldAbortModelLoading(void);
void WorldSetHighwindRefitted(s32 on);
s32 WorldIsHighwindRefitted(void);
s32 WorldGetDataFile(void);
s32 WorldIsBeforeHighwindMusic(void);
s32 WorldGetSavedMap(void);
void WorldReadSavemap(s32* exit, s32* field, s32 isNotSnow);
void WorldWriteSavemap(void);
void WorldGetExit(s32* exit, s32* field, s32* battle);
void WorldRestoreVehicle(void);
void WorldSetFieldToLoad(s32 entranceCode);
void WorldSetBattleToLoad(s32 scene);
#ifdef WORLD_BATTLE_HAS_TIMER
void WorldStartCountdown(s32 seconds);
void WorldCountdownReset(void);
#endif
void WorldExitToTitle(void);
s32 WorldGetExitKind(void);
s32 WorldGetExitField(void);
s32 WorldGetPcCharModelIdFromParty(void);
void WorldSyncPartyAndPcModel(void);

#endif
