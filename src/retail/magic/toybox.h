#ifndef RETAIL_MAGIC_TOYBOX_H
#define RETAIL_MAGIC_TOYBOX_H

#include "effect.h"

// Models, sprites and animation frames
extern s32 g_MagicHammerModel[];
extern s32 g_MagicToyModel1[];
extern s32 g_MagicToyModel2[];
extern s32 g_MagicToyModel3[];
BattleSpriteDesc g_MagicBurst;
SpriteRenderDesc g_MagicDust;
s32* g_MagicToyModel;

// Scene state and timing
s32 g_MagicTargets;

// Positions and transforms
SVECTOR g_MagicCasterPos;

#endif
