#ifndef RETAIL_MAGIC_CROSS_H
#define RETAIL_MAGIC_CROSS_H

#include "effect.h"

// Northern Cross and Southern Cross.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // of the attack: where the caster is; nothing reads it
    s16 padC[4];
    s16 angle;
    // The way a falling light or crystal turns, or the animation of a flash: 0 a small one, 1 to 4 a larger one in its
    // four mirrorings, 5 a third.
    s16 kind;
    s16 radius;
    s16 pad1A[3];
} HOST_SLOT MagicCrossEffect;

extern MagicCrossEffect g_BattleEffectSlots[];
extern MagicCrossEffect g_BattleDetachedSlots[];

#endif
