#ifndef RETAIL_MAGIC_QUAKE_H
#define RETAIL_MAGIC_QUAKE_H

#include "effect.h"
#include "hit_draw.h"

// The attack on a target, the crack that runs along the ground to it, and the spikes, stones and puffs of both.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: the place of the target; of a spike: its own place
    s16 pad14;
    s16 picture; // of a stone; of a puff: which animation; of a spike: its place in the row
    s16 pad18[2];
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicQuakeEffect;

extern MagicQuakeEffect g_BattleEffectSlots[];
extern MagicQuakeEffect g_BattleDetachedSlots[];
SVECTOR g_MagicPathStart; // the root of the caster

#define DEBRIS_KINDS 20      // pictures of a stone
#define LARGE_DEBRIS_KINDS 4 // the first of them

void MagicDrawSpike(void);
void MagicUpdateCrack(void);

#endif
