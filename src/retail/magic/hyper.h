#ifndef MAGIC_HYPER_H
#define MAGIC_HYPER_H

#include "model_prims_scatter.h"

// The Hyper Jump of Cid: where he lands, a dome of light swells and bursts.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR angles; // of a petal; of a puff: its velocity
    s16 turn;
    s16 pad16;
    s16 height;
    s16 type; // of a ring: its model; of a petal: 1 or -1, to which side it sways first
    s16 pad1C;
    s16 caster; // who jumps, only in the attack and the trail
} HOST_SLOT MagicJumpEffect;

#define SHARD_COUNT 176
#define VERTEX_COUNT 114
#define RING_FRAMES 20
#define PETAL_FRAMES 40
#define SHELL_FRAMES 20
#define SHARD_FRAMES 20
#define TRAIL_FRAMES 6

extern MagicJumpEffect g_BattleEffectSlots[];
SVECTOR g_MagicShardOffsets[SHARD_COUNT];

void MagicInitShards(void);
void MagicMoveShards(void);

void MagicDrawShards(void);
void MagicDrawPuff(void);
void MagicDrawRing(void);
void MagicDrawPetal(void);
void MagicDrawShell(void);

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicPuff;
extern ModelRenderDesc g_MagicRing;
extern s32* g_MagicRingModels[2];
extern ModelRenderDesc g_MagicPetal;
ModelRenderDesc g_MagicShards;
extern ModelRenderDesc g_MagicShell;

// Scene state and timing
s32 g_MagicPuffFrames;
extern s32 g_MagicShellCore[];
extern s32 g_MagicShellInner[];
extern s32 g_MagicShellOuter[];

// Positions and transforms
extern SVECTOR g_MagicRingAngles;
extern VECTOR g_MagicPetalScale;
extern VECTOR g_MagicShardsScale;
extern SVECTOR g_MagicShardsAngles;
extern VECTOR g_MagicShellScale;
extern SVECTOR g_MagicShellAngles;
extern SVECTOR g_MagicInnerFrom[VERTEX_COUNT];
extern SVECTOR g_MagicInnerTo[VERTEX_COUNT];
extern SVECTOR g_MagicOuterFrom[VERTEX_COUNT];
extern SVECTOR g_MagicOuterTo[VERTEX_COUNT];

#endif
