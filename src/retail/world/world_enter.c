//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_effects.h"
#include "world_encounters.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_sound.h"
#include "world_stream.h"
#include "world_terrain.h"
#include "world_ui.h"

#define SHORT_PRESS 15 // frames
// one bit for each terrain on which the player can get off
#ifdef RETAIL_JP
#define TERRAINS_CHOCOBO_STOPS 0x231B0F03
#else
#define TERRAINS_CHOCOBO_STOPS 0x221B0F03
#endif
#define TERRAINS_BRONCO_STOPS 0x70
#define TERRAINS_BUGGY_STOPS 0x221B0F83
#define ANIMATION_ON_CHOCOBO 2 // of the rider who gets off, until the script changes it

#define IS_BUTTON_HELD(buttons)                                                                                        \
    (!WorldIsPlayerOnChocobo() ? (buttons) & PAD_CROSS : (buttons) & (PAD_ARROWS | PAD_CROSS))

void WorldPlayerEnterInit(void) {
    g_WorldEnterState = ENTER_NONE;
    g_WorldEnterDelay = 0;
    g_WorldStoredModelsEnd = g_WorldStoredModels;
    g_WorldBroncoFlies = 0;
    g_WorldEnterHeld = 0;
}

// Moves the player away from the vehicle: 300 to the side, or forward from the Tiny Bronco and the submarine.
// Only these use the distance, 0 is a usual one
void WorldMovePcEntityByDistance(s32 distance) {
    SVECTOR step;
    s32 model;

    WorldPlayerStepBack();
    WorldSetPcEntityAsActiveEntity();
    step.vx = step.vy = 0;
    model = WorldGetModelIdFromPcEntity();
    if (model == MODEL_TINY_BRONCO || model == MODEL_SUBMARINE) {
        step.vz = distance != 0 ? distance : WorldPlayerIsFlying() ? 100 : 800;
        WorldRotateVectorByYAngle(&step, WorldGetPcEntityTotalRot());
    } else {
        step.vz = 300;
        WorldRotateVectorByYAngle(&step, WorldGetPcEntityTotalRot() + FULL_TURN / 4);
    }
    WorldMoveActiveEntity(step.vx, step.vz);
}

void WorldScriptPushToStoreStack(u8 model) {
    if (g_WorldStoredModelsEnd < &g_WorldStoredModels[NUM_STORED_MODELS]) {
        *g_WorldStoredModelsEnd++ = model;
    }
}

u8 WorldScriptPopFromStoreStack(void) {
    return g_WorldStoredModels < g_WorldStoredModelsEnd ? *--g_WorldStoredModelsEnd : 0;
}

u8 WorldScriptGetTopFromStoreStack(void) {
    return g_WorldStoredModels < g_WorldStoredModelsEnd ? g_WorldStoredModelsEnd[-1] : 0;
}

void WorldScriptSetFirstToStoreStack(u8 model) { g_WorldStoredModels[0] = model; }

s32 WorldScriptIsDataInStoreStack(void) { return g_WorldStoredModels < g_WorldStoredModelsEnd; }

// Gets on the active actor, or takes off with the Tiny Bronco
void WorldPlayerBoard(void) {
    VECTOR position;

    if (WorldGetModelIdFromPcEntity() == MODEL_TINY_BRONCO && g_WorldBroncoFlies) {
        WorldPlayerSetFlying(1);
        WorldSetBoarding(1);
        return;
    }
    if (WorldIsActiveEntitySeparateFromPcEntity()) {
        WorldGetPosFromActiveEntity(&position);
        WorldCameraFollow(&position, WorldGetModelIdFromActiveEntity() == MODEL_HIGHWIND ? -1 : 1);
        WorldScriptPushToStoreStack(WorldGetModelIdFromPcEntity());
        if (WorldActorIsChocobo()) {
            WorldLinkPcToActiveEntity();
            PlayMusicTrack(MUSIC_CHOCOBO);
            return;
        }
        WorldPlayerRemoveRider();
        WorldPlayerFree();
        WorldSetActiveEntityAsPcEntity();
        switch (WorldGetModelIdFromPcEntity()) {
        case MODEL_HIGHWIND:
            WorldPlayerSetFlying(1);
            WorldSetBoarding(1);
            WorldEffectStartGrowing();
            if (WorldGetCurrentMusicTrack() < FIRST_LATE_TRACK) {
                PlayMusicTrack(WorldIsBeforeHighwindMusic() ? MUSIC_OVERWORLD : MUSIC_HIGHWIND);
            }
            break;
        case MODEL_BUGGY:
            ToggleAmbientSound(SOUND_BUGGY);
            break;
        }
    }
}

s32 WorldPlayerCanGetOff(void) {
    s32 terrain = WorldGetPcEntityTerrainId();

    if (WorldIsPlayerOnChocobo()) {
        return (TERRAINS_CHOCOBO_STOPS >> terrain) & 1;
    }
    switch (WorldGetModelIdFromPcEntity()) {
    case MODEL_HIGHWIND:
        return terrain == TERRAIN_GRASS;
    case MODEL_TINY_BRONCO:
        return (TERRAINS_BRONCO_STOPS >> terrain) & 1;
    case MODEL_BUGGY:
        return (TERRAINS_BUGGY_STOPS >> terrain) & 1;
    case MODEL_SUBMARINE:
        return 1;
    }
    return 0;
}

void WorldPlayerGetOff(void) {
    s32 model = WorldGetModelIdFromPcEntity();

    if (g_WorldEnterState == ENTER_NONE) {
        if (WorldPlayerCanGetOff()) {
            if (model == MODEL_HIGHWIND || (model == MODEL_TINY_BRONCO && WorldPlayerIsFlying())) {
                WorldSetBoarding(-1);
            } else {
                WorldSetInputOn(0, INPUT_OFF_BOARDING);
            }
            g_WorldEnterState = ENTER_REQUESTED;
            if (model == MODEL_HIGHWIND || model == MODEL_WILD_CHOCOBO) {
                WorldScriptDisableForPcEntity(1);
            }
        }
        if (WorldGetPcEntityTerrainId() == TERRAIN_CRATER) {
            WorldStartEvent(EVENT_ENTER_CRATER);
        }
    }
}

void WorldPlayerStartLeaving(void) { g_WorldEnterState = ENTER_REQUESTED; }

// Gets on or off what the player stands next to. Runs in each frame, active is set by the scripts.
void WorldPlayerEnter(s32 active) {
    VECTOR position;
    VECTOR previous;
    s16 direction;
    s32 rider;
    s32 model;
    s32 fromHighwind;
    s32 buttons;

    fromHighwind = WorldGetModelIdFromPcEntity() == MODEL_HIGHWIND;
    if (g_WorldEnterDelay != 0) {
        g_WorldEnterDelay--;
        return;
    }
    if (WorldGetBoarding() == 0 && WorldGetMapId() != WORLD_MAP_SNOW) {
        buttons = InputReadPads();
        if (g_WorldEnterState == ENTER_NONE && active == 1) {
#ifdef RETAIL_JP
            WorldSetCollidingActorAsActiveEntity();
#endif
            WorldPlayerBoard();
        } else if (WorldIsInputOn() && !IS_BUTTON_HELD(buttons) && g_WorldEnterHeld > 0 &&
                   g_WorldEnterHeld < SHORT_PRESS &&
                   (!WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) ||
                    WorldGetPcEntityTerrainId() == TERRAIN_INLET)) {
            WorldPlayerGetOff();
        } else if (g_WorldEnterState == ENTER_REQUESTED) {
            g_WorldEnterState = ENTER_LEAVES;
        } else if (g_WorldEnterState == ENTER_LEAVES) {
            g_WorldEnterState = ENTER_NONE;
            WorldSetPcEntityAsActiveEntity();
            model = WorldGetModelIdFromActiveEntity();
            WorldGetPosFromActiveEntity(&position);
            WorldGetPos2FromActiveEntity(&previous);
            WorldSetInputOn(1, INPUT_OFF_BOARDING);
            if (position.vx != previous.vx || position.vz != previous.vz) {
                WorldEncounterDelay();
                if (fromHighwind) {
                    WorldPlayerSetFlying(0);
                    WorldScriptDisableForPcEntity(0);
                }
                WorldActorStepBack();
                WorldSetCameraRoll(0);
                if (model == MODEL_TINY_BRONCO && WorldPlayerIsFlying()) {
                    WorldPlayerSetFlying(0);
                } else {
                    if (model == MODEL_WILD_CHOCOBO) {
                        WorldScriptDisableForPcEntity(0);
                    }
                    WorldActorStartScript(model, FUNCTION_LEFT);
                    if (model == MODEL_WILD_CHOCOBO) {
                        WorldScriptDisableForPcEntity(1);
                    }
                    if (WorldActorIsChocobo()) {
                        direction = WorldGetRotBetweenPoints(&previous, &position) - FULL_TURN / 4;
                        WorldSetActiveEntityDirectionAndRot(direction);
                        WorldScriptPopFromStoreStack();
                        WorldActorPutDownRider();
                        if (model < MODEL_FIRST_CHOCOBO) {
                            WorldSetActiveEntityAsPcEntity();
                        }
                        WorldSetActiveEntityAnimId(ANIMATION_ON_CHOCOBO);
                        WorldSetActiveEntityDirectionAndRot(direction);
                        PlayMusicTrack(MUSIC_OVERWORLD);
                        WorldSetInputOn(0, INPUT_OFF_CHOCOBO);
                        if (model == MODEL_WILD_CHOCOBO) {
                            WorldTrackRequestRestart();
                        } else if (model >= MODEL_FIRST_CHOCOBO) {
                            WorldSetActiveEntityWithModelId(WorldGetPcCharModelIdFromParty());
                            WorldSetActiveEntityAsPcEntity();
                        }
                        WorldStoreChocoboPosition(&position);
                    } else {
                        WorldInsertInEntityStructList();
                        rider = WorldScriptPopFromStoreStack();
                        if (WorldModelIsChocobo(rider)) {
                            WorldInitActiveEntityStruct(WorldScriptGetTopFromStoreStack());
                            WorldSetActiveEntityAsPcEntity();
                            WorldInsertInEntityStructList();
                            WorldInitActiveEntityStruct(rider);
                            WorldLinkPcToActiveEntity();
                        } else {
                            WorldInitActiveEntityStruct(rider);
                            WorldSetActiveEntityAsPcEntity();
                            if (fromHighwind) {
                                WorldUiMapRestoreMode();
                            }
                        }
                        WorldSetPcEntityPosAndAltPos(&position);
                        if (WorldIsPlayerOnChocobo()) {
                            PlayMusicTrack(MUSIC_CHOCOBO);
                        } else {
                            PlayMusicTrack(MUSIC_OVERWORLD);
                        }
                        if (model == MODEL_BUGGY) {
                            ToggleAmbientSound(-SOUND_BUGGY);
                        } else if (model == MODEL_TINY_BRONCO) {
                            ToggleAmbientSound(-SOUND_TINY_BRONCO);
                        }
                        WorldCameraFollow(&position, 1);
                    }
                }
            } else {
                if (WorldGetModelIdFromPcEntity() == MODEL_HIGHWIND ||
                    WorldGetModelIdFromPcEntity() == MODEL_WILD_CHOCOBO) {
                    WorldScriptDisableForPcEntity(0);
                }
                if (fromHighwind || (WorldGetModelIdFromPcEntity() == MODEL_TINY_BRONCO && WorldPlayerIsFlying())) {
                    WorldSetBoarding(1);
                }
            }
        }
        if (buttons & PAD_CROSS) {
            g_WorldEnterHeld++;
            return;
        }
        g_WorldEnterHeld = 0;
    }
}

s32 WorldGetEnterState(void) { return g_WorldEnterState; }

void WorldSetBroncoFlies(s32 flies) { g_WorldBroncoFlies = flies; }
