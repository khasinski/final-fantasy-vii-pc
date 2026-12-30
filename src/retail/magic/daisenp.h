#ifndef RETAIL_MAGIC_DAISENP_H
#define RETAIL_MAGIC_DAISENP_H

#include "effect.h"

// Scene state and timing
s32 g_MagicWandering;
s32 g_MagicTargets;
s32 g_MagicNextDust;

// Positions and transforms
SVECTOR g_MagicWindPos;
SVECTOR g_MagicPathPos;
VECTOR g_MagicPathSide;
VECTOR g_MagicPathStep;
VECTOR g_MagicPathDirection;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicPuff;
extern SpriteRenderDesc g_MagicDustSprite;

#endif
