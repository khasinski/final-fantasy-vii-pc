//! PSYQ=3.3 CC1=2.6.3
// What the world map takes over from the saved game and leaves there, and where the player goes from here.
#include "world_actor.h"
#include "world_camera.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_terrain.h"
#include "world_ui.h"
#include <main/cd.h>

#define CAMERA_ANGLE_MASK 0xFFF
#define CAMERA_VIEW_SHIFT 12
#define CAMERA_VIEW_MASK 3
#define MINIMAP_MODE_SHIFT 14
#define FIRST_CHECKED_BYTE 0x380 // of the memory banks: the part of the world map
#define NUM_CHECKED_BYTES 0x80
#define YUFFIE_ENTRANCE WORLD_ENTRANCE_CODE(33, 0) // field 573

enum { MODEL_HIGHWIND_WITH_CHOCOBO = 43 };
// From PROGRESS_HIGHWIND on the Highwind is on the map, its own music only comes with PROGRESS_HIGHWIND_MUSIC
enum { PROGRESS_HIGHWIND = 1000, PROGRESS_HIGHWIND_MUSIC = 1200, PROGRESS_LATE = 1580, PROGRESS_REFITTED = 1620 };

#define PROGRESS (*(u16*)Savemap.memory_bank_1)
#define MENU_LOCKED (*(u16*)&Savemap.memory_bank_1[BANK1_MENU_LOCKED_LO])
#define COUNTDOWN_ON Savemap.memory_bank_1[BANK1_COUNTDOWN]
#define ULTIMATE_WEAPON_DEFEATED (Savemap.memory_bank_1[BANK1_MIXED_FLAGS] & BANK1_ULTIMATE_WEAPON_DEFEATED)

// Memory bank 4 ends with the state of the world map
#define CRATER_CHANGED (Savemap.memory_bank_4[0x86] & 0x10)

#define MAP_PARTY (&Savemap.memory_bank_2[BANK2_FIELD_PARTY])
#define IS_IN_PARTY(member) (MAP_PARTY[0] == (member) || MAP_PARTY[1] == (member) || MAP_PARTY[2] == (member))

void WorldSyncPartyMembers(u8* slots, u8* next, s32 notify);

void WorldAbortModelLoading(void) {
    SystemCdromAbortLoading();
    g_WorldCharacterLoading = 0;
}

// After the refit the airship flies without its propellers
void WorldSetHighwindRefitted(s32 on) { g_WorldHighwindRefitted = on; }

s32 WorldIsHighwindRefitted(void) { return g_WorldHighwindRefitted; }

// The number of the file with the textures and scripts of the map, which follows the story
#ifndef WORLD_STAGE_USES_CRATER_FLAG
s32 WorldGetDataFile(void) {
    s32 file;

    if (PROGRESS >= PROGRESS_HIGHWIND) {
        file = ULTIMATE_WEAPON_DEFEATED;
        if (PROGRESS >= PROGRESS_REFITTED) {
            file |= 2;
        }
        if (PROGRESS >= PROGRESS_LATE) {
            return (file | 4) + 1;
        }
        return file + 1;
    }
    return 0;
}
#else
s32 WorldGetDataFile(void) {
    s32 isDefeated;
    s32 isRefitted;

    if (PROGRESS >= PROGRESS_HIGHWIND) {
        if (PROGRESS < PROGRESS_LATE) {
            isDefeated = ULTIMATE_WEAPON_DEFEATED;
            if (PROGRESS >= PROGRESS_REFITTED) {
                return (isDefeated | 2) + 1;
            }
            return isDefeated + 1;
        }
        isRefitted = PROGRESS >= PROGRESS_REFITTED;
        if (CRATER_CHANGED) {
            return (isRefitted | 2) + 5;
        }
        return isRefitted + 5;
    }
    return 0;
}
#endif

s32 WorldIsBeforeHighwindMusic(void) {
    u16 progress = PROGRESS;
    return progress >= PROGRESS_HIGHWIND && progress < PROGRESS_HIGHWIND_MUSIC;
}

s32 WorldGetSavedMap(void) { return WORLD_SAVE.map; }

void WorldReadSavemap(s32* exit, s32* field, s32 isNotSnow) {
    VECTOR position;
    WorldSavedFlag* flag;
    u32 view;
    u16* camera;
    s32 i;
    s32 sum;

    sum = 0;
    for (i = FIRST_CHECKED_BYTE; i < FIRST_CHECKED_BYTE + NUM_CHECKED_BYTES; i++) {
        sum += Savemap.memory_bank_1[i];
    }
    if (sum & 0xFF) {
        WorldDebugError(2);
    }
    if (exit != NULL) {
        g_WorldExit = *exit;
    } else {
        g_WorldExit = WORLD_EXIT_FIELD;
    }
    if (field != NULL) {
        g_WorldExitField = *field;
    } else {
        g_WorldExitField = 0;
    }
    view = (WORLD_SAVE.camera >> CAMERA_VIEW_SHIFT) & CAMERA_VIEW_MASK;
    WorldSetCamView(view < VIEW_AIRSHIP ? view : VIEW_HIGH);
    if ((g_WorldExit == WORLD_EXIT_FIELD && g_WorldExitField == 0) || (u32)(g_WorldExit - WORLD_EXIT_BATTLE) < 2) {
        WorldSetCamRot(WORLD_SAVE.camera & CAMERA_ANGLE_MASK);
    }
    camera = &WORLD_SAVE.camera; // GCC uses this address as the base for the remaining save data.
    WorldUiMapSetMode(*camera >> MINIMAP_MODE_SHIFT);
    WorldSyncPartyMembers(MAP_PARTY, Savemap.partyID, 0);
#ifdef WORLD_SEED_FROM_TIMER_FRACTION
    WorldRandomInit(Savemap.game_timer_fraction);
#else
    WorldRandomInit(Savemap.time);
#endif
    WorldBridgesRestore(WORLD_SAVE.bridges);
    WorldBridgeSetBlocked(WORLD_SAVE.bridgeBlocked);
    WorldInitAllEntityStructs(WORLD_SAVE.actors);
    if (isNotSnow) {
        MENU_LOCKED &= ~MENU_PHS_AND_SAVE;
    } else {
        WorldSnowReset(WORLD_SAVE.nextFlag);
        if (g_WorldExit == WORLD_EXIT_BATTLE) {
            for (i = 0, flag = WORLD_SAVE.snowFlags; i < NUM_SNOW_FLAGS; i++) {
                if (flag->packed != 0) {
                    WorldInsertInEntityStructList();
                    WorldInitActiveEntityStruct(i + MODEL_FLAG);
                    position.vx = flag->pos.x;
                    position.vy = 0;
                    position.vz = flag->pos.z;
                    WorldSetActiveEntityPos(&position);
                }
                flag++;
            }
        } else {
            WorldSavedFlag* slot;

            for (i = NUM_SNOW_FLAGS - 1, slot = &WORLD_SAVE.snowFlags[NUM_SNOW_FLAGS - 1]; i >= 0; i--, slot--) {
                slot->packed = 0;
            }
        }
    }
#ifdef WORLD_BATTLE_HAS_TIMER
    WorldCountdownReset();
#endif
}

void WorldWriteSavemap(void) {
    VECTOR position;
    WorldSavedFlag* flag;
    u8* map;
    s32 i;
    s32 sum;

    if (WorldGetCameraView() == VIEW_HIGH && WorldGetMapId() != WORLD_MAP_SNOW) {
        WorldSetCamRot(0);
    }
    WORLD_SAVE.camera = (WorldGetRealCamRot() & CAMERA_ANGLE_MASK) |
                        ((WorldGetCameraView() << CAMERA_VIEW_SHIFT) & (CAMERA_VIEW_MASK << CAMERA_VIEW_SHIFT)) |
                        (WorldUiMapGetMode() << MINIMAP_MODE_SHIFT);
    WORLD_SAVE.model = WorldGetModelIdFromPcEntity();
    if (WORLD_SAVE.model == MODEL_HIGHWIND && WorldModelIsChocobo(WorldScriptGetTopFromStoreStack())) {
        WORLD_SAVE.model = MODEL_HIGHWIND_WITH_CHOCOBO;
    }
    WorldActorsSave();
    map = &WORLD_SAVE.map; // Keep this address across the bridge calls.
    *map = WorldGetMapId();
    WORLD_SAVE.bridges = WorldBridgesSave();
    WORLD_SAVE.bridgeBlocked = WorldBridgeIsBlocked();
    if (*map == WORLD_MAP_SNOW) {
        WORLD_SAVE.nextFlag = WorldSnowGetNextFlag();
        for (i = 0, flag = WORLD_SAVE.snowFlags; i < NUM_SNOW_FLAGS; i++, flag++) {
            if (WorldSetActiveEntityWithModelId(i + MODEL_FLAG)) {
                WorldGetPosFromActiveEntity(&position);
                flag->packed = (u16)position.vx | (position.vz << 16);
            } else {
                flag->packed = 0;
            }
        }
    }
    sum = 0;
    for (i = FIRST_CHECKED_BYTE; i < FIRST_CHECKED_BYTE + NUM_CHECKED_BYTES - 1; i++) {
        sum += Savemap.memory_bank_1[i];
    }
    WORLD_SAVE.checksum = -sum;
}

// Tells the caller of the module where the player goes, locks the menu entries again and saves the state of the map
void WorldGetExit(s32* exit, s32* field, s32* battle) {
    if (exit != NULL) {
        *exit = g_WorldExit;
    }
    if (field != NULL) {
        *field = g_WorldExitField;
    }
    if (battle != NULL) {
#ifndef WORLD_BATTLE_HAS_TIMER
        *battle = g_WorldExitBattle;
#else
        s32 flags = g_WorldExitBattle;

        if (g_WorldCountdownOn) {
            flags |= WORLD_BATTLE_TIMER_FLAG;
        }
        *battle = flags;
#endif
    }
    MENU_LOCKED |= MENU_PHS_AND_SAVE;
    WorldWriteSavemap();
}

// Puts the player back into the vehicle in which the map was left
void WorldRestoreVehicle(void) {
    u32 model;

    model = WORLD_SAVE.model;
    if (model >= MODEL_HIGHWIND) {
        if (model >= MODEL_HIGHWIND_WITH_CHOCOBO) {
            WorldSetActiveEntityWithModelId(MODEL_CHOCOBO);
            WorldPlayerBoard();
            model = MODEL_HIGHWIND;
        }
        WorldSetActiveEntityWithModelId(model);
        WorldPlayerBoard();
        WorldSetPlayerDirection(WorldGetActiveEntityTotalRot());
    }
}

// Keep the script code for WORLD. MAIN takes the destination field id from eventCmdParam.
// Bug: a number below 0x100, as for diving, reads behind the table. No field is loaded then, the map starts again
void WorldSetFieldToLoad(s32 entranceCode) {
    WorldEntrance* entrance;

    entrance = &g_WorldEntrances[WORLD_ENTRANCE_INDEX(entranceCode)];
    g_FieldState.eventCmdParam = entrance->fieldId;
    g_FieldState.pcPosX = entrance->fieldPos.vx;
    g_FieldState.pcPosY = entrance->fieldPos.vy;
    g_FieldState.pcPosI = entrance->triangle;
    g_WorldExit = WORLD_EXIT_FIELD;
    g_WorldExitField = entranceCode;
    g_FieldState.pcDirection = entrance->directions[0];
}

void WorldSetBattleToLoad(s32 battle) {
    if (battle & WORLD_BATTLE_YUFFIE) {
        // Leave the field spawn ready for MAIN on victory. The immediate exit still leads to BATTLE.
        WorldSetFieldToLoad(YUFFIE_ENTRANCE);
    }
    g_WorldExit = WORLD_EXIT_BATTLE;
    g_WorldExitBattle = battle;
}

#ifdef WORLD_BATTLE_HAS_TIMER
void WorldStartCountdown(s32 seconds) {
    volatile u32* timer = &Savemap.countdown_timer_seconds; // without the pointer the code differs

    *timer = seconds;
    g_WorldCountdownOn = 1;
    COUNTDOWN_ON = 1;
}

void WorldCountdownReset(void) {
    g_WorldCountdownOn = 0;
    COUNTDOWN_ON = 0;
}
#endif

void WorldExitToTitle(void) {
    g_WorldExit = WORLD_EXIT_TITLE;
    g_WorldExitField = 0;
    g_WorldExitBattle = 0;
}

s32 WorldGetExitKind(void) { return g_WorldExit; }

s32 WorldGetExitField(void) { return g_WorldExitField; }

void WorldSyncPartyMembers(u8* slots, u8* next, s32 notify) {
    s32 before;
    s32 after;
    s32 changed;
    s32 mask;
    u32 i;
    u8 id;

    before = (1 << slots[0]) | (1 << slots[1]) | (1 << slots[2]);
    after = (1 << next[0]) | (1 << next[1]) | (1 << next[2]);
    if (notify) {
        WorldBuildPartyChangeLists(before, after);
    }
    changed = before & ~after;
    for (i = 0; i < NUM_PARTY; i++) {
        mask = 1 << slots[i];
        if (changed & mask) {
            slots[i] = CHAR_EMPTY;
        }
    }
    changed = ~before & after;
    i = 0;
    for (id = 0; changed != 0; changed = (u32)changed >> 1, id++) {
        if (changed & 1) {
            for (; i < NUM_PARTY; i++) {
                if (slots[i] == CHAR_EMPTY) {
                    break;
                }
            }
            if (i >= NUM_PARTY) {
                return;
            }
            slots[i++] = id;
        }
    }
}

s32 WorldGetPcCharModelIdFromParty(void) {
    if (!IS_IN_PARTY(CHAR_CLOUD)) {
        if (!IS_IN_PARTY(CHAR_TIFA)) {
            return IS_IN_PARTY(CHAR_CID) ? MODEL_CID : MODEL_CLOUD;
        }
        return MODEL_TIFA;
    }
    return MODEL_CLOUD;
}

void WorldSyncPartyAndPcModel(void) {
    void (*setModel)();
    s32 model;

    WorldSyncPartyMembers(MAP_PARTY, Savemap.partyID, WorldGetMapId() != WORLD_MAP_UNDERWATER);
    if (WorldGetMapId() != WORLD_MAP_UNDERWATER) {
        model = WorldGetPcCharModelIdFromParty() & 0xFF;
        setModel = WorldScriptIsDataInStoreStack() ? WorldScriptSetFirstToStoreStack : WorldSetPcEntityModelId;
        setModel(model);
    }
}
