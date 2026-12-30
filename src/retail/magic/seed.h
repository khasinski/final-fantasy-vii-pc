#ifndef RETAIL_MAGIC_SEED_H
#define RETAIL_MAGIC_SEED_H

#include "effect.h"
#include "launch.h"

// Two seeds a frame fly at the target, bounce off and fall to the ground.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 shape;        // of a seed
    s16 depth;        // of a puff
    s16 yaw;
    s16 pitch;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicSeedEffect;

extern MagicSeedEffect g_BattleEffectSlots[];

void MagicDrawPuff(void);

#endif
