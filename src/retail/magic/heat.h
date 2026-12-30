#ifndef MAGIC_HEAT_H
#define MAGIC_HEAT_H

#include "effect.h"
#include "hit_draw.h"

// The orb or the wave over the middle of the battlefield, what rises from the ground, or the controller.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR targetCenter; // written by MagicStart, never read
    s16 angle;            // of a rock
    s16 shape;            // of a rock or a stone
    u8 pad18[8];
} HOST_SLOT MagicHeatEffect;

extern MagicHeatEffect g_BattleEffectSlots[];
s16 g_MagicTargets;

void MagicDrawOrb(void);
void MagicDrawWave(void);

#endif
