#ifndef RETAIL_MAGIC_HEAVY_SHOT_H
#define RETAIL_MAGIC_HEAVY_SHOT_H

#include "effect.h"

// Positions and transforms
extern MATRIX g_MagicChargeMatrix;
extern SVECTOR g_MagicChargeRotation1;
extern SVECTOR g_MagicChargeRotation2;
extern VECTOR g_MagicChargeScale;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicCharge;
BattleSpriteDesc g_MagicSparks[3];
extern BattleSpriteDesc g_MagicDebris[3];
extern BattleSpriteDesc g_MagicHitSparks[3];

#endif
