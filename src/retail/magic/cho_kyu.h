#ifndef MAGIC_CHO_KYU_H
#define MAGIC_CHO_KYU_H

#include "effect.h"

MATRIX g_MagicBurstBasis;

void MagicDrawHalo(void);
void MagicDrawBall(void);

// Scene state and timing
extern s16 g_MagicShotLevel;
s16 g_MagicShotAngle; // not of the shot: a random one for what it throws off
s16 g_MagicTargets;

// Positions and transforms
extern VECTOR g_MagicShotScale;
extern SVECTOR g_MagicShotRotation;

// Models, sprites and animation frames
ModelRenderDesc g_MagicShot;
extern SpriteRenderDesc g_MagicShotGlow;
extern SpriteRenderDesc g_MagicSpark;
extern s32 g_MagicShotModel1[];
extern s32 g_MagicShotModel2[];
extern s32 g_MagicShotModel3[];

#endif
