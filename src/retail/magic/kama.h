#ifndef MAGIC_KAMA_H
#define MAGIC_KAMA_H

#include "effect.h"
#include "hit_draw.h"

// A sickle, its puffs and cuts, or the controller.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR turn; // of the attack: where the target is
    s16 pad14;
    s16 phase;
    s16 phaseStep; // of a cut (MagicDrawSequence): its animation
    s16 radius;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicSickleEffect;

#define SICKLE_FRAMES 35

extern MagicSickleEffect g_BattleEffectSlots[];

void MagicDrawPuff(void);
void MagicDrawSickle(void);

#endif
