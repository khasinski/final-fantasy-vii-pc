#ifndef RETAIL_MAGIC_RAISE_H
#define RETAIL_MAGIC_RAISE_H

#include "effect.h"

// Scene state and timing
extern s32 g_MagicEntryData[];
s32 g_MagicTargets;
s32 g_MagicTarget;

// Models, sprites and animation frames
extern s32 g_MagicRingModel[];
BattleSpriteDesc g_MagicSmoke;
extern BattleSpriteDesc g_MagicVapour;
SpriteRenderDesc g_MagicLight;

#endif
