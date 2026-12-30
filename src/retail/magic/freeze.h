#ifndef RETAIL_MAGIC_FREEZE_H
#define RETAIL_MAGIC_FREEZE_H

#include "effect.h"

SpriteAnim g_MagicPuffFrames;

// Positions and transforms
SVECTOR g_MagicCenter;
extern MATRIX g_MagicIceMatrix;
extern MATRIX g_MagicFlareMatrix;
MATRIX g_MagicWaveMatrix;
extern MATRIX g_MagicPillarMatrix;
extern MATRIX g_MagicRingMatrix;

// Scene state and timing
s32 g_MagicTarget;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicFlake;
extern ModelRenderDesc g_MagicIce;
extern ModelRenderDesc g_MagicFlare;
extern SpriteRenderDesc g_MagicPuff;
extern ModelRenderDesc g_MagicWave;
extern ModelRenderDesc g_MagicSpikes;
extern ModelRenderDesc g_MagicRing;

#endif
