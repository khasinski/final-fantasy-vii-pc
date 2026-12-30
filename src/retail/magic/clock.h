#ifndef MAGIC_CLOCK_H
#define MAGIC_CLOCK_H

#include "effect.h"

// The body, a dial or a hand of the clock that stands in front of a target.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle; // around the axis of the clock
    s16 heading;
    s16 distance; // in front of the target
    s16 approach; // how much closer to the target a dial or a hand comes in each of the last frames
    s16 scale;
    s16 growth;   // in a frame; the hand gets smaller by it, and its images larger from one to the next
    s16 maxScale; // of the images of a hand
    s16 shrink;   // in each of the last frames
    s16 target;
    s16 pad;
} HOST_SLOT MagicClockEffect;

#define HAND_IMAGES 4
#define BODY_GROWTH_FRAMES 4
#define DIAL_GROWTH_FRAMES 8
#define HAND_SWEEP_FRAMES 8   // for half a turn
#define CLOCK_STRIKE_FRAME 25 // the target is hit; the clock turns and shrinks from here on
#define CLOCK_FRAMES 35

extern MagicClockEffect g_BattleEffectSlots[];
extern s16 g_MagicClockTrailAngles[HAND_IMAGES];
extern s16 g_MagicClockTrailFades[HAND_IMAGES];

void MagicDrawClockBody(void);
void MagicDrawClockDial(void);
void MagicDrawClockHand(void);

#endif
