#ifndef RETAIL_MAGIC_DEBUCHO_H
#define RETAIL_MAGIC_DEBUCHO_H

#include "effect.h"

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicShadow;
extern ModelRenderDesc g_MagicRing;
SpriteRenderDesc g_MagicDust;

// Positions and transforms
extern MATRIX g_MagicShadowMatrix;
extern MATRIX* g_MagicShadowView;
extern MATRIX g_MagicRingMatrix;
extern MATRIX* g_MagicRingView;
MATRIX g_MagicScene;
extern SVECTOR g_MagicSceneRotation;

// Drawing buffers and scratchpad pointers
extern TILE g_MagicBackdrop[2];

// Scene state and timing
s32 g_MagicBackdropIndex;
extern s16 g_MagicCameraNear[];
extern s16 g_MagicCameraFar[];
s32 g_MagicTargets;

#endif
