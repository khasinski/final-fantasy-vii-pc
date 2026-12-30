#ifndef RETAIL_MAGIC_WALL_H
#define RETAIL_MAGIC_WALL_H

#include "effect.h"

s32 g_MagicBarrierScale; // 0x1000 is the size of the model
s32 g_MagicBarrierFade;  // how far it is dimmed at its brightest: 0 not at all, 0x1000 to nothing

void MagicSpawnBarrier(s32 target, s32 caster);

#endif
