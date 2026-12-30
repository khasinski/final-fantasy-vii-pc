#ifndef RETAIL_MAGIC_TSOL_H
#define RETAIL_MAGIC_TSOL_H

#include "effect.h"

// Models, sprites and animation frames
extern BattleSpriteDesc g_MagicSpark;

// Positions and transforms
extern MATRIX g_MagicSparkMatrix;
SVECTOR g_MagicTargetPos;
SVECTOR g_MagicCasterPos;
MATRIX g_MagicMatrix;
MATRIX g_MagicView;

// Scene state and timing
s32 g_MagicTargets;

#endif
