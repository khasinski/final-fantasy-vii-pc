#ifndef MAGIC_TITAN_SHARDS_H
#define MAGIC_TITAN_SHARDS_H

#include "model_prims.h"
#include <inline_o.h>
#include <gtemac.h>

#define SHARD_FADE_START 0x800
#define SHARD_FADE_END 0x1000

// One face of the ground, thrown up on its own.
typedef struct {
    s16 fade;
    s16 pad2;
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR rotation;
    SVECTOR spin;
} MagicShard;

#define STONES 171
#define PLATE_PIECES 204

extern s32 g_MagicGroundModel[];       // the size of the vertex pool, then the pool
extern SVECTOR g_MagicStoneVertices[]; // the ground when it is raised
MagicShard g_MagicStones[STONES];
extern s32 g_MagicPlateModel[];
extern s32 g_MagicPlateModel[];
#undef g_MagicPlateVertices
#define g_MagicPlateVertices ((SVECTOR*)(g_MagicPlateModel + 1)) // the pool of g_MagicPlateModel, behind its size
MagicShard g_MagicPieces[PLATE_PIECES];

// In the scratchpad.
typedef struct {
    SVECTOR vertices[5]; // the corners of the face relative to its middle; the last one is the middle
    MATRIX matrix;
    SVECTOR* corners[4]; // in the vertex pool
} ShardWork;

#define SHARD_WORK ((ShardWork*)PSX_SCRATCHPAD(0x200))

void* MagicAddLandingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* view,
                            MagicShard* shard);
void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* view, MagicShard* shard);

#endif
