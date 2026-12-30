#ifndef MAGIC_DEBARIA_H
#define MAGIC_DEBARIA_H

#include "shards.h"

#define SHARD_FRAMES 18

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otLen;
    POLY_G3* prim;
    u32 tpage; // in the upper half; not read
    s32 opz;
    s32 pad18;
    s32 otz;
    s32 pad20;
    s32 faces; // looked at so far
    s32 pad28;
    s32 barrier;
    MATRIX view;
    MATRIX local;
    VECTOR scale;
    u8 pad80[0x18];
    SVECTOR vertices[3];
    u8 padB0[8];
    SVECTOR middle; // of the shard
} ShardWork;

#define SHARD_WORK ((ShardWork*)PSX_SCRATCHPAD(0x000))

MagicShard g_MagicShards[6591][64];

void MagicRotMatrix(SVECTOR* angle, MATRIX* matrix, VECTOR* scale);
void MagicBreakBarrier(ShardWork* work);
void* MagicAddBarrier(ShardWork* work, s32 frame);

#endif
