#ifndef RETAIL_MAGIC_KNIGHTS_SHATTER_H
#define RETAIL_MAGIC_KNIGHTS_SHATTER_H

#include "effect.h"

// Positions and transforms
MATRIX* g_MagicShardMats;

// Scene state and timing
u32* g_MagicShardColors;
extern s32 g_MagicShardPage;

// Drawing buffers and scratchpad pointers
extern ScaleWork* g_MagicShardWaveWork;
extern ScaleWork* g_MagicShardFlyWork;
extern TILE g_MagicShardTiles[2];
extern ModelWork* g_MagicShatterWork;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicShardRender;

#endif
