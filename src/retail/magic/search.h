#ifndef RETAIL_MAGIC_SEARCH_H
#define RETAIL_MAGIC_SEARCH_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR targetPos; // of a beam and its sparks: the yaw in vy, which nothing uses
    s16 scale;
    s16 index; // of a beam: 0 and 1 swing to one side, 2 and 3 to the other; the odd ones are wide
    s16 target;
    s16 pad1A;
    s16 length;
    s16 pad1E;
} HOST_SLOT MagicSightEffect;

extern MagicSightEffect g_BattleEffectSlots[];
MATRIX g_MagicBeamBasis;

s32 MagicDrawSight(void);

#endif
