#ifndef MAGIC_DETHPER_H
#define MAGIC_DETHPER_H

#include "model_prims.h"

// One face of a model that flies on its own: away from it in dethper, back to it in seald.
typedef struct {
    SVECTOR unused;
    SVECTOR offset;
    SVECTOR velocity;
} MagicShard;

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otLen;
    void* prim;
    u32 tpage; // in the upper half
    s32 opz;
    s32 pad18;
    s32 otz;
    s32 pad20;
    s32 faces; // looked at so far
    s32 pad28;
    s32 emblem; // whose g_MagicShards
    u8 pad30[0x50];
    VECTOR edges[2];
    VECTOR normal;
    u8 padB0[8];
    SVECTOR vertices[4];
} ShatterWork;

#define SHATTER_WORK ((ShatterWork*)PSX_SCRATCHPAD(0x000))

// Moves a corner to where the shard is: x, y and z of the function are its offset.
#define MOVE_VERTEX(n)                                                                                                 \
    work->vertices[n].vx += x;                                                                                         \
    work->vertices[n].vy += y;                                                                                         \
    work->vertices[n].vz += z;

#define EMBLEM_FACES 24
MagicShard g_MagicShards[6591][EMBLEM_FACES]; // for each emblem

#define CORNER_COUNT 4
extern s16 g_MagicCornerFrames[CORNER_COUNT];

void MagicBreakModel(ShatterWork* work);
void* MagicAddShards(ShatterWork* work, s32 frame);

#endif
