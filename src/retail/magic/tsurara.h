#ifndef RETAIL_MAGIC_TSURARA_H
#define RETAIL_MAGIC_TSURARA_H

#include "effect.h"
#include "hit_draw.h"

// Icicle Drop: icicles fall around the target, and snowflakes fly up from the ground under it.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the whole effect: where the target is
    s16 picture;      // of a snowflake; of an icicle: its model
    s16 yaw;
    s16 pitch;
    s16 target;
    s16 pad1C[2];
} HOST_SLOT MagicTsuraraEffect;

extern MagicTsuraraEffect g_BattleEffectSlots[];
extern MagicTsuraraEffect g_BattleDetachedSlots[];

void MagicDrawFlake(void);
void MagicDrawIcicle(void);

#endif
