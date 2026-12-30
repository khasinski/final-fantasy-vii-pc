//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "rider.h"
#include "script.h"
#include "poses.h"
#include <libc.h>

#define SNOW_MAX_LEAN 0x20
#define SNOW_SHARP_LEAN 0x80

// Below this speed the rider can push off with the hands.
#define SNOW_PUSH_SPEED 256
// A jump is possible for some frames after the board has left the ground.
#define SNOW_JUMP_TICKS 8

#ifdef SNOW_VARIABLE_POSE
#define SNOW_CURRENT_POSE_ANGLES g_SnowScriptData->poseComponents
#define SNOW_CURRENT_POSE_WORDS g_SnowScriptData->poseWords
#define SNOW_POSE_UPRIGHT g_SnowScriptData->upright.pose
#define SNOW_POSE_LEAN_LEFT g_SnowScriptData->leanLeft.pose
#define SNOW_OFFSET_LEAN_LEFT g_SnowScriptData->leanLeft.offset
#define SNOW_POSE_LEAN_RIGHT g_SnowScriptData->leanRight.pose
#define SNOW_OFFSET_LEAN_RIGHT g_SnowScriptData->leanRight.offset
#define SNOW_POSE_RISE g_SnowScriptData->rise.pose
#define SNOW_OFFSET_RISE g_SnowScriptData->rise.offset
#define SNOW_POSE_CROUCH g_SnowScriptData->crouch.pose
#define SNOW_OFFSET_CROUCH g_SnowScriptData->crouch.offset
#else
#define SNOW_RISE SNOW_CLOUD_POSE_22
#define SNOW_LEAN_RIGHT SNOW_CLOUD_POSE_23
#define SNOW_LEAN_LEFT SNOW_CLOUD_POSE_30
#define SNOW_UPRIGHT SNOW_CLOUD_POSE_97
#define SNOW_CROUCH SNOW_CLOUD_POSE_187
#define SNOW_CURRENT_POSE_ANGLES SNOW_POSE_ANGLES
#define SNOW_CURRENT_POSE_WORDS LEN(g_SnowPoses[0])
#define SNOW_POSE_UPRIGHT g_SnowPoses[SNOW_UPRIGHT]
#define SNOW_POSE_LEAN_LEFT g_SnowPoses[SNOW_LEAN_LEFT]
#define SNOW_OFFSET_LEAN_LEFT g_SnowOffsets[SNOW_LEAN_LEFT]
#define SNOW_POSE_LEAN_RIGHT g_SnowPoses[SNOW_LEAN_RIGHT]
#define SNOW_OFFSET_LEAN_RIGHT g_SnowOffsets[SNOW_LEAN_RIGHT]
#define SNOW_POSE_RISE g_SnowPoses[SNOW_RISE]
#define SNOW_OFFSET_RISE g_SnowOffsets[SNOW_RISE]
#define SNOW_POSE_CROUCH g_SnowPoses[SNOW_CROUCH]
#define SNOW_OFFSET_CROUCH g_SnowOffsets[SNOW_CROUCH]
#endif

#ifdef SNOW_SECOND_COURSE
#define SNOW_TUMBLE_VELOCITY(speed) ((speed) / 3)
#else
#define SNOW_TUMBLE_VELOCITY(speed) ((speed) >> 1)
#endif

u8 g_SnowCrashVariant; // how the rider gets up after a crash, for g_SnowBranch
#ifdef SNOW_SECOND_COURSE
// A plain halfword elsewhere. SnowStateTurnToStop reads it like the member of a structure.
typedef struct {
    s16 value;
} SnowYaw;

SnowYaw g_SnowSegYaw;
#endif

s32 SnowLosesGrip(SnowRider* rider);
s32 SnowChooseJump(SnowRider* rider);
void SnowSteerRider(SnowRider* rider, s32 steer, SnowWork* work);
void SnowUpdateSpin(SnowRider* rider, SnowWork* work);
void SnowApplyBrake(SnowRider* rider);
void SnowBlendPose(void* from, void* to, void* offsetFrom, void* offsetTo, s32 weight);

// Does nothing but play the script of the state.
void SnowStateScript(SnowRider* rider, s32 init) {
    if (init) {
        g_SnowRider.fall[2] = 0;
        g_SnowRider.fall[1] = 0;
        g_SnowRider.fall[0] = 0;
    }
    SnowRunScript();
}

void SnowStateIdle(SnowRider* rider) {
#ifdef SNOW_SECOND_COURSE
    rider->tilt.vy = 0;
    rider->normal.pad = 0;
#else
    rider->normal.pad = 0;
    rider->tilt.vy = 0;
#endif
    g_SnowBranch = rider->speed < SNOW_PUSH_SPEED;
    SnowRunScript();

    if ((g_SnowPressedButtons & SNOW_PAD_JUMP) && rider->airborneTicks < SNOW_JUMP_TICKS) {
        rider->state.value = SnowChooseJump(rider);
    } else if (g_SnowButtons & SNOW_PAD_LEFT) {
        if (rider->speed > 32) {
            rider->state.value = SNOW_STATE_TURN_LEFT;
        } else {
            rider->heading -= 32;
        }
    } else if (g_SnowButtons & SNOW_PAD_RIGHT) {
        if (rider->speed > 32) {
            rider->state.value = SNOW_STATE_TURN_RIGHT;
        } else {
            rider->heading += 32;
        }
    } else if ((g_SnowButtons & SNOW_PAD_BRAKE) && rider->speed > SNOW_PUSH_SPEED) {
        rider->state.value = SNOW_STATE_CROUCH;
    } else if (rider->speed < SNOW_PUSH_SPEED && (g_SnowButtons & SNOW_PAD_UP)) {
        rider->state.value = SNOW_STATE_PUSH;
    }

    SnowAlignYawToVel(rider);
}

static inline void SnowCopyUprightPose(void) {
    s32* dst = g_SnowPoseFrom.words;
    s32* src = SNOW_POSE_UPRIGHT;
    s32 i;

    for (i = SNOW_CURRENT_POSE_WORDS; --i != -1;) {
        *dst++ = *src++;
    }
}

// Leans into the turn while the button is held and rises again after it. How far the rider leans decides how fast the
// ride turns, and L1 and R1 allow a lean four times as far. The pose stops at the normal lean, beyond it the whole
// rider turns further than the ride.
static inline void SnowTurn(SnowRider* rider, s32 init, SnowWork* work, s32 right) {
    s32 lean;
    s32 step;

    if (init) {
#ifndef SNOW_SECOND_COURSE
        rider->normal.pad = 0;
#endif
        rider->lean = 0;
        rider->carve = 0;
#ifdef SNOW_SECOND_COURSE
        rider->normal.pad = 0;
#endif
        SnowCopyUprightPose();
        g_SnowOffsetFrom = g_SnowOffset;
    }
    if (g_SnowButtons & (right ? SNOW_PAD_RIGHT : SNOW_PAD_LEFT)) {
        lean = g_SnowButtons & SNOW_PAD_SHARP ? SNOW_SHARP_LEAN : SNOW_MAX_LEAN;
    } else {
        lean = 0;
    }
    step = 1;
    if (g_SnowButtons & SNOW_PAD_SHARP) {
        step = 2;
    }
    if (lean == 0) {
        step *= 2;
    }
    if (rider->lean < lean) {
        rider->lean += step;
        if (rider->lean > lean) {
            rider->lean = lean;
        }
    } else if (rider->lean > lean) {
        rider->lean -= step;
        if (rider->lean < 0) {
            rider->lean = 0;
        }
    }
    lean = rider->lean;
    if (lean > SNOW_MAX_LEAN) {
        rider->tilt.vy = right ? (lean - SNOW_MAX_LEAN) * 8 : (SNOW_MAX_LEAN - lean) * 8;
        lean = SNOW_MAX_LEAN;
    } else {
        rider->tilt.vy = 0;
    }
    if (right) {
        SnowBlendPose(&g_SnowPoseFrom, SNOW_POSE_LEAN_RIGHT, &g_SnowOffsetFrom, SNOW_OFFSET_LEAN_RIGHT, lean << 7);
    } else {
        SnowBlendPose(&g_SnowPoseFrom, SNOW_POSE_LEAN_LEFT, &g_SnowOffsetFrom, SNOW_OFFSET_LEAN_LEFT, lean << 7);
    }
    if (rider->lean > SNOW_MAX_LEAN) {
        rider->carve += rider->lean >> 5;
    } else if (rider->carve != 0) {
        rider->carve--;
    }
    if (right) {
        SnowSteerRider(rider, rider->lean, work);
    } else {
        SnowSteerRider(rider, -rider->lean, work);
    }
    SnowAlignYawToVel(rider);
    if (SnowLosesGrip(rider)) {
        rider->state.value = right ? SNOW_STATE_SPIN_RIGHT : SNOW_STATE_SPIN_LEFT;
    } else if ((g_SnowPressedButtons & SNOW_PAD_JUMP) && rider->airborneTicks < SNOW_JUMP_TICKS) {
        rider->state.value = SnowChooseJump(rider);
    } else if (rider->lean == 0) {
        rider->state.value = g_SnowButtons & (right ? SNOW_PAD_LEFT : SNOW_PAD_RIGHT)
                                 ? (right ? SNOW_STATE_TURN_LEFT : SNOW_STATE_TURN_RIGHT)
                                 : SNOW_STATE_IDLE;
    } else if ((g_SnowButtons & SNOW_PAD_BRAKE) && rider->speed > SNOW_PUSH_SPEED) {
        rider->state.value = SNOW_STATE_CROUCH;
    } else if (rider->speed < SNOW_PUSH_SPEED && (g_SnowButtons & SNOW_PAD_UP)) {
        rider->state.value = SNOW_STATE_PUSH;
    }
}

void SnowStateTurnLeft(SnowRider* rider, s32 init, SnowWork* work) { SnowTurn(rider, init, work, 0); }

void SnowStateTurnRight(SnowRider* rider, s32 init, SnowWork* work) { SnowTurn(rider, init, work, 1); }

s32 SnowChooseJump(SnowRider* rider) {
    if (rider->speed > 1024) {
        if (g_SnowSurfaceType & SNOW_SURFACE_RAMP) {
            return SNOW_STATE_TRICK;
        }
        if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_RAMP) {
            return SNOW_STATE_TRICK;
        }
    }
    if (g_SnowButtons & SNOW_PAD_LEFT) {
        return SNOW_STATE_JUMP_LEFT;
    }
    if (g_SnowButtons & SNOW_PAD_RIGHT) {
        return SNOW_STATE_JUMP_RIGHT;
    }
    return SNOW_STATE_JUMP;
}

// Turns the direction of the ride, less at a high speed and in the air. Sharp turns slow the rider down.
static inline void SnowSteer(SnowRider* rider, s32 steer, SnowWork* work) {
    s32 speedSq;
    s32 absSteer;

    if (rider->airborneTicks >= 25) {
        return;
    }

    speedSq = (rider->speed * rider->speed) >> 15;
    steer = (steer * (384 - speedSq)) / 384;
    if (rider->airborneTicks >= 9) {
        steer = (steer * (24 - rider->airborneTicks)) >> 4;
    }

    SnowYawMatrix(steer >> 2, &work->matrix);

    ApplyMatrixLV(&work->matrix, &rider->velocity, &work->vector);

    absSteer = steer < 0 ? -steer : steer;
    speedSq = (0x4000 - ((speedSq * absSteer) >> 4)) >> 2;
    rider->velocity.vx = (speedSq * work->vector.vx) >> 12;
    rider->velocity.vz = (speedSq * work->vector.vz) >> 12;
}

void SnowSteerRider(SnowRider* rider, s32 steer, SnowWork* work) { SnowSteer(rider, steer, work); }

// The faster the rider goes, the less of a lean the board stands.
s32 SnowLosesGrip(SnowRider* rider) {
#ifdef SNOW_SECOND_COURSE
    if (rider->airborneTicks) {
        return 0;
    }
#endif
    return rider->lean > 140 - ((rider->speed * rider->speed) >> 16);
}

void SnowStateJump(SnowRider* rider) {
    rider->tilt.vy = 0;
    SnowRunScript();
    SnowAlignYawToVel(rider);
}

void SnowStateTrick(SnowRider* rider) {
    rider->tilt.vy = 0;
    SnowRunScript();
    SnowAlignYawToVel(rider);
}

// The rider slides to one side after hitting something.
void SnowStateTumble(SnowRider* rider, s32 init, SnowWork* work) {
    s32 turn;
    s32 drift;

    if (init) {
        rider->drift = rider->state.bytes[0] == SNOW_STATE_TUMBLE_LEFT ? -24 : 24;
        rider->tilt.vy = 0;
        rider->normal.pad = 0;
        rider->velocity.vx = SNOW_TUMBLE_VELOCITY(rider->velocity.vx);
        rider->velocity.vz = SNOW_TUMBLE_VELOCITY(rider->velocity.vz);
        g_SnowCrashCount++;
    }
    if (g_SnowButtons & SNOW_PAD_LEFT) {
        turn = -((rand() & 0xF) + 4);
    } else if (g_SnowButtons & SNOW_PAD_RIGHT) {
        turn = (rand() & 0xF) + 4;
    } else {
        turn = 0;
    }
    SnowYawMatrix(turn + rider->drift, &work->matrix);
    ApplyMatrixLV(&work->matrix, &rider->velocity, &rider->velocity);
    drift = rider->drift;
    if (drift != 0) {
        if (drift > 0) {
            drift -= 2;
        } else {
            drift += 2;
        }
        rider->drift = drift;
    }
    SnowRunScript();
    SnowAlignYawToVel(rider);
}

// The rider pushes off with the hands while the button is held.
void SnowStatePush(SnowRider* rider, s32 init, SnowWork* work) {
    s16 turn;
    s16 step;

    if (init) {
        rider->normal.pad = 1;
    }
    if (g_SnowScriptFlag) {
        work->vector.vx = 0;
        work->vector.vy = 0;
        work->vector.vz = -0x3000;
        SnowYawMatrix(rider->heading, &work->matrix);
        ApplyMatrixLV(&work->matrix, &work->vector, &work->vector);
        rider->velocity.vx += work->vector.vx;
        rider->velocity.vz += work->vector.vz;
#ifndef RETAIL_JP
        g_SnowScriptFlag--;
#endif
    }
    step = 32 - (rider->speed >> 4);
    if (g_SnowButtons & SNOW_PAD_LEFT) {
        turn = -step;
    } else {
        turn = g_SnowButtons & SNOW_PAD_RIGHT ? step : 0;
    }
    if (turn != 0) {
        rider->heading += turn;
        SnowYawMatrix(turn, &work->matrix);
        ApplyMatrixLV(&work->matrix, &rider->velocity, &rider->velocity);
    }
    g_SnowBranch = rider->speed >= SNOW_PUSH_SPEED || !(g_SnowButtons & SNOW_PAD_UP);
    SnowRunScript();
    if (rider->state.bytes[0] != SNOW_STATE_PUSH) {
        rider->normal.pad = 0;
    }
}

// Lies in the snow and turns to face down the course.
void SnowStateDown(SnowRider* rider, s32 init) {
    if (init) {
        g_SnowBranch = g_SnowCrashVariant;
        rider->velocity.vx = 0;
        rider->velocity.vz = 0;
        rider->flags |= SNOW_FLAG_STOPPED;
    }

    SnowRunScript();

    if (g_SnowScriptFlag) {
        rider->heading = SnowStepAngle(g_SnowTrackYaw, rider->heading, 0x10);
    }
}

// Gets up after a crash. With Up held at the BRANCH of the script the rider pushes off next.
void SnowStateRise(SnowRider* rider, s32 init) {
    if (init) {
        rider->velocity.vz = 0;
        rider->velocity.vx = 0;
        rider->flags |= SNOW_FLAG_STOPPED;
    }
    g_SnowBranch = (g_SnowButtons / SNOW_PAD_UP) & 1;
    SnowRunScript();
}

// Brakes in a crouch while the button is held.
void SnowStateCrouch(SnowRider* rider, s32 init) {
    s32 target;
    s32 crouch;

    if (init) {
        rider->drift = 0;
        rider->lean = 0;
        rider->normal.pad = 4;
    }

    crouch = rider->lean;
    if (g_SnowButtons & SNOW_PAD_BRAKE) {
        target = (rider->drift == 0) ? 0x20 : 0;
    } else {
        target = 0;
    }

    if (crouch < target) {
        crouch += 2;
    } else if (crouch > target) {
        crouch -= 2;
        if (crouch < 0) {
            crouch = 0;
        }
    }
    rider->lean = crouch;

    SnowBlendPose(SNOW_POSE_RISE, SNOW_POSE_CROUCH, SNOW_OFFSET_RISE, SNOW_OFFSET_CROUCH, -rsin((crouch << 5) + 0x800));
    if (rider->airborneTicks == 0) {
        rider->velocity.vx -= rider->velocity.vx >> 5;
        rider->velocity.vz -= rider->velocity.vz >> 5;
        SnowAlignYawToVel(rider);
    }

    if (rider->lean == 0) {
        rider->state.value = SNOW_STATE_IDLE;
        rider->normal.pad = 0;
    }
}

// The rider has turned too sharply for the speed and spins around. The ride itself bends to the left in both states,
// perhaps because the original copied the first of them.
static inline void SnowSpin(SnowRider* rider, s32 init, SnowWork* work, s32 right) {
    if (init) {
        rider->drift = right ? 128 : -128;
        rider->spin = 0;
        rider->spinTicks = 64;
        rider->tilt.vy = 0;
        rider->normal.pad = 0;
        g_SnowCrashCount++;
    }

    SnowSteer(rider, -rider->lean, work);
    SnowUpdateSpin(rider, work);
}

void SnowStateSpinLeft(SnowRider* rider, s32 init, SnowWork* work) { SnowSpin(rider, init, work, 0); }

void SnowStateSpinRight(SnowRider* rider, s32 init, SnowWork* work) { SnowSpin(rider, init, work, 1); }

void SnowUpdateSpin(SnowRider* rider, SnowWork* work) {
    if (rider->speed < 512) {
        rider->spinTicks = 0;
    }
    if (rider->spinTicks != 0) {
        if (rider->drift != rider->spin) {
            rider->spin += rider->drift >> 3;
        }
        rider->spinTicks--;
    } else if (rider->spin != 0) {
        rider->spin -= rider->drift >> 1;
    } else {
        g_SnowTriggerPending[SNOW_TRIGGER_STRAIGHT] = 1;
    }
    rider->heading += rider->spin;
    SnowRunScript();
}

void SnowStateCrash(SnowRider* rider, s32 init) {
    if (init) {
        if (rider->state.bytes[0] == SNOW_STATE_CRASH_BACK) {
            rider->velocity.vx = -rider->velocity.vx;
            rider->velocity.vz = -rider->velocity.vz;
        }
        rider->velocity.vx >>= 1;
        rider->velocity.vz >>= 1;
        rider->tilt.vy = 0;
        rider->normal.pad = 0;
        g_SnowCrashCount += 2;
        g_SnowCrashVariant = (rider->speed > 1280) ? (g_SnowFrameCounter % 3) + 1 : 0;
    }
    if (g_SnowScriptFlag) {
        SnowApplyBrake(rider);
    }
    SnowRunScript();
    SnowAlignYawToVel(rider);
}

void SnowStateFall(SnowRider* rider, s32 init) {
    if (init) {
        rider->tilt.vy = 0;
        g_SnowCrashCount++;
    }
    SnowApplyBrake(rider);
    SnowRunScript();
    SnowAlignYawToVel(rider);
}

// Slows down a rider who slides over the snow. The script goes on once the rider is slow or after 240 frames.
void SnowApplyBrake(SnowRider* rider) {
    if (rider->airborneTicks < 5) {
        rider->velocity.vx -= rider->velocity.vx >> 5;
        rider->velocity.vz -= rider->velocity.vz >> 5;
        if (rider->speed < 384) {
            rider->normal.pad = 3;
        }
        if ((!g_SnowBranch && rider->speed < 256) || rider->stateTicks > 240) {
            rider->normal.pad = 0;
            g_SnowBranch = 1;
        }
    }
}

void SnowStateReady(SnowRider* rider) {
    SnowRunScript();
    if (g_SnowScriptFlag && (g_SnowButtons & SNOW_PAD_UP)) {
        rider->state.value = SNOW_STATE_PUSH;
    }
}

#ifdef SNOW_SECOND_COURSE
void SnowStateStopped(SnowRider* rider) {
    SnowRunScript();
    rider->flags |= SNOW_FLAG_STOPPED;
}

// Brakes while turning, until the rider looks back up the course.
void SnowStateTurnToStop(SnowRider* rider, s32 init) {
    s32 angle;

    if (init) {
        rider->spin = 0;
    }
    if (g_SnowBranch == 0) {
        rider->velocity.vx -= rider->velocity.vx >> 4;
        rider->velocity.vz -= rider->velocity.vz >> 4;
        if (rider->spin < 0x40) {
            rider->spin += 8;
        }
        rider->heading -= rider->spin;
        angle = rider->heading - g_SnowSegYaw.value;
        if (angle < 0) {
            angle = -angle;
        }
        if (((angle + 0x800) & 0xFFF) < 0x40) {
            g_SnowBranch = 1;
            rider->velocity.vz = 0;
            rider->velocity.vx = 0;
            rider->flags |= SNOW_FLAG_STOPPED;
        }
    }
    SnowRunScript();
}
#endif

#ifndef SNOW_SECOND_COURSE
void SnowStateNone(void) {}
#endif

// Mixes two poses into the current one. A weight of 4096 gives the second pose. The loops are those of SnowBlend in
// interpolate.c, whose arguments would take other registers here.
void SnowBlendPose(void* poseFrom, void* poseTo, void* offsetFrom, void* offsetTo, s32 weight) {
    s16* from = poseFrom;
    s16* to = poseTo;
    s16* dst;
    s32 i;

    dst = g_SnowPose.values;
    for (i = SNOW_CURRENT_POSE_ANGLES; --i != -1;) {
        *dst = *from + (((*to - *from) * weight) >> 12);
        from++;
        to++;
        dst++;
    }
    from = offsetFrom;
    to = offsetTo;
    dst = &g_SnowOffset.vx;
    for (i = 3; --i != -1;) {
        *dst = *from + (((*to - *from) * weight) >> 12);
        from++;
        to++;
        dst++;
    }
}

// Turns the rider the way the ride goes.
void SnowAlignYawToVel(SnowRider* rider) {
    if (rider->speed >= 0x80) {
        rider->heading = SnowStepAngle(ratan2(rider->velocity.vx, rider->velocity.vz) + 0x800, rider->heading, 0x10);
    }
}
