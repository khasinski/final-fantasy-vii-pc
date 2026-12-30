//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include <game.h>
#include <akao.h>
#include "rider.h"

#define SNOW_COLLISION_NONE 0xFF
#define SNOW_COLLISION_BUMP 0xFE

// The new state after a collision with the side of the course, for each state: three columns by the speed for a
// weak, a stronger and a hard impact.
#define NONE SNOW_COLLISION_NONE
#define BUMP SNOW_COLLISION_BUMP
#define SIDE SNOW_STATE_TUMBLE_LEFT // or to the right
#define CRASH SNOW_STATE_CRASH
#define FALL SNOW_STATE_FALL
#define BACK SNOW_STATE_CRASH_BACK
#define SPIN SNOW_STATE_CRASH_SPIN
#define IGNORED NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE
u8 g_SnowCollisionTable[SNOW_STATE_COUNT * 9] = {
    IGNORED,
    SIDE, SIDE, CRASH, SIDE, SIDE, BACK, BACK, BACK, BACK, // SNOW_STATE_IDLE
    IGNORED,
    SIDE, SIDE, FALL, SIDE, SIDE, BACK, BACK, BACK, BACK,  // SNOW_STATE_JUMP
    SIDE, SIDE, FALL, SIDE, SIDE, BACK, BACK, BACK, BACK,
    SIDE, SIDE, FALL, SIDE, SIDE, BACK, BACK, BACK, BACK,
    SIDE, SIDE, FALL, SIDE, SIDE, BACK, BACK, BACK, BACK,
    FALL, FALL, FALL, SIDE, SIDE, BACK, BACK, BACK, BACK,  // SNOW_STATE_LANDED
    FALL, FALL, FALL, FALL, FALL, BACK, BACK, BACK, BACK,
    FALL, FALL, FALL, FALL, FALL, BACK, BACK, BACK, BACK,
    IGNORED,                                               // SNOW_STATE_CRASH
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    SIDE, SIDE, CRASH, SIDE, SIDE, BACK, BACK, BACK, BACK, // SNOW_STATE_TURN_LEFT
    SIDE, SIDE, CRASH, SIDE, SIDE, BACK, BACK, BACK, BACK,
    IGNORED,
    IGNORED,
    IGNORED,
    BUMP, BUMP, CRASH, BUMP, BUMP, BACK, BUMP, BUMP, BACK, // SNOW_STATE_CROUCH
    FALL, FALL, CRASH, SPIN, SPIN, BACK, BACK, BACK, BACK, // SNOW_STATE_SPIN_LEFT
    FALL, FALL, CRASH, SPIN, SPIN, BACK, BACK, BACK, BACK,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
    IGNORED,
};

// The sound of the board on the snow in each state.
s16 g_SnowSlideSounds[SNOW_STATE_COUNT] = {
    [SNOW_STATE_IDLE] = SNOW_SFX_SLIDE,
    [SNOW_STATE_PUSH] = SNOW_SFX_SLIDE,
    [SNOW_STATE_LANDED] = SNOW_SFX_SLIDE,
    [SNOW_STATE_TUMBLE_LEFT] = SNOW_SFX_SLIDE,
    [SNOW_STATE_TUMBLE_RIGHT] = SNOW_SFX_SLIDE,
    [SNOW_STATE_FALL] = SNOW_SFX_SLIDE_FALL,
    [SNOW_STATE_TURN_LEFT] = SNOW_SFX_SLIDE,
    [SNOW_STATE_TURN_RIGHT] = SNOW_SFX_SLIDE,
    [SNOW_STATE_CROUCH] = SNOW_SFX_SLIDE,
    [SNOW_STATE_SPIN_LEFT] = SNOW_SFX_SLIDE,
    [SNOW_STATE_SPIN_RIGHT] = SNOW_SFX_SLIDE,
};

void SnowHandleCollision(SnowRider* rider, s32 impact) {
    s32 idx;
    u16 nextState;

    idx = rider->state.bytes[0] * 9;
    if (rider->speed > 512) {
        idx++;
    }
    if (rider->speed > 1280) {
        idx++;
    }
    if (impact > 512) {
        idx += 3;
    }
    if (impact > 1024) {
        idx += 3;
    }

    nextState = g_SnowCollisionTable[idx];
    switch (nextState) {
    case SNOW_COLLISION_NONE:
        break;
    case SNOW_COLLISION_BUMP:
        SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        rider->velocity.vx -= rider->velocity.vx >> 2;
        rider->velocity.vz -= rider->velocity.vz >> 2;
        break;
    case SNOW_STATE_TUMBLE_LEFT:
        // Bug: triangle 6 is on the left half as well, as SnowUpdateProps has it, but tumbles to the left.
        if ((s16)(g_SnowPolyIdx % SNOW_ROW_POLYS) >= 7) {
            nextState++;
        }
        /* fallthrough */
    default:
        SnowPlaySfx(3, SNOW_SFX_CRASH, 0);
        rider->state.value = nextState;
        break;
    }
}

void SnowUpdateSlideSfx(SnowRider* rider) {
    s16 sfx;
    s16 vol;

    if (rider->airborneTicks < 9) {
        sfx = g_SnowSlideSounds[rider->state.bytes[0]];
        if (g_SnowSlideSounds[rider->state.bytes[0]] == SNOW_SFX_SLIDE && (g_SnowSurfaceType & SNOW_SURFACE_NO_SPRAY)) {
            sfx = SNOW_SFX_SLIDE_BARE;
        }
    } else {
        sfx = 0;
    }

    if (sfx != g_SnowSlideSound) {
        g_SnowSlideSound = sfx;
        if (sfx == 0) {
            g_AkaoCmd.opcode = AKAO_SLIDE_VOL_BALANCE_SLOT2;
            g_SnowSlideVolume = 0;
            g_AkaoCmd.params[0] = 1;
            g_AkaoCmd.params[1] = 0;
        } else {
            g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
            g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
            g_AkaoCmd.params[1] = sfx;
        }
        AkaoExec();
    }

    if (sfx != 0) {
        vol = rider->speed >> 3;
        if (vol > AKAO_VOL_MAX) {
            vol = AKAO_VOL_MAX;
        }
        if (vol != g_SnowSlideVolume) {
#ifdef SNOW_SECOND_COURSE
            g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2;
            g_SnowSlideVolume = vol;
#else
            g_SnowSlideVolume = vol;
            g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2;
#endif
            g_AkaoCmd.params[0] = vol;
            AkaoExec();
        }
    }
}
