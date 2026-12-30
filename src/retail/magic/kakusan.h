#ifndef RETAIL_MAGIC_KAKUSAN_H
#define RETAIL_MAGIC_KAKUSAN_H

#include "effect.h"

// Scene state and timing
s32 g_MagicLineFrameCount;
extern s32 g_MagicGlowLevel;
extern s16 g_MagicMuzzleLevel;
s16 g_MagicTargets;
s16 g_MagicBeamLength;

// Models, sprites and animation frames
extern SpriteAnim g_MagicShortDashes;
extern SpriteAnim g_MagicLongDashes;
extern SpriteRenderDesc g_MagicGlow;
extern SpriteRenderDesc g_MagicRay;
extern SpriteRenderDesc g_MagicFlare;
extern ModelRenderDesc g_MagicMuzzle;
extern s32* g_MagicMuzzleModels[4];
extern SpriteRenderDesc g_MagicLine;

// Positions and transforms
extern VECTOR g_MagicRayScale;
extern SVECTOR g_MagicMuzzleAngles;
extern VECTOR g_MagicMuzzleScale;
extern SVECTOR g_MagicLineAngles;
SVECTOR g_MagicTargetPos;
MATRIX g_MagicBeamMatrix;

#endif
