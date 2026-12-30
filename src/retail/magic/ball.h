#ifndef MAGIC_BALL_H
#define MAGIC_BALL_H

#include "effect.h"
#include "launch.h"
#include "ball_flight.h"

// The bone of the caster the ball comes from, in boneIndices
#ifndef BALL_PART
#define BALL_PART PART_MOUTH
#endif

// A ball that flies from the caster to the target and what it turns into there.
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target; // of MagicUpdateCharge: a bit for each target
    s16 caster;
    SVECTOR pos;
    SVECTOR velocity; // or the rotation of a ring
    s16 depthBias;
    s16 pad1A[3];
} HOST_SLOT MagicBallEffect;

extern MagicBallEffect g_BattleEffectSlots[];

void MagicDrawBall(void);
void MagicDrawBallGlow(void);
void MagicDrawBallRing(void);
void MagicDrawBallLightning(void);
void MagicDrawCharge(void);
void MagicUpdatePair(void);
void MagicUpdateCharge(void);

#endif
