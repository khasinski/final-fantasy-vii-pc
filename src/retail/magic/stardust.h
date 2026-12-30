#ifndef RETAIL_MAGIC_STARDUST_H
#define RETAIL_MAGIC_STARDUST_H

#include "effect.h"

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicHit;
extern s32 g_MagicShootingStarModel[];
extern s32 g_MagicRingModel[];
extern SpriteRenderDesc g_MagicGrain;
extern SpriteRenderDesc g_MagicStar;
extern SpriteRenderDesc g_MagicSlowingStar;
extern SpriteRenderDesc g_MagicGlow;
extern SpriteRenderDesc g_MagicSlowingGlow;

// Positions and transforms
extern VECTOR g_MagicShootingStarDirection;

// Scene state and timing
extern s32 g_MagicRandom[256];
s32 g_MagicTargets;
s32 g_MagicRandomIndex;

#endif
