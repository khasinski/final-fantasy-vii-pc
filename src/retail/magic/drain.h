#ifndef MAGIC_DRAIN_H
#define MAGIC_DRAIN_H

#include "effect.h"

// An orb flies from the caster to the target and draws light in. Three balls leave it and come back to the caster.

// A sprite, the orb or the controller of the drain effects.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // the controller keeps the position of the target here
    s16 angle;        // or the shape of a drop
    s16 scale;
    s16 radius;
    s16 height; // or the phase of the radius
    s16 target; // or what the scale is divided by
    s16 caster;
} HOST_SLOT MagicDrainEffect;

extern MagicDrainEffect g_BattleEffectSlots[];

void MagicDrawDrop(void);
void MagicDrawSwirl(void);

#endif
