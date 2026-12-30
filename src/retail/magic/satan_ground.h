#ifndef MAGIC_SATAN_GROUND_H
#define MAGIC_SATAN_GROUND_H

#include "effect.h"
#include "shards.h"

// The piece of ground that rises under the targets as a face and breaks up.
#define SHARD_FADE_START 4
#define SHARD_LIFE 12

#define GROUND_BOTH_SIDES 1
#define GROUND_FADE_TO_GREY 2 // from work->grey to the grey of the face, else from that of the face to the far colour

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot; // for MagicBreakGround the vertices to break the model at
    s32 otLen;  // as a power of 2
    void* prim;
    s32 flags; // GROUND_*; while the ground is looked for: g_MagicSceneFlipped
    u32 tpage; // in the upper half
    s32 opz;
    s32 pad1C;
    s32 otz;
    s32 flag;
    s32 grey;
    s32 faces; // looked at so far
    MATRIX view;
    MATRIX matrix; // of the shard
    SVECTOR vertices[4];
    SVECTOR middle;
    SVECTOR point;  // that the ground is looked for under
    SVECTOR corner; // of the face that was found
    VECTOR normal;
    VECTOR edges[2];
    s32 found;   // faces, each higher than the one before
    s32 squares; // with faces, that were looked at
} GroundWork;

#define GROUND_WORK ((GroundWork*)PSX_SCRATCHPAD(0x000))

MagicShard g_MagicShards[6591];
#define SHARD g_MagicShards[faces] // of the face that a loop is at
MATRIX g_MagicGroundMatrix; // at the centre of the targets, turned with the caster

void* MagicAddGround(GroundWork* work, s32 depth);
void MagicBreakGround(GroundWork* work);
void* MagicAddShards(GroundWork* work, s32 frame);
void MagicSortGround(GroundWork* work);
void MagicFindGround(GroundWork* work, SVECTOR* pos);

#endif
