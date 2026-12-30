#ifndef RETAIL_MAGIC_BRAVER_H
#define RETAIL_MAGIC_BRAVER_H

#include "effect.h"

// Scene state and timing
extern s32 g_MagicTrailIndex;
s32 g_MagicFlashFrames; // the count at the head of the sprite's data
s32 g_MagicHitFrames;

// Positions and transforms
extern SVECTOR g_MagicTipOffset;
extern SVECTOR g_MagicFlashOffset;
extern MATRIX g_MagicFlashMatrix;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicFlash;
extern SpriteRenderDesc g_MagicHit;

#endif
