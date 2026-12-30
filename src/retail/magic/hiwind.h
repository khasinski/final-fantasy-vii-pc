#ifndef RETAIL_MAGIC_HIWIND_H
#define RETAIL_MAGIC_HIWIND_H

#include "effect.h"

// Positions and transforms
SVECTOR g_MagicTargetPos;
extern VECTOR g_MagicFlameScale;
extern VECTOR g_MagicBombScale;
extern SVECTOR g_MagicBombAngles;
SVECTOR g_MagicBlastAngles;
VECTOR g_MagicBlastScale;

// Scene state and timing
s16 g_MagicTargets;
s16 g_MagicFlashLevel;
s32 g_MagicFlameFrameCount;
s32 g_MagicSmokeFrameCount;
extern s16 g_MagicHits;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicFlame;
SpriteRenderDesc g_MagicSmoke;
extern ModelRenderDesc g_MagicBomb;
extern ModelRenderDesc g_MagicBlast;

#endif
