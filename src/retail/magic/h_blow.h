#ifndef RETAIL_MAGIC_H_BLOW_H
#define RETAIL_MAGIC_H_BLOW_H

#include "effect.h"

SpriteAnim g_MagicFlameFrames;

// Scene state and timing
s32 g_MagicTarget;
u8 g_MagicTargetFlags;

// Positions and transforms
SVECTOR g_MagicTargetRoot;
MATRIX g_MagicView;
extern MATRIX g_MagicShadowMatrix;
MATRIX g_MagicMatrix;
SVECTOR* g_MagicCasterPos;

// Models, sprites and animation frames
ModelRenderDesc g_MagicBurst;
extern ModelRenderDesc g_MagicRing;
extern SpriteRenderDesc g_MagicFlame;
extern ModelRenderDesc g_MagicShadow;

// Drawing buffers and scratchpad pointers
extern ScaleWork* g_MagicBurstWork;
extern ScaleWork* g_MagicRingWork;
extern ModelWork* g_MagicFlameWork;
extern VectorWork* g_MagicThrownWork;

#endif
