//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include "models.h"
#include "rider.h"
#include "rider_model.h"
#include "tmd.h"
#include <gtemac.h>
#include <inline_o.h>

// Takes the rider, a flag for the first frame and the work area. Few states need all of them.
typedef void (*SnowRiderState)();

extern s16 g_SnowModelMatrix[3][3];
extern u8 g_SnowShadowVisible;
#ifdef SNOW_VARIABLE_POSE
extern SnowScriptData g_SnowRiderScripts[];
#endif

SnowRiderState g_SnowRiderStates[SNOW_STATE_COUNT] = {
#ifdef SNOW_SECOND_COURSE
    [SNOW_STATE_STAND] = SnowStateStopped,
#else
    [SNOW_STATE_STAND] = SnowStateScript,
#endif
    [SNOW_STATE_IDLE] = SnowStateIdle,
    [SNOW_STATE_PUSH] = SnowStatePush,
    [SNOW_STATE_JUMP] = SnowStateJump,
    [SNOW_STATE_JUMP_RIGHT] = SnowStateJump,
    [SNOW_STATE_JUMP_LEFT] = SnowStateJump,
    [SNOW_STATE_TRICK] = SnowStateTrick,
    [SNOW_STATE_LANDED] = SnowStateIdle,
    [SNOW_STATE_TUMBLE_LEFT] = SnowStateTumble,
    [SNOW_STATE_TUMBLE_RIGHT] = SnowStateTumble,
    [SNOW_STATE_CRASH] = SnowStateCrash,
    [SNOW_STATE_FALL] = SnowStateFall,
    [SNOW_STATE_CRASH_BACK] = SnowStateCrash,
    [SNOW_STATE_DOWN] = SnowStateDown,
    [SNOW_STATE_CRASH_SPIN] = SnowStateCrash,
    [SNOW_STATE_DOWN_FALL] = SnowStateDown,
    [SNOW_STATE_READY] = SnowStateReady,
    [SNOW_STATE_TURN_LEFT] = SnowStateTurnLeft,
    [SNOW_STATE_TURN_RIGHT] = SnowStateTurnRight,
    [SNOW_STATE_RISE_1] = SnowStateRise,
    [SNOW_STATE_RISE_2] = SnowStateRise,
    [SNOW_STATE_RISE_3] = SnowStateRise,
    [SNOW_STATE_CROUCH] = SnowStateCrouch,
    [SNOW_STATE_SPIN_LEFT] = SnowStateSpinLeft,
    [SNOW_STATE_SPIN_RIGHT] = SnowStateSpinRight,
    [SNOW_STATE_RISE] = SnowStateRise,
    [SNOW_STATE_THROWN] = SnowStateScript,
#ifdef SNOW_SECOND_COURSE
    [SNOW_STATE_CHEER] = SnowStateStopped,
    [SNOW_STATE_TURN_TO_STOP] = SnowStateTurnToStop,
    [SNOW_STATE_SAD] = SnowStateStopped,
    [SNOW_STATE_GLAD] = SnowStateStopped,
    [SNOW_STATE_ANGRY] = SnowStateStopped,
#else
    [SNOW_STATE_CHEER] = SnowStateScript,
    [SNOW_STATE_TURN_TO_STOP] = SnowStateNone,
    [SNOW_STATE_SAD] = SnowStateScript,
    [SNOW_STATE_GLAD] = SnowStateScript,
    [SNOW_STATE_ANGRY] = SnowStateScript,
#endif
};

// How high the rider jumps before the shadow shows, or 0 for a state that never makes it appear.
s16 g_SnowShadowHeights[SNOW_STATE_COUNT] = {
    [SNOW_STATE_IDLE] = 32,
    [SNOW_STATE_PUSH] = 32,
    [SNOW_STATE_JUMP] = 4,
    [SNOW_STATE_JUMP_RIGHT] = 4,
    [SNOW_STATE_JUMP_LEFT] = 4,
    [SNOW_STATE_TRICK] = 4,
    [SNOW_STATE_LANDED] = 64,
    [SNOW_STATE_TUMBLE_LEFT] = 64,
    [SNOW_STATE_TUMBLE_RIGHT] = 64,
    [SNOW_STATE_CRASH] = 4,
    [SNOW_STATE_FALL] = 64,
    [SNOW_STATE_CRASH_BACK] = 4,
    [SNOW_STATE_CRASH_SPIN] = 4,
    [SNOW_STATE_TURN_LEFT] = 64,
    [SNOW_STATE_TURN_RIGHT] = 64,
    [SNOW_STATE_CROUCH] = 64,
    [SNOW_STATE_SPIN_LEFT] = 64,
    [SNOW_STATE_SPIN_RIGHT] = 64,
};

void SnowDrawPlayerShadow(SnowWork* work);

#if defined(SNOW_SECOND_COURSE) && defined(RETAIL_JP)
void SnowPullTrigger(s32 trigger) { g_SnowTriggerPending[trigger] = 1; }
#endif

// Runs the state of the rider for a frame and draws the model.
void SnowDrawRider(SVECTOR* position, SnowWork* work, s32 update, s32 shadow) {
    s32 init;
    s32 i;

#ifdef SNOW_VARIABLE_POSE
    g_SnowScriptData = &g_SnowRiderScripts[g_SnowRiderKind];
#endif
    if (update) {
        if (!(g_SnowRider.state.value & SNOW_STATE_ENTERED)) {
            g_SnowScriptIndex = 0;
            g_SnowLoopDepth = 0;
            g_SnowBranch = 0;
            g_SnowScriptFlag = 0;
            g_SnowPoseFramesLeft = 0;
            g_SnowRider.flags = 0;
            for (i = 0; i < LEN(g_SnowTriggerEnabled); i++) {
                g_SnowTriggerEnabled[i] = 0;
                g_SnowTriggerPending[i] = 0;
            }
            g_SnowRider.state.value |= SNOW_STATE_ENTERED;
            g_SnowRider.stateTicks = 0;
            init = 1;
        } else {
            init = 0;
        }
        g_SnowRiderStates[g_SnowRider.state.bytes[0]](&g_SnowRider, init, work);
        g_SnowRider.stateTicks++;
        SnowUpdateSlideSfx(&g_SnowRider);
    }
    RotMatrixYXZ(&g_SnowRider.tilt, &work->matrix);
    SnowYawMatrix(g_SnowRider.heading, &work->matrix2);
    MulMatrix0(&work->matrix, &work->matrix2, &work->matrix);
    MulMatrix0(&work->matrix, (MATRIX*)g_SnowModelMatrix, &g_SnowRider.matrix);
    g_SnowRider.matrix.t[0] = position->vx;
    g_SnowRider.matrix.t[1] = position->vy;
    g_SnowRider.matrix.t[2] = position->vz;
    SnowDrawRiderModel(&g_SnowRider.matrix, &g_SnowCamMat);
    if (shadow) {
        SnowDrawPlayerShadow(work);
    }
}

// Shows a shadow on the ground while the rider is high above it. The original writes the matrix of the
// heading over that of the slope instead of multiplying them, so the shadow always lies level.
void SnowDrawPlayerShadow(SnowWork* work) {
    s16 h;
    s16 minH;
    SnowTmdQueueItem* item;
    MATRIX* mat;

    h = (g_SnowRider.ground - g_SnowRider.position.vy) >> 12;
    if (g_SnowShadowVisible != 0) {
        if (h <= 0) {
            g_SnowShadowVisible = 0;
        }
    } else {
        minH = g_SnowShadowHeights[g_SnowRider.state.bytes[0]];
        if (minH != 0 && minH < h) {
            g_SnowShadowVisible = 1;
        }
    }

    if (g_SnowShadowVisible == 0) {
        return;
    }

    mat = &work->matrix;
    RotMatrixYXZ(&g_SnowRider.targetTilt, mat);
    SnowYawMatrix(g_SnowRider.heading, &work->matrix);
    work->matrix.t[0] = g_SnowRider.matrix.t[0];
    work->matrix.t[1] = (g_SnowRider.ground >> 12) - g_SnowViewOrigin.y;
    work->matrix.t[2] = g_SnowRider.matrix.t[2];

    gte_CompMatrix(&g_SnowCamMat, mat, &work->matrix);

    item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
    item->mat = work->matrix;
    item->objIdx = SNOW_MODEL_SHADOW;
    item->drawMode = SNOW_DRAW_G3_SEMI_TRANS;
    item->xformMode = SNOW_XFORM_FULL;
    item->flags = 2;
}
