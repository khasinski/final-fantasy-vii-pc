#ifndef MAGIC_NONOSHI_H
#define MAGIC_NONOSHI_H

#include "model_prims_scatter.h"
#include "targets.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place
    s16 angle;
    s16 letter;
    s16 radius;
    s16 scale;
    s16 pitch; // of the path: the target
    s16 pad1E;
} HOST_SLOT MagicCurseEffect;

#define SHARD_COUNT 128
#define LETTER_COUNT 5

extern MagicCurseEffect g_BattleEffectSlots[];
extern MagicCurseEffect g_BattleDetachedSlots[];
extern s32* g_MagicLetterModels[LETTER_COUNT];

void MagicInitShards(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicExplosion;
extern ModelRenderDesc g_MagicBlast;
ModelRenderDesc g_MagicShards;
extern ModelRenderDesc g_MagicLetter;

// Scene state and timing
s32 g_MagicExplosionFrames;
extern s16 g_MagicLettersDone;

// Positions and transforms
SVECTOR g_MagicShardOffsets[SHARD_COUNT];
SVECTOR g_MagicShardVelocities[SHARD_COUNT];
SVECTOR g_MagicBlastAngles;
extern VECTOR g_MagicShardsScale;
extern SVECTOR g_MagicShardsAngles;

#endif
