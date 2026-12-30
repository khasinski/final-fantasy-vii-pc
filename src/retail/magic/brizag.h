#ifndef MAGIC_BRIZAG_H
#define MAGIC_BRIZAG_H

#include "effect.h"
#include "ice_effect.h"

typedef struct {
    u16 vertices[3];
    u16 pad;
    CVECTOR colors[3];
} MagicIceFace;

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otLen;
    void* prim;
    s32 tpage; // in the upper half; not read, no face has a texture
    s32 opz;   // while preparing the faces: how late they come loose
    s32 lag;   // makes the loose faces rise faster
    s32 otz;
    s32 pad20;
    s32 shard; // index of the next face
    s32 age;   // from which on a loose face fades
    MATRIX view;
    MATRIX matrix;
    VECTOR scale;
    VECTOR edges[2];
    VECTOR normal;
    SVECTOR pos;
    SVECTOR vertices[4];
    SVECTOR center;
} MagicIceWork;

#define ICE_WORK ((MagicIceWork*)PSX_SCRATCHPAD(0x000))

// A face that comes loose, turns and rises.
typedef struct {
    SVECTOR center; // pad: it comes loose after this frame
    s16 angles[3];
    s16 age;
    s16 spinX;
    s16 height;
    s16 spinZ;
    s16 rise; // for each frame, negative
} MagicRisingShard;

// A face that flies off along its normal.
typedef struct {
    s16 offset[3];
    s16 pad6;
    s16 velocity[3];
    s16 padE;
    s16 drag[3];
    s16 pad16;
} MagicBurstShard;

// The pieces of the ice rise or burst, never both at once.
typedef union {
    MagicRisingShard rising;
    MagicBurstShard burst;
} MagicShard;

extern s32 g_MagicIce[];
MagicShard g_MagicShards[6591];
s32 g_MagicTargets;
SVECTOR g_MagicCenter;

void MagicInitRising(MagicIceWork* work);
void MagicInitBurst(MagicIceWork* work);
void* MagicAddRising(MagicIceWork* work, s32 frame);
void* MagicAddBurst(MagicIceWork* work, s32 frame);
void MagicSpawnSpikes(void);
void MagicDrawArc(void);
void MagicDrawRisingIce(void);
void MagicDrawBurstingIce(void);

#endif
