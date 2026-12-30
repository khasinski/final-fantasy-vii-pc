#ifndef MAGIC_SEKIKA_H
#define MAGIC_SEKIKA_H

#include "model_prims_scatter.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place; of a beam and its sparks: the yaw in vy, which nothing uses
    s16 scale;        // of a beam; a puff sets it, but does not use it
    s16 angle;
    s16 radius; // of a beam: its length
    s16 type;   // of a beam: its index; of the spark at its end: which animation runs; of a puff: its colour
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicStoneEffect;

#define SHARD_COUNT 128 // more than needed: the rock has 80 faces
#define BREAK_FRAME 30  // of the rock

extern MagicStoneEffect g_BattleEffectSlots[];

void MagicDrawOrbitSpark(void);
void MagicDrawDust(void);
void MagicInitShards(void);
void MagicMoveShards(void);
void MagicUpdatePath(void);
void MagicDrawPuff(void);
void MagicDrawRock(void);
void MagicUpdateSparks(void);
s32 MagicDrawSight(void);

#endif
