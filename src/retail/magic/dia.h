#ifndef RETAIL_MAGIC_DIA_H
#define RETAIL_MAGIC_DIA_H

#include "effect.h"

#define SHARD_PARTS 3
extern s32* g_MagicShardModels[2 * SHARD_PARTS];

// Models, sprites and animation frames
extern s32 g_MagicWaveModelA[];
extern s32 g_MagicWaveModelB[];
extern s32 g_MagicWaveModelC[];
extern s32 g_MagicBeamModelA[];
extern s32 g_MagicBeamModelB[];
extern ModelRenderDesc g_MagicStar;
extern ModelRenderDesc g_MagicHalo;
extern ModelRenderDesc g_MagicRay;
extern ModelRenderDesc g_MagicIcicle;
extern SpriteRenderDesc g_MagicMist;
extern SpriteAnim* g_MagicMistFrames[2];
extern ModelRenderDesc g_MagicShard;
SpriteRenderDesc g_MagicBurst;
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicCone;
extern ModelRenderDesc g_MagicWave;
extern SpriteRenderDesc g_MagicWaveGlow;

// Scene state and timing
extern s16 g_MagicBlowing; // the wave pushes the mist aside
s32 g_MagicPushLength;
s16 g_MagicTargets;
s16 g_MagicCaster;

// Positions and transforms
extern SVECTOR g_MagicStarAngles;
extern SVECTOR g_MagicRayAngles;
extern VECTOR g_MagicIcicleScale;
extern SVECTOR g_MagicIcicleAngles;
VECTOR g_MagicShardScale;
extern SVECTOR g_MagicRingAngles;
extern SVECTOR g_MagicConeAngles;
VECTOR g_MagicWaveScale;
extern SVECTOR g_MagicWaveAngles;
SVECTOR g_MagicIciclePos;
SVECTOR g_MagicPush;
SVECTOR g_MagicSource;
SVECTOR g_MagicPushCenter;
MATRIX g_MagicDirection; // from the caster to the targets

#endif
