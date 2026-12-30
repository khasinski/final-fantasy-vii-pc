#ifndef RETAIL_MAGIC_IYASHI_H
#define RETAIL_MAGIC_IYASHI_H

#include "effect.h"

// Models, sprites and animation frames
BattleModel* g_MagicCasterModel; // set, but nothing reads it
extern ModelRenderDesc g_MagicGlow;
extern SpriteAnim g_MagicSparkleFrames1;
extern SpriteAnim g_MagicSparkleFrames2;
extern SpriteRenderDesc g_MagicSparkle;
extern BattleSpriteDesc g_MagicShine;

// Positions and transforms
SVECTOR* g_MagicCasterPos;
extern SVECTOR g_MagicHandOffset;
extern SVECTOR g_MagicSparkleRotation;
SVECTOR g_MagicRibbonRotation;

// Scene state and timing
s32 g_MagicTargets;

#endif
