#ifndef RETAIL_MAGIC_SHINRA_H
#define RETAIL_MAGIC_SHINRA_H

#include "effect.h"

// Positions and transforms
extern SVECTOR g_MagicRingRotation;
extern VECTOR g_MagicBeamScale;
extern SVECTOR g_MagicBeamRotation;
SVECTOR g_MagicTargetPos;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicBeam;

// Scene state and timing
extern s16 g_MagicBeamFade; // stays 0
extern s16 g_MagicFlashRed;
s16 g_MagicFlashLevel;
s16 g_MagicTargets;

#endif
