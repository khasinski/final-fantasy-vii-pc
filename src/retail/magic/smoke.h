#ifndef RETAIL_MAGIC_SMOKE_H
#define RETAIL_MAGIC_SMOKE_H

#include "effect.h"

// Smoke around a target (minimam, todo) or around the middle of all targets (kusai, ayasii). The task of the attack has
// the box the puffs appear in. While it smokes, each frame takes a few puffs of the pool and starts a task that draws
// them.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // half the width of the box
    s16 width;
    s16 rise;   // how far the box reaches below the place; in todo its height above the ground
    s16 height; // not used in todo
    s16 scale;  // of the puffs, each has 1/2 to 3/2 of it
    s16 pad16;
    union {
        s16 firstPuff; // of the puffs of a frame: the first in the pool
        s16 target;    // of the attack in minimam and todo
    } u;
    s16 pad1A[3];
} HOST_SLOT MagicSmokeEffect;

extern MagicSmokeEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicPuff;
s32 g_MagicNextPuff;

#endif
