#ifndef MAGIC_BIOGA2_H
#define MAGIC_BIOGA2_H

#include "bio.h"

SVECTOR g_MagicCenter;
s32 g_MagicTargets;
extern u32 g_MagicSmokeTexture[];

#define SMOKE_SHAPES 15
extern SVECTOR* g_MagicSmokeShapes[SMOKE_SHAPES];

void MagicUpdateBioga(void);

#endif
