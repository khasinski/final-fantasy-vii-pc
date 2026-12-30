#ifndef MAGIC_MODEL_PRIMS_SCATTER_H
#define MAGIC_MODEL_PRIMS_SCATTER_H

#include "effect.h"

// The first Japanese release takes a table of pointers to the buckets.
#ifdef RETAIL_JP
typedef u32* ScatterBucket;
#else
typedef OT_TYPE ScatterBucket;
#endif

// A textured triangle of such a model. They follow the vertices and their own count.
typedef struct {
    s16 v0, v1, v2; // byte offsets into the vertex pool
    s16 grey;       // the renderer reads its low byte only
    u32 uv0;
    u16 uv1;
    u16 uv2;
} MagicShardFace;

// Walks through the data of a model: over the vertices by bytes, over the count, then along the faces.
typedef union {
    u8* bytes;
    s32* count;
    MagicShardFace* face;
} MagicShardPtr;

// Draws a model whose triangles fly apart: see model_prims_scatter.c.
void* MagicAddScatteredPrims(ModelRenderDesc* desc, ScatterBucket* ot, s32 shift, void* buffer, SVECTOR* offset,
                             MATRIX* view, MATRIX* local);

#endif
