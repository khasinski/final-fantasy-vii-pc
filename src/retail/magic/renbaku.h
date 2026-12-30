#ifndef RETAIL_MAGIC_RENBAKU_H
#define RETAIL_MAGIC_RENBAKU_H

#include "effect.h"

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicPuff;

// Scene state and timing
s32 g_MagicTargets;
s32 g_MagicNextPuff;

// Positions and transforms
SVECTOR g_MagicCenter;
SVECTOR g_MagicPathPos;
VECTOR g_MagicFromCamera;
VECTOR g_MagicSideways;
VECTOR g_MagicPathStep;

#endif
