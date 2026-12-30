#ifndef RETAIL_MAGIC_SLOW_H
#define RETAIL_MAGIC_SLOW_H

#include "effect.h"

// The parts of the effect, in frames.
#define FLIGHT_FRAMES 30 // the clock flies to a place above the targets and opens
#define TURN_FRAMES 15   // it turns to the camera
#define BLOWUP_FRAMES 15 // it tumbles, flattens, grows to almost four times its size and fades

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[6];
} HOST_SLOT MagicClockEffect;

extern MagicClockEffect g_BattleEffectSlots[];
s16 g_MagicTargets;
MATRIX g_MagicMatrix;
#define MODEL_SIZE 0x21E4 // of the clock, in bytes
extern s32 g_MagicClock[MODEL_SIZE / 4];

void MagicDrawClock(void);

#endif
