//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include <game.h>
#include "run.h"

// One frame at the goal, where the camera stays and only turns to the rider. The first argument moves the rider, the
// second one draws the course.
void SnowStepRun(s32 move, s32 draw) {
    SVECTOR verts[3];
    SnowTile* tile;
    SVECTOR* edge;
    s32 i;
    s32 index;

    SnowSavePosition();
    g_SnowRunActive = 1;
    if (move) {
        SnowCalcSurfaceNormal(g_SnowSegment, g_SnowPolyIdx, &g_SnowRider.normal, SNOW_SCRATCH);
        SnowUpdateRiderPhysics(&g_SnowRider, SNOW_SCRATCH);
    }
    if (!g_SnowGoalReady) {
        SnowFollowTrack(&g_SnowRider.position, &g_SnowSavedPosition);
        g_SnowCurSec = g_SnowSegment + g_SnowCourseFirstSec[g_SnowCourseId];
    }
    tile = &g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment]];
    SnowUpdateCamLookAt(SNOW_SCRATCH);

    // The three corners of the triangle below the rider.
    edge = SnowPreviousRow(tile);
    for (i = 0; i < 3; i++) {
        index = tile->polys.bytes[g_SnowPolyIdx][i];
        verts[i] = tile->verts[index];
        if (index < SNOW_ROW) {
            verts[i].vy = edge[index].vy - edge->vy;
        }
    }
    if (!g_SnowGoalReady) {
        g_SnowRider.ground =
            (SnowPlaneHeight(&g_SnowLocal, &verts[0], &verts[1], &verts[2]) + g_SnowCourse->points[g_SnowSegment].y)
            << 12;
    } else {
        g_SnowRider.ground = 0x7FFFFFFF;
    }
    if (move) {
        SnowUpdateJump(&g_SnowRider);
    }
    SnowUpdateTargetTilt(g_SnowRider.airborneTicks);
    SNOW_PLACE_RIDER(g_SnowRiderView);
    if (draw) {
        SNOW_DRAW_COURSE(7 - (g_SnowCourseGoalSec[g_SnowCourseId] - g_SnowCurSec), 8);
    }
    SnowUpdateCameraAngles();
    g_SnowSavedSp = SetSp(SNOW_SCRATCH_STACK);
    SnowDrawRider(&g_SnowRiderView, SNOW_SCRATCH, g_SnowRunActive, 0);
    SetSp(g_SnowSavedSp);
    SnowUpdateHud();
    SnowUpdateMusicVolume();
}

extern u8 g_SnowCourseLocations[];
#define g_SnowSavedLocation Savemap.memory_bank_2[0xCE]

void SnowSaveCourseLocation(void) { g_SnowSavedLocation = g_SnowCourseLocations[g_SnowCourseId]; }
