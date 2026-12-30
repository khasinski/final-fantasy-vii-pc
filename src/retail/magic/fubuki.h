#ifndef RETAIL_MAGIC_FUBUKI_H
#define RETAIL_MAGIC_FUBUKI_H

#include "effect.h"

// Positions and transforms
extern MATRIX g_MagicUnitMatrix;
extern VECTOR g_MagicConeScale;
extern SVECTOR g_MagicConeAngles;
MATRIX g_MagicWindMatrix;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicFog;
extern ModelRenderDesc g_MagicCone;
extern ModelRenderDesc g_MagicCrystal;

// Scene state and timing
extern s16 g_MagicFogLevel;
extern s16 g_MagicSnowLevel;
s16 g_MagicWindAngle;

#endif
