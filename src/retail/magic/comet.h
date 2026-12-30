#ifndef MAGIC_COMET_H
#define MAGIC_COMET_H

#include "effect.h"
#include "attack_target.h"

// Frames from the sky to the ground
#ifndef COMET_FRAMES
#define COMET_FRAMES 15
#endif

#define SPARK_FLIGHT_FRAMES 6 // until a spark is on the path of the comet

// One layout for the tasks of comet and cometeo.
typedef struct {
    // Of the controller of comet: the target; of cometeo: the next entry of the hit list. Of a rock: its bounces.
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    u8 angle[4]; // of a rock, 256 to the turn
    u8 spin[4];  // the same in a frame, without a sign
    s16 scale;
    s16 shape;
} HOST_SLOT MagicCometEffect;

extern MagicCometEffect g_BattleEffectSlots[];

void MagicDrawComet(void);
void MagicDrawSpark(void);
void MagicDrawCrater(void);
void MagicDrawRock(void);
void MagicDrawBurst(void);

#endif
