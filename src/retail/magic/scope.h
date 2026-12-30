#ifndef RETAIL_MAGIC_SCOPE_H
#define RETAIL_MAGIC_SCOPE_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR targetPos; // of a beam and its flashes: the yaw in vy, which nothing uses
    s16 scale;
    s16 index;
    s16 length;
    s16 animation; // of a flash: which of the two runs
    s16 pad1C[2];
} HOST_SLOT MagicSightEffect;

extern MagicSightEffect g_BattleEffectSlots[];
MATRIX g_MagicBeamBasis;

// Returns nothing that is set or used, but the original has a result type.
s32 MagicDrawSight(void);

#endif
