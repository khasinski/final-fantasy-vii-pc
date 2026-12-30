#ifndef MAGIC_FROG_H
#define MAGIC_FROG_H

#include "effect.h"

// Two beams from the caster to the target, each an outer and an inner model, swing in mirrored ways and leave smoke at
// their far ends, then a cloud and hits cover the change of the target.
#define STAGE_FADE_FRAMES 10

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place; of a beam and its smoke, vy: the heading, not read
    s16 height;       // of a beam: its scale lengthwise; of the path: how far around the target the hits spread
    s16 pad16;
    s16 distance; // of a beam: its length
    s16 kind;     // of a beam: bit 0 the inner model, bit 1 the side; of the smoke: which animation plays
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicFrogEffect;

extern MagicFrogEffect g_BattleEffectSlots[];
MATRIX g_MagicHeading;

void MagicDrawSmoke(void);
void MagicUpdatePath(void);

#endif
