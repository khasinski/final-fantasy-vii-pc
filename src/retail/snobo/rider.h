#ifndef RETAIL_SNOW_RIDER_H
#define RETAIL_SNOW_RIDER_H

#include "tile.h"
#include "yaw.h"

#define SNOW_PAD_SHARP (SNOW_PAD_L1 | SNOW_PAD_R1)
#define SNOW_PAD_JUMP SNOW_PAD_CROSS
#define SNOW_PAD_BRAKE (SNOW_PAD_DOWN | SNOW_PAD_SQUARE)

u8 g_SnowBranch;     // which way the script of the rider goes on
u8 g_SnowScriptFlag; // set by the script, for the code of the state

void SnowRunScript(void);
void SnowAlignYawToVel(SnowRider* rider);

// State handlers. Only a few use all three arguments passed by the rider.
void SnowStateScript(SnowRider* rider, s32 init);
void SnowStateIdle(SnowRider* rider);
void SnowStatePush(SnowRider* rider, s32 init, SnowWork* work);
void SnowStateJump(SnowRider* rider);
void SnowStateTrick(SnowRider* rider);
void SnowStateTumble(SnowRider* rider, s32 init, SnowWork* work);
void SnowStateCrash(SnowRider* rider, s32 init);
void SnowStateFall(SnowRider* rider, s32 init);
void SnowStateDown(SnowRider* rider, s32 init);
void SnowStateReady(SnowRider* rider);
void SnowStateTurnLeft(SnowRider* rider, s32 init, SnowWork* work);
void SnowStateTurnRight(SnowRider* rider, s32 init, SnowWork* work);
void SnowStateRise(SnowRider* rider, s32 init);
void SnowStateCrouch(SnowRider* rider, s32 init);
void SnowStateSpinLeft(SnowRider* rider, s32 init, SnowWork* work);
void SnowStateSpinRight(SnowRider* rider, s32 init, SnowWork* work);
#ifdef SNOW_SECOND_COURSE
void SnowStateStopped(SnowRider* rider);
void SnowStateTurnToStop(SnowRider* rider, s32 init);
#else
void SnowStateNone(void);
#endif

void SnowUpdateSlideSfx(SnowRider* rider);

void SnowHandleCollision(SnowRider* rider, s32 impact);

#endif
