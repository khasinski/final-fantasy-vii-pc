#ifndef MAGIC_MODEL_PRIMS_H
#define MAGIC_MODEL_PRIMS_H

#include <common.h>
#include <libgpu.h>
#include <battle/battle.h>
#include "effect_prims.h"

// A model is the size of its vertex pool, the pool and four face lists. Faces
// address vertices by their byte offset into the pool. Unlike the engine's
// BattleModelAddPrims, the renderers of the MAGIC overlays ignore the uvOffset
// and clut of the descriptor, all but model_prims_uv.c.
typedef struct {
    s16 v0, v1, v2;
    u8 grey;
    u8 attr;
    u32 uv0; // with the clut
    u16 uv1;
    u16 uv2;
} ModelFaceFT3;

typedef struct {
    s16 v0, v1, v2, v3;
    u32 uv0; // with the clut
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u8 grey;
    u8 attr;
} ModelFaceFT4;

typedef struct {
    s16 v0, v1, v2, pad;
    u32 rgb0, rgb1, rgb2; // rgb0 has the GPU code
} ModelFaceG3;

typedef struct {
    s16 v0, v1, v2, v3;
    u32 rgb0, rgb1, rgb2, rgb3; // rgb0 has the GPU code
} ModelFaceG4;

typedef union {
    s16* list;
    ModelFaceFT3* ft3;
    ModelFaceFT4* ft4;
    ModelFaceG3* g3;
    ModelFaceG4* g4;
} ModelFacePtr;

typedef union {
    void* next;
    P_TAG* tag;
    POLY_FT3* ft3;
    POLY_FT4* ft4;
    POLY_G3* g3;
    POLY_G4* g4;
} ModelPrimPtr;

#define MODEL_TPAGE_MASK 0x19F

// The casts are the format of the data: the pool follows its size, and the offsets in the faces count bytes.
#define MODEL_POOL(model) ((u8*)((model) + 1))
#define MODEL_VERTEX(pool, offset) ((SVECTOR*)((pool) + (offset)))
#define MODEL_GREY(code, c) (((code) << 24) | ((c) << 16) | ((c) << 8) | (c))

// Adds a model to a list of primitives and returns the end of the buffer. model_prims.c and its variants _lit, _plain
// and _uv define it; an overlay has at most one of them.
void* MagicAddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer);

#endif
