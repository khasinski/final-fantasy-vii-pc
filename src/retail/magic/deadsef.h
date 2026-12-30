#ifndef MAGIC_DEADSEF_H
#define MAGIC_DEADSEF_H

#include "effect.h"

// The end of Sephiroth: light breaks out of him (deadsef_lights.c) until he falls apart into the single faces of his
// model (deadsef_shards.c, deadsef_prims.c). deadsef_sequence.c starts the parts.
#define DEAD_SHARDS 2428
#define DEAD_ACTOR START_ENEMY
#define SHARDS_FRAMES 510

typedef struct {
    SVECTOR corners[4]; // around the centre
} MagicShard;

typedef struct {
    s16 time;
    s16 speed; // along z
} MagicShardStart;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR angles;
    s16 size;
    s16 offset; // of a ray: from the light to where it starts
    s16 pad18[4];
} HOST_SLOT MagicEffectSlot;

extern MagicEffectSlot g_BattleEffectSlots[];
MagicShard g_MagicShards[DEAD_SHARDS];
SVECTOR g_MagicShardPos[DEAD_SHARDS];
s16 g_MagicShardFade[DEAD_SHARDS];
MagicShardStart g_MagicShardStart[DEAD_SHARDS];
extern MATRIX g_MagicActorMatrix; // moves all shards along z
SVECTOR g_MagicLight;      // where the rays start
SVECTOR g_MagicActorPos;

void MagicMoveShards(s32 now);
void* MagicAddShardPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MagicShard** shards,
                         SVECTOR** places, s16** fades);
void MagicUpdateFlicker(void);
void MagicAddRays(void);
void MagicAddFlashes(void);
void MagicSplitActor(void);
void MagicDrawShards(void);
void MagicDrawWhite(void);

// Scene state and timing
extern s16 g_MagicFlickerFrames[]; // up to -1
extern s32 g_MagicRayTimer;
s32 g_MagicRayAngle;
s32 g_MagicFlashTimer;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicRayDesc;
extern ModelRenderDesc g_MagicFlashDesc;

// Positions and transforms
extern MATRIX g_MagicRayView;
extern MATRIX g_MagicRayScale;

// Drawing buffers and scratchpad pointers
extern ScaleWork* g_MagicRayWork; // the scale is not used

#endif
