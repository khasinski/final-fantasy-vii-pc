#ifndef RETAIL_MAGIC_OSEN_H
#define RETAIL_MAGIC_OSEN_H

#include "effect.h"
#include "view.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the targets are; of the veil: its rotation
    s16 pad14[3];
    s16 phase; // of the sway of a shot's cloud
    s16 pad1C[2];
} HOST_SLOT MagicShotEffect;

extern MagicShotEffect g_BattleEffectSlots[];
extern MagicShotEffect g_BattleDetachedSlots[];
s32 g_MagicTargets;

#endif
