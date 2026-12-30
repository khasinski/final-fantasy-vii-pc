#ifndef MAGIC_QUEIR_H
#define MAGIC_QUEIR_H

#include "effect.h"
#include "shards.h"

// The hollow in the ground under the targets, which breaks up if there are several.
#define GROUND_RADIUS 1900 // of the model, about
#define SHARD_FADE_START 7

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
    MATRIX view;
    MATRIX matrix; // of the shard
    u8 pad68[0x10];
    VECTOR offset;
    SVECTOR pos; // of the ground
    SVECTOR vertices[4];
    SVECTOR middle;
} GroundWork;

#define GROUND_WORK ((GroundWork*)PSX_SCRATCHPAD(0x000))

MagicShard g_MagicShards[6591];

void MagicBreakGround(GroundWork* work);
void* MagicAddShards(GroundWork* work, s32 frame);
void MagicDrawDust(void);

#endif
