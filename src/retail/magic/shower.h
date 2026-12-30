#ifndef RETAIL_MAGIC_SHOWER_H
#define RETAIL_MAGIC_SHOWER_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 angle;        // of the drop around an orb; for MagicUpdateOrbs the way to the target
    s16 radius;       // of its circle
    s16 scale;        // of a drop; for MagicUpdateOrbs the speed of the orbs
    s16 picture;      // of an orb: the frame it shows all the time; of a MagicDrawSequence: its animation
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicShowerEffect;

extern MagicShowerEffect g_BattleEffectSlots[];

void MagicDrawDisc(void);
void MagicUpdateOrbs(void);

#endif
