#ifndef RETAIL_MAGIC_GAISHU_H
#define RETAIL_MAGIC_GAISHU_H

#include "effect.h"

// Scene state and timing
s16 g_MagicTargets;
extern s16 g_MagicCylinderLevel;
s16 g_MagicDomeScale;
extern s16 g_MagicRingLevel;

// Positions and transforms
SVECTOR g_MagicCenter;
extern SVECTOR g_MagicDomeRotation;
extern SVECTOR g_MagicRingRotation;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicCylinder;
extern ModelRenderDesc g_MagicRing;

#endif
