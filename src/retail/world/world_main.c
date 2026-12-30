//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_effects.h"
#include "world_encounters.h"
#include "world_light.h"
#include "world_messages.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_terrain.h"
#include "world_track.h"
#include "world_ui.h"
#include "world_zolom.h"
#include <libetc.h>

#define FIRST_FRAME (-15) // the scripts and the camera settle before the picture is shown
#define TILT_ON 0x80      // of the average, which reaches 249 when the input stays 1
#define TILT_DELAY 15     // frames
#define TILT_STEP 5
#define TILT_MAX 350

#ifndef WORLD_CACHE_STORY_STAGE
#define STORY_STAGE() WorldGetDataFile()
#define IS_REFITTED_STAGE() (((u32)(WorldGetDataFile() - 1) >> 1) & 1)
#else
#define STORY_STAGE() stage
#define IS_REFITTED_STAGE() (stage == 3 || stage == 4 || stage == 6 || stage == 8)
#endif

#define DIVE_SPEED 20
#define SKIPPED_BATTLE_FRAMES 30 // the player is drawn twice as near, then the music of before returns

// Tilts the camera when the ground hides the player for a while, and back when it does not. WorldDrawTriangles sets the
// input for a near triangle around the point 160, 160 of the screen
void WorldCameraUpdateTilt(void) {
    if (g_WorldState == WORLD_STATE_RUNNING && g_WorldMapId != WORLD_MAP_UNDERWATER) {
        g_WorldTiltAverage = (g_WorldTiltAverage * 7 + (g_WorldTiltInput << 8)) >> 3;
        g_WorldTiltOn = g_WorldTiltAverage > TILT_ON;
        g_WorldTiltFrames = g_WorldTiltOn ? g_WorldTiltFrames + 1 : 0;
        if (g_WorldTiltWasOn != g_WorldTiltOn) {
            g_WorldTiltMoving = 0;
            g_WorldTiltDelay = TILT_DELAY;
        }
        if (WorldIsPcEntityMoving() || g_WorldTiltFrames >= TILT_DELAY) {
            if (g_WorldTiltDelay-- < 0) {
                g_WorldTiltMoving = 1;
            }
        }
        if (g_WorldTiltMoving) {
            if (g_WorldTiltOn) {
                if (g_WorldCameraTilt > -TILT_MAX) {
                    g_WorldCameraTilt -= TILT_STEP;
                }
            } else if (g_WorldCameraTilt < 0) {
                g_WorldCameraTilt += TILT_STEP;
            }
        }
        g_WorldTiltWasOn = g_WorldTiltOn;
    }
}

void WorldSubmarineFloatToPlanet(void) {
    g_WorldState = WORLD_STATE_SURFACING;
    g_WorldDiveSpeed = DIVE_SPEED;
    WorldSetFieldToLoad(0);
    WorldSetInputOn(0, INPUT_OFF_LEAVING);
    WorldSetFadeOut(16, FADE_BLACK);
}

void WorldSubmarineSubmergeUnderwater(void) {
    g_WorldState = WORLD_STATE_SINKING;
    g_WorldDiveSpeed = -DIVE_SPEED;
    WorldSetFieldToLoad(0);
    WorldSetInputOn(0, INPUT_OFF_LEAVING);
    WorldSetFadeOut(16, FADE_BLACK);
}

// Starts the map again, as if the player came from this field
void WorldRestartFromField(s32 entranceCode) {
    WorldSetFieldToLoad(entranceCode);
    g_WorldState = WORLD_STATE_FIELD;
}

void WorldEnterField(s32 entranceCode) {
    if (g_WorldState <= WORLD_STATE_STARTING) {
        g_WorldCameraTransitionPitch = 0;
        g_WorldCameraTransitionDistance = 0;
        g_WorldSkyVisible = 1;
        g_WorldState = WORLD_STATE_RUNNING;
    }
    if (g_WorldState == WORLD_STATE_RUNNING) {
        g_WorldState = WORLD_STATE_ENDING;
        WorldSetInputOn(0, INPUT_OFF_LEAVING);
        WorldSetFieldToLoad(entranceCode);
    }
}

void WorldStartBattle(s32 scene) {
    if (g_WorldState <= WORLD_STATE_STARTING) {
        g_WorldCameraTransitionPitch = 0;
        g_WorldCameraTransitionDistance = 0;
        g_WorldSkyVisible = 1;
        g_WorldState = WORLD_STATE_RUNNING;
    }
    if (g_WorldState > WORLD_STATE_STARTING && g_WorldState < WORLD_STATE_ENDING) {
        if (g_BattleLock == 0) {
            g_WorldState = WORLD_STATE_ENDING;
            WorldSetInputOn(0, INPUT_OFF_LEAVING);
            WorldSetBattleToLoad(scene);
            return;
        }
        g_WorldSkippedBattleFrames = SKIPPED_BATTLE_FRAMES;
        WorldResetStepsAfterEntering();
    }
}

void WorldResetGame(void) {
    if (g_WorldState <= WORLD_STATE_STARTING) {
        g_WorldCameraTransitionPitch = 0;
        g_WorldCameraTransitionDistance = 0;
        g_WorldSkyVisible = 1;
        g_WorldState = WORLD_STATE_RUNNING;
    }
    if (g_WorldState == WORLD_STATE_RUNNING) {
        g_WorldState = WORLD_STATE_ENDING;
        WorldSetInputOn(0, INPUT_OFF_LEAVING);
        WorldExitToTitle();
    }
}

s32 WorldGetCamViewAndMode(void) { return (g_WorldCameraView & 3) | ((WorldUiMapGetMode() << 2) & 0xC); }

void WorldSetCamViewAndMode(s32 view) {
    WorldSetCamView(view & 3);
    WorldUiMapSetMode((view >> 2) & 3);
}

u8* WorldGetAreaName(s16 area) {
    if (area < 0) {
        return NULL;
    }
    if (area >= g_WorldMessageFile.list.count) {
        return NULL;
    }
    return &g_WorldMessageFile.bytes[g_WorldMessageFile.list.offsets[area]];
}

// The sign which blinks while the blocks are read
void WorldInitWaitSign(void) {
    s32 i;

    g_WorldWaitState = WAIT_OFF;
    for (i = 0; i < 2; i++) {
        setSprt(&g_WorldWaitSprites[i]);
        SetDrawMode(&g_WorldWaitDrawModes[i], 0, 0, getTPage(0, 0, 576, 256), NULL);
    }
}

void WorldWaitForBlocks(s32 state) {
    switch (state) {
    case WAIT_START:
        WorldSetInputOn(0, INPUT_OFF_LOADING);
        WorldSetFadeOut(4, FADE_BLACK);
        break;
    case WAIT_END:
        WorldSetInputOn(1, INPUT_OFF_LOADING);
        WorldSetFadeIn(16, FADE_BLACK);
        state = WAIT_OFF;
        break;
    }
    g_WorldWaitState = state;
}

void WorldDrawWaitSign(void) {
    s32 slot;
    s32 vsync;

    slot = WorldGetCurrRenderBufferId();
    switch (g_WorldWaitState) {
    case WAIT_START:
        if (WorldFadeIsStopped() != 0) {
            g_WorldWaitState = WAIT_BLINKING;
        }
        break;
    case WAIT_BLINKING:
        vsync = VSync(-1);
        g_WorldWaitSprites[slot].v0 = ((vsync >> 2) & 0x10) - 128;
        addPrim(g_WorldOt, &g_WorldWaitSprites[slot]);
        addPrim(g_WorldOt, &g_WorldWaitDrawModes[slot]);
        if ((vsync - g_WorldWaitTime) >= 4 && (vsync - g_WorldWaitTime) <= 5) {
            g_WorldWaitState = WAIT_STILL;
        }
        g_WorldWaitTime = vsync;
        break;
    case WAIT_STILL:
        g_WorldWaitSprites[slot].v0 = 160;
        addPrim(g_WorldOt, &g_WorldWaitSprites[slot]);
        addPrim(g_WorldOt, &g_WorldWaitDrawModes[slot]);
        break;
    }
}

void WorldSetCameraTurnSpeed(s32 speed) { g_WorldCameraTurnSpeed = speed; }

void WorldSetCameraTiltSpeed(s32 speed) { g_WorldCameraTiltSpeed = speed; }

void WorldSetCameraZoomSpeed(s32 speed) { g_WorldCameraZoomSpeed = speed; }

void WorldCameraUpdateTransition(void) {
    switch (g_WorldControlMode) {
    case CONTROL_PLAYER:
        g_WorldCameraTransitionPitch = 0;
        g_WorldCameraTransitionDistance = 0;
        g_WorldCameraTargetAngle += g_WorldCameraTurnSpeed;
        return;
    case CONTROL_CAMERA_MOVES:
        g_WorldCameraTargetAngle += g_WorldCameraTurnSpeed;
        g_WorldCameraTransitionDistance += g_WorldCameraZoomSpeed;
        if (g_WorldCameraTransitionDistance > 15000) {
            g_WorldCameraTransitionDistance = 15000;
        } else if (g_WorldCameraTransitionDistance < 1000) {
            g_WorldCameraTransitionDistance = 1000;
        }

        g_WorldCameraTransitionPitch += g_WorldCameraTiltSpeed;
        if (g_WorldCameraTransitionPitch > 1920) {
            g_WorldCameraTransitionPitch = 1920;
        } else if (g_WorldCameraTransitionPitch < 1152) {
            g_WorldCameraTransitionPitch = 1152;
        }
    }
}

void WorldSetCameraTransitionDistance(s32 distance) { g_WorldCameraTransitionDistance = distance; }

void WorldSetCameraTransitionPitch(s32 pitch) { g_WorldCameraTransitionPitch = pitch; }

void WorldSetChocoboKind(s32 kind) { g_WorldChocoboKind = kind; }

s32 WorldGetChocoboKind(void) { return g_WorldChocoboKind; }

// Never called
void WorldUnusedCallback(void) {}

s32 WORLD_Main(s32* source, s32* entrance, s32* battle, u8* preloadedTextures) {
    VECTOR position;
#ifdef WORLD_CACHE_STORY_STAGE
    s32 stage;
#endif
    s32 file;
    s32 value; // the map, then the height: they share a register
    s32 difference;
    s32 height;
    s32 ground;
    s32 target;

    g_WorldState = WORLD_STATE_STARTING;
    g_WorldPreloadedTextures = preloadedTextures;
    g_WorldState = WORLD_STATE_STARTING;
    while (g_WorldState < WORLD_STATE_LEAVING) {
        if (*source != WORLD_EXIT_FIELD) {
            value = WorldGetSavedMap();
        } else {
            value = WORLD_MAP_UNDERWATER;
            if (g_WorldState != WORLD_STATE_UNDERWATER) {
                if (*entrance != 30 && *entrance != 31 && *entrance != 42 && *entrance != 56) {
                    value = WORLD_MAP_OVERWORLD;
                    if (g_WorldState != WORLD_STATE_SURFACE) {
                        value = *entrance >= 60 ? WORLD_MAP_SNOW : WORLD_MAP_OVERWORLD;
                    }
                }
            }
        }
        g_WorldMapId = value;
#ifdef WORLD_CACHE_STORY_STAGE
        stage = WorldGetDataFile();
#endif
        if (*source == WORLD_EXIT_FIELD && (u32)(*entrance - 36) < 4) {
            WorldLoadTxzDataAndInit(STORY_STAGE() > 0 ? 10 : 9);
        } else {
            file = g_WorldMapId == WORLD_MAP_OVERWORLD ? STORY_STAGE() : (u16)g_WorldMapId + 9;
            file <<= 16;
            WorldLoadTxzDataAndInit(file >> 16);
        }
        WorldStopSounds();
        WorldSetHighwindRefitted(IS_REFITTED_STAGE());
        g_WorldCameraView = VIEW_HIGH;
        WorldUiMapCreate();
        WorldMapLoadingInit();
        WorldReadSavemap(source, entrance, g_WorldMapId != WORLD_MAP_SNOW);
        if (g_WorldMapId == WORLD_MAP_UNDERWATER) {
            WorldSetCamView(VIEW_BEHIND);
        }
        g_WorldCameraRotation = 0;
        WorldUpdateCameraAndFog();
        WorldPrimitivesInit();
        WorldMutexInit();
        WorldLightInit();
        WorldFadeInit();
        WorldTrackInit();
        WorldEncounterInit();
        WorldSetEncounters(1);
        WorldInitWaitSign();
        WorldDialogInit((FieldScriptHeader*)g_WorldMessages);
        WorldZolomInit();
        WorldInitOverlayTexturePrims();
        InitEffectPool();
        WorldActorsResetKawai();
        WorldPlayerEnterInit();
        WorldSetMusicVolume(127);
        WorldScriptInitVariables((WorldScripts*)g_WorldScript);
        WorldStartEvent(FUNCTION_START);
        WorldScriptRunAll();
        g_WorldFlightCeiling = WorldGetModelIdFromPcEntity() == MODEL_HIGHWIND ? HIGHWIND_CEILING : OVERWORLD_CEILING;
        if (*source == WORLD_EXIT_BATTLE || *source == WORLD_EXIT_TITLE || g_WorldState == WORLD_STATE_UNDERWATER ||
            g_WorldState == WORLD_STATE_SURFACE) {
            WorldRestoreVehicle();
            if (g_WorldState == WORLD_STATE_UNDERWATER || g_WorldState == WORLD_STATE_SURFACE) {
                WorldPlayerStepForward(WORLD_SUBMARINE_STEP);
            }
        }
        if (g_WorldMapId == WORLD_MAP_UNDERWATER) {
            WorldPlayerSetFlying(1);
            WorldSetPcEntityY(SEA_LEVEL);
        }
        WorldLoadFirstBlocks();
        WorldGetModelDataByModelId(WorldGetPcCharModelIdFromParty());
        if (WorldGetCurrentMusicTrack() < FIRST_LATE_TRACK) {
            WorldSetMusicForced(1);
        }
        if (WorldGetCurrentMusicTrack() != 0) {
            WorldPlayCurrentMusicTrack();
        } else {
            PlayMusicTrack(MUSIC_OVERWORLD);
        }
        WorldHandleButtons();
        g_WorldState = FIRST_FRAME;
        while (g_WorldState < WORLD_STATE_UNDERWATER) {
            WorldPrepareForRender();
            g_WorldTiltInput = 0;
            WorldPrepareEntities();
            WorldGetPosFromPcEntity(&position);
            difference = DISTANCE(position.vy, g_WorldCameraTargetHeight);
            if (g_WorldControlMode != CONTROL_CAMERA_FIXED) {
                if (WorldIsPcEntityMoving() || difference > 200) {
                    target = (g_WorldCameraTargetHeight * 7 + position.vy) >> 3;
                } else if (difference > 50) {
                    target = position.vy <= g_WorldCameraTargetHeight ? g_WorldCameraTargetHeight - 50
                                                                      : g_WorldCameraTargetHeight + 50;
                } else {
                    target = position.vy;
                }
                value = target;
                g_WorldCameraTargetHeight = value;
            }
            WorldHandleButtons();
            WorldCameraUpdateTransition();
            WorldGetPosFromPcEntity(&position);
            WorldUpdateLightingFromPoints(&position);
            WorldScriptRunAll();
            WorldCalcViewMatrix(g_WorldCameraAngle);
            WorldUpdateStreamingAndPlayer(g_WorldCameraAngle, 1);
            WorldUpdateGroundEvent();
            WorldCameraUpdateTilt();
            WorldUpdateState();
            if (g_WorldState < WORLD_STATE_LEAVING) {
                WorldDialogUpdate();
            }
            WorldBridgesUpdate();
            if ((g_WorldCameraView == VIEW_AIRSHIP && g_WorldBoarding == 0) ||
                (g_WorldMapId == WORLD_MAP_UNDERWATER && WorldPlayerIsReady())) {
                WorldGetPosFromPcEntity(&position);
                height = WorldGetPcEntityOriginalY();
                ground = height + 200;
                g_WorldCanRise = ground < position.vy;
                if (!g_WorldCanRise && !g_WorldBoarding) {
                    if (WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK)) {
                        WorldSetPcEntityY(ground > SEA_LEVEL ? SEA_LEVEL : ground);
                    } else if (WorldGetModelIdFromPcEntity() == MODEL_HIGHWIND || height < OVERWORLD_CEILING) {
                        WorldSetPcEntityY(ground);
                    } else {
                        WorldPlayerStepBack();
                    }
                }
            }
            WorldUpdateSkyboxOverlayVertexes(g_WorldCameraAngle);
            WorldHorizonDraw(g_WorldCameraAngle);
            WorldDrawWaitSign();
            WorldFadeRender();
            if (g_WorldState < WORLD_STATE_LEAVING && g_WorldMapId != WORLD_MAP_SNOW) {
                WorldUiMapUpdate(g_WorldCameraAngle);
            }
            WorldPlayerEnter(0);
            WorldTrackRun();
            SetGeomScreen(g_WorldScreenDistance);
            if (g_WorldState >= 0) {
                WorldDrawActors();
            }
            WorldUpdateEffects();
            WorldUpdateZolom();
            WorldUpdateLoading();
            if (g_WorldState == WORLD_STATE_RUNNING) {
                WorldUpdateEncounter();
            }
            WorldRenderAll(g_WorldFrameSteps == 1 ? g_WorldFrameSteps - 1 : g_WorldFrameSteps);
            if ((InputReadPadsRaw() & SOFT_RESET_BUTTONS) == SOFT_RESET_BUTTONS) {
                WorldResetGame();
            }
        }
        WorldStartEvent(FUNCTION_END);
        while (WorldScriptIsAnyScriptRuns()) {
            WorldScriptRunAll();
        }
        WorldAbortMapLoadingWrapper();
        WorldGetExit(source, entrance, battle);
        if (*source == WORLD_EXIT_BATTLE) {
            WorldAddMutexPriority(LOADS_PARTY);
            WorldUpdateParty();
        }
        WorldStopSounds();
        while (DrawSync(1)) {
        }
        WorldStopDrawing();
    }
    return WorldGetCurrRenderBufferId();
}
