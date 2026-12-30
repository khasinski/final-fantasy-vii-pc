#ifndef RETAIL_MAGIC_YU_WAKU_H
#define RETAIL_MAGIC_YU_WAKU_H

#include "effect.h"
#include "launch.h"

#define KIND_COUNT 4 // of stars

extern SpriteAnim* g_MagicStarFrames[KIND_COUNT];
extern SpriteAnim* g_MagicFallingStarFrames[KIND_COUNT];

// Scene state and timing
extern s32 g_MagicHeartGlowSphere[];
s32 g_MagicBubbleFrameCount;
s16 g_MagicFlashLevel; // goes up and down, but nothing reads it
s16 g_MagicFallingStarAngle;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicBubble;
extern SpriteRenderDesc g_MagicStar;
extern SpriteRenderDesc g_MagicFallingStar;
extern ModelRenderDesc g_MagicHeart;

#endif
