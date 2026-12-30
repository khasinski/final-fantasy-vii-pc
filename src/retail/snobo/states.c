//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include <game.h>
#include <akao.h>
#include "region.h"
#include "run.h"
#include <libgpu.h>

extern s16 g_SnowCameraMode;

void SnowMainFadeOut(void);

void SnowMainFadeIn(void) {
    u8 c;

    g_SnowFade.timer += 4;
    c = g_SnowFade.timer;
    SnowFillScreen((c << 16) | (c << 8) | c, g_SnowOt);
    if (g_SnowFade.timer >= 0xFC) {
        g_SnowFade.timer = 0;
        g_SnowMainState = SnowMainTitle;
    }
}

#include "title.c"

void SnowMainRun(void) {
    SVECTOR verts[5]; // only three of them are used
    SnowTile* tile;
    SVECTOR* edge;
    s32 i;
    s32 index;

    SnowSavePosition();
    if ((g_SnowPressedButtons & SNOW_PAD_START) && !(g_SnowButtons & SNOW_PAD_L1)) {
        g_SnowPaused ^= 1;
        if (g_SnowPaused) {
            g_AkaoCmd.opcode = AKAO_PAUSE_ALL;
        } else {
            g_AkaoCmd.opcode = AKAO_RESUME_ALL;
        }
        AkaoExec();
    }
    g_SnowRunActive = !g_SnowPaused;
    if (g_SnowRunActive) {
        SnowCalcSurfaceNormal(g_SnowSegment, g_SnowPolyIdx, &g_SnowRider.normal, SNOW_SCRATCH);
        SnowUpdateRiderPhysics(&g_SnowRider, SNOW_SCRATCH);
        SnowFollowTrack(&g_SnowRider.position, &g_SnowSavedPosition);
        g_SnowCurSec = g_SnowSegment + g_SnowCourseFirstSec[g_SnowCourseId];
        tile = &g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment]];
        SnowLoadSegmentOrigin();
        SnowUpdateCamera(g_SnowCameraMode);

        // The three corners of the triangle below the rider.
        edge = SnowPreviousRow(tile);
        for (i = 0; i < 3; i++) {
            index = tile->polys.bytes[g_SnowPolyIdx][i];
            verts[i] = tile->verts[index];
            if (index < SNOW_ROW) {
                verts[i].vy = edge[index].vy - edge->vy;
            }
        }
        g_SnowRider.ground =
            (SnowPlaneHeight(&g_SnowLocal, &verts[0], &verts[1], &verts[2]) + g_SnowCourse->points[g_SnowSegment].y)
            << 12;
        SnowUpdateJump(&g_SnowRider);
        SnowUpdateTargetTilt(g_SnowRider.airborneTicks);
    }
    SNOW_PLACE_RIDER(g_SnowRunView);
    SNOW_DRAW_COURSE(1, g_SnowCourse->tilesAhead[g_SnowSegment] + 1);
    if (g_SnowRunActive) {
        SnowUpdateCameraAngles();
    }
    g_SnowSavedSp = SetSp(SNOW_SCRATCH_STACK);
    SnowDrawRider(&g_SnowRunView, SNOW_SCRATCH, g_SnowRunActive, 1);
    SetSp(g_SnowSavedSp);
    if (g_SnowRunActive) {
        if (g_SnowCloudTimer-- < 0 && g_SnowRider.airborneTicks < 4) {
            SnowSpawnSpray(&g_SnowRider);
            g_SnowCloudTimer = 8;
        }
        SnowDrawWake(&g_SnowRider, &g_SnowCamMat, SNOW_SCRATCH, g_SnowRunActive);
    }
    SnowDrawSky();
    SnowUpdateHud();
    SnowScoreBeforeFork();
    SnowUpdateMusicVolume();
    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_GOAL) {
        SnowPlaceGoalCamera(SNOW_SCRATCH);
        g_SnowMainState = SnowMainGoal;
    }
}

// The camera stays at the goal while the rider goes through it.
void SnowMainGoal(void) {
    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowStepRun(1, 1);
    if (g_SnowCurSec == g_SnowCourseGoalSec[g_SnowCourseId]) {
        if (g_SnowPolyIdx >= SNOW_TILE_POLYS - SNOW_ROW_POLYS) {
            switch (g_SnowRider.state.bytes[0]) {
            case SNOW_STATE_IDLE:
            case SNOW_STATE_TURN_LEFT:
            case SNOW_STATE_TURN_RIGHT:
                g_SnowRider.state.value = SNOW_STATE_JUMP;
                break;
            }
        }
        if (g_SnowGoalReady != 0) {
            g_SnowFade.level = 0;
            g_SnowFade.timer = 0;
#ifdef SNOW_PAL
            g_SnowTimerRunning = 0;
#endif
            g_SnowMainState = SnowMainFinish;
        }
    }
}

void SnowMainFinish(void) {
    g_SnowRider.velocity.vy -= 0xC00;
    if (g_SnowRider.state.bytes[0] >= SNOW_STATE_JUMP && g_SnowRider.state.bytes[0] <= SNOW_STATE_TRICK) {
        g_SnowPressedButtons = 0;
        g_SnowButtons |= SNOW_PAD_CROSS;
    } else {
        g_SnowPressedButtons = 0;
        g_SnowButtons = 0;
    }
    SnowStepRun(1, 1);
    if (++g_SnowFade.timer > 60) {
        g_SnowFade.level += 2;
        SnowDrawFadeToWhite(g_SnowFade.level, g_SnowOt);
        if (g_SnowFade.level >= 0xFC) {
            g_SnowMainState = SnowMainFadeOut;
        }
    }
}

void SnowMainFadeOut(void) {
    s32 level = g_SnowFade.level -= 4;

    level &= 0xFF;
    SnowFillScreen((level << 16) | (level << 8) | level, g_SnowOt);
    if (g_SnowFade.level <= 0) {
        g_SnowRunning = 0;
    }
}
