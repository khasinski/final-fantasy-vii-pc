//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_encounters.h"
#include "world_light.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_state.h"
#include <main/main_private.h>
#include <libetc.h>

void WorldUpdateParty(void) {
    if (g_PartyUpdatedByFieldScript == 1) {
        SysMenuLoadParty();
        SysMenuLoadPartyLimits();
        g_PartyUpdatedByFieldScript = 0;
    }
}

void WorldStopDrawing(void) {
    OT_TYPE* left;

    do {
        left = BreakDraw();
        if (left == BREAK_DRAW_BUSY) {
            VSync(0);
        }
    } while (left == BREAK_DRAW_BUSY);
    if (left) {
        do {
        } while (IsIdleGPU(1));
    }
}

// Shows the picture after the first frames, opens the menu, dives and leaves the map. The movement of the camera in
// WORLD_STATE_STARTING never runs, because the count from FIRST_FRAME goes on to WORLD_STATE_RUNNING at once
void WorldUpdateState(void) {
    VECTOR position;

    switch (g_WorldState) {
    case WORLD_STATE_STARTING:
        if (g_WorldCameraTransitionDistance != 0) {
            g_WorldCameraTransitionDistance += 80;
            if ((g_WorldCameraTransitionDistance >= (g_WorldCameraDistances[g_WorldCameraView] >> 1)) &&
                (g_WorldMapId != WORLD_MAP_UNDERWATER)) {
                g_WorldSkyVisible = 1;
            }
            if (g_WorldCameraTransitionDistance >= g_WorldCameraDistances[g_WorldCameraView]) {
                g_WorldCameraTransitionDistance = 0;
                if (g_WorldCameraTransitionPitch == 0) {
                    g_WorldState = WORLD_STATE_RUNNING;
                }
            }
        }
        if (g_WorldCameraTransitionPitch != 0) {
            g_WorldCameraTransitionPitch += 3;
            if (g_WorldCameraTransitionPitch >= g_WorldCameraPitches[g_WorldCameraView]) {
                g_WorldCameraTransitionPitch = 0;
                if (g_WorldMapId != WORLD_MAP_UNDERWATER) {
                    g_WorldSkyVisible = 1;
                }
                if (g_WorldCameraTransitionDistance == 0) {
                    g_WorldState = WORLD_STATE_RUNNING;
                }
            }
        }
        break;
    case WORLD_STATE_MENU:
        if (WorldFadeIsStopped() != 0) {
            CopyAreaName(WorldGetPcEntityWalkmeshRegion());
            WorldWriteSavemap();
            WorldAddMutexPriority(LOADS_PARTY);
            WorldUpdateParty();
            WorldStopDrawing();
            SysMenuShow(NULL);
            WorldRemoveMutexPriority(LOADS_PARTY);
            WorldSetInputOn(1, INPUT_OFF_MENU);
            WorldSyncPartyAndPcModel();
            WorldPrimitivesInit();
            WorldPrepareForRender();
            WorldSetFadeIn(16, FADE_BLACK);
            g_WorldState = WORLD_STATE_RUNNING;
        }
        break;
    case WORLD_STATE_SINKING:
    case WORLD_STATE_SURFACING:
        WorldGetPosFromPcEntity(&position);
        WorldSetPcEntityY(position.vy + g_WorldDiveSpeed);
        g_WorldDiveSpeed += g_WorldDiveSpeed >> 2;
        if (WorldFadeIsStopped() != 0) {
            g_WorldState = g_WorldState == WORLD_STATE_SINKING ? WORLD_STATE_UNDERWATER : WORLD_STATE_SURFACE;
        }
        break;
    case WORLD_STATE_ENDING:
        g_WorldState = WORLD_STATE_LEAVING;
        break;
    default:
        if (g_WorldState < 0) {
            g_WorldState++;
            if (g_WorldState == 0) {
                SetDispMask(1);
                if (g_WorldMapId != WORLD_MAP_UNDERWATER) {
                    g_WorldSkyVisible = 1;
                }
                g_WorldState = WORLD_STATE_RUNNING;
                WorldSetFadeIn(16, FADE_BLACK);
            }
        }
        break;
    }
}
