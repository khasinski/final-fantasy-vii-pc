//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include "../snobo/models.h"
#include "../snobo/tmd.h"
#include "ghost.h"
#include "../snobo/snow.h"
#include "../snobo/yaw.h"

#ifdef RETAIL_JP
#define SNOW_GHOST_SHOWN() (g_SnowGhostStyle < SNOW_GHOST_OFF)
#else
#define SNOW_GHOST_SHOWN() (g_SnowGhostStyle != SNOW_GHOST_OFF)
#endif

#define SNOW_GHOST_WORK ((SnowWork*)SNOW_SCRATCH)

// Each ghost is drawn with two models.
s16 g_SnowGhostModels[2][2] = {
    {SNOW_MODEL_SNOWBOARDER_2, SNOW_MODEL_SNOWBOARDER},
    {SNOW_MODEL_SLEIGHER_2, SNOW_MODEL_SLEIGHER},
};
#ifndef RETAIL_JP
s16 g_SnowGhostBlinkModels[4] = {
    SNOW_MODEL_THIRD_GHOST_2, SNOW_MODEL_THIRD_GHOST_2 + 2, SNOW_MODEL_THIRD_GHOST_2 + 1, SNOW_MODEL_THIRD_GHOST_2 + 2,
};
#endif

static inline void SnowCopyWords(s32* dst, s32* src, s32 count) {
    while (--count != -1) {
        *dst++ = *src++;
    }
}

// SnowMainFadeToRestart has already decided whether the trial replaces the course ghost.
void SnowSaveGhost(void) {
    SnowGhost* ghost = &SNOW_COURSE_GHOST;

    ghost->valid = 1;
    ghost->frameCount = SNOW_RECORDING.frame;
#ifndef RETAIL_JP
    ghost->time = g_SnowRunTime;
#endif
    SnowCopyWords((s32*)ghost->frames, (s32*)SNOW_RECORDING.frames, SNOW_GHOST_BYTES / 4);
}

void SnowRecordGhostFrame(void) {
    SnowGhostFrame* frame;
    s32 value; // Reuse the frame index for the packed components to keep the original register allocation.

    if (g_SnowCourseChoice && g_SnowRunActive && (value = SNOW_RECORDING.frame) < SNOW_GHOST_FRAMES) {
        frame = &SNOW_RECORDING.frames[value];
        SNOW_RECORDING.frame = value + 1;
        value = g_SnowRider.position.vx;
        frame->x[0] = value >> 24;
        frame->x[1] = value >> 16;
        frame->x[2] = value >> 8;
        value = g_SnowRider.position.vy;
        frame->y[0] = value >> 24;
        frame->y[1] = value >> 16;
        frame->y[2] = value >> 8;
        value = g_SnowRider.position.vz;
        frame->z[0] = value >> 24;
        frame->z[1] = value >> 16;
        frame->z[2] = value >> 8;
        value = g_SnowRider.tilt.vx;
        frame->pitch[0] = value >> 8;
        frame->pitch[1] = value;
        value = g_SnowRider.heading;
        frame->heading[0] = value >> 8;
        frame->heading[1] = value;
        value = g_SnowRider.tilt.vz;
        frame->roll[0] = value >> 8;
        frame->roll[1] = value;
    }
}

static inline void SnowQueueGhost(MATRIX* mat, s32 kind) {
    SnowTmdQueueItem* first = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
    SnowTmdQueueItem* second;

    first->mat = *mat;
    first->xformMode = SNOW_XFORM_FULL;
    first->objIdx = g_SnowGhostModels[kind][0];
    first->drawMode = SNOW_DRAW_G3_SEMI_TRANS;
    first->flags = 0;
    second = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
    second->xformMode = SNOW_XFORM_KEEP;
    second->objIdx = g_SnowGhostModels[kind][1];
    second->drawMode = SNOW_DRAW_G3_SEMI_TRANS;
    second->flags = 0;
}

// Advance even when hidden so that changing style during a pause keeps playback in sync.
// The ghost stays on its last pose once the recording runs out.
void SnowUpdateGhost(void) {
    SnowWork* work;
    SVECTOR unused; // the original reserves this space, though the angles are in the work area
    SnowGhost* ghost;
    SnowGhostFrame* data;
    s32 style;
    s32 value; // Reuse the frame index for the packed components to keep the original register allocation.

    if (!g_SnowCourseChoice) {
        return;
    }
    ghost = &SNOW_COURSE_GHOST;
    if (!ghost->valid) {
        return;
    }
    work = SNOW_GHOST_WORK;
    value = ghost->frame;
    if (g_SnowRunActive && value + 1 < ghost->frameCount) {
        ghost->frame = ++value;
    }
    if (value < 0 || !SNOW_GHOST_SHOWN()) {
        return;
    }
    data = &ghost->frames[value];
    work->local.vx = (data->pitch[0] << 8) | data->pitch[1];
    work->local.vy = 0;
    work->local.vz = (data->roll[0] << 8) | data->roll[1];
    RotMatrixYXZ(&work->local, &work->matrix);
    SnowYawMatrixAt(g_SnowSinCos[((data->heading[0] << 8) | data->heading[1]) & 0xFFF], &work->matrix2);
    MulMatrix0(&work->matrix, &work->matrix2, &work->matrix);
    value = (data->x[0] << 24) | (data->x[1] << 16) | (data->x[2] << 8);
    work->matrix.t[0] = (value >> 12) - g_SnowViewOrigin.x;
    value = (data->y[0] << 24) | (data->y[1] << 16) | (data->y[2] << 8);
    work->matrix.t[1] = (value >> 12) - g_SnowViewOrigin.y;
    value = (data->z[0] << 24) | (data->z[1] << 16) | (data->z[2] << 8);
    work->matrix.t[2] = (value >> 12) - g_SnowViewOrigin.z;
    CompMatrix(&g_SnowCamMat, &work->matrix, &work->matrix);
#ifdef RETAIL_JP
    SnowQueueGhost(&work->matrix, g_SnowGhostStyle);
#else
    style = g_SnowGhostStyle;
    if (style < SNOW_GHOST_CACTUAR) {
        SnowQueueGhost(&work->matrix, style - SNOW_GHOST_BOARD);
    } else {
        SnowTmdQueueItem* first = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
        SnowTmdQueueItem* second;

        first->mat = work->matrix;
        first->xformMode = SNOW_XFORM_FULL;
        first->objIdx = SNOW_MODEL_THIRD_GHOST;
        first->drawMode = SNOW_DRAW_G3_SEMI_TRANS;
        first->flags = 0;
        second = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
        second->xformMode = SNOW_XFORM_KEEP;
        second->objIdx = g_SnowGhostBlinkModels[(g_SnowFrameCounter / 2) & 3];
        second->drawMode = SNOW_DRAW_G3_SEMI_TRANS;
        second->flags = 0;
    }
#endif
}
