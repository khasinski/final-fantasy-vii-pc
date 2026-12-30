#ifndef RETAIL_SNOW_TMD_H
#define RETAIL_SNOW_TMD_H

#include <common.h>
#include <libgte.h>
#include <libgpu.h>

#define SNOW_TMD_VERTICES 84

// The models of the module.
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
#define SNOW_MODEL_BUFFER PSX_RAM(0x80178000)
#else
#define SNOW_MODEL_BUFFER PSX_RAM(0x80180000)
#endif

// In the file an offset from the table of objects, a word for HostPtr after SnowRelocateTmd.
typedef u32 SnowTmdLink;

typedef struct {
    /* 0x00 */ SnowTmdLink verts;
    /* 0x04 */ s32 nVerts;
    /* 0x08 */ SnowTmdLink norms;
    /* 0x0C */ s32 nNorms;
    /* 0x10 */ SnowTmdLink prims;
    /* 0x14 */ s32 nPrims;
    /* 0x18 */ s32 scale;
} SnowTmdObj;

typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ u32 flags;
    /* 0x08 */ s32 count;
    /* 0x0C */ SnowTmdObj objs[1];
} SnowTmdHeader;

// Work area in the scratchpad while the models are drawn.
typedef struct {
    /* 0x000 */ SnowTmdHeader* tmdData;
    /* 0x004 */ s32 objIdx;
    /* 0x008 */ OT_TYPE* ot;
    /* 0x00C */ u32 drawMode;
    /* 0x010 */ u32 flags; // after the way of drawing: how much white, the CLUT and bits of the code, or how to mix
    /* 0x014 */ u32 xy[SNOW_TMD_VERTICES];
    /* 0x164 */ u32 z[SNOW_TMD_VERTICES];
    /* 0x2B4 */ u8 pad2B4[8];
    /* 0x2BC */ s32 otz; // before that the facing of the triangle
    /* 0x2C0 */ u8 pad2C0[0xC];
    /* 0x2CC */ void* prim;
} SnowTmdCtx;

// How a model is drawn.
enum {
    SNOW_DRAW_G3,
    SNOW_DRAW_G3_GLOW, // mixed with white, as much as the flags say
    SNOW_DRAW_FT3,
    SNOW_DRAW_G3_SEMI_TRANS
};

// Which part of the matrix of a waiting model the GTE gets.
enum {
    SNOW_XFORM_FULL,
    SNOW_XFORM_MOVE, // only the translation
    SNOW_XFORM_KEEP  // nothing, the model is where the last one was
};

// A model waiting to be drawn.
typedef struct {
    /* 0x00 */ MATRIX mat;
    /* 0x20 */ s16 xformMode; // SNOW_XFORM_*
    /* 0x22 */ s16 objIdx;
    /* 0x24 */ u32 drawMode; // SNOW_DRAW_*
    /* 0x28 */ u32 flags;
} SnowTmdQueueItem;

SnowTmdQueueItem g_SnowTmdQueue[128];
s16 g_SnowTmdQueueCount;

void* SnowDrawTmdQueue(SnowTmdHeader* tmdData, OT_TYPE* ot, void* primBuf);

void SnowRelocateTmd(SnowTmdHeader* model);

#endif
