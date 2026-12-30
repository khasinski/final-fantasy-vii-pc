#ifndef MAGIC_LV4JIBAK_H
#define MAGIC_LV4JIBAK_H

#include "effect.h"

// A dark fuse fades in on the ground between the caster and each target. It burns down from the caster's end and goes
// off in puffs of smoke at the target.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // of the target; of a puff: its size
    s16 size;   // of the puffs
    s16 fuse;   // in g_MagicFuses
    s16 timer;  // the frame at which the state ends
    s16 state;
    s16 target;
    s16 pad18[4];
} HOST_SLOT MagicFuseEffect;

typedef struct {
    SVECTOR pos;
    VECTOR axis; // turns the cross-section to face along the fuse
    s32 angle;
} FuseNode;

typedef struct {
    s32 pad0;
    s32 count;
    s32 first; // the first node that is still there
    s32 padC[2];
    VECTOR direction;
    VECTOR side;
    s32 pad34[2];
    FuseNode nodes[48];
} MagicFuse;

// Shared by all the functions, in the scratchpad.
typedef struct {
    s32 pad0;
    s32 p;
    s32 otz;
    s32 flag;
    SVECTOR points[6];
    s32 corners[4]; // on the screen
    s32 lastCorners[4];
    s32 lastOtz; // while a fuse is laid out: the length of a piece
    s32 amplitude;
    s32 phase;
    s32 pad6C[3];
    s32 phaseStep;
    s32 pad7C;
    MATRIX local;
    MATRIX screen;
    VECTOR vectors[4];
} FuseWork;

#define FUSE_WORK ((FuseWork*)PSX_SCRATCHPAD(0x000))
#define FUSE_HALF_WIDTH 26

enum { FUSE_FADE_IN, FUSE_HOLD, FUSE_BURN, FUSE_BLAST, FUSE_WAIT, FUSE_HIT, FUSE_END };

extern MagicFuseEffect g_BattleEffectSlots[];
MagicFuse g_MagicFuses[140];

void MagicUpdateFuse(void);

#endif
