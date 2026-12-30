#ifndef MAGIC_TO_SEKI_H
#define MAGIC_TO_SEKI_H

#include "model_prims_scatter.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place
    s16 pad14[4];
    s16 target;
    s16 caster; // never read
} HOST_SLOT MagicStoneEffect;

#define SHARD_COUNT 20
#define FLIGHT_FRAMES 20
#define STONE_FRAMES 28
#define PATH_FRAMES 30

extern MagicStoneEffect g_BattleEffectSlots[];
SVECTOR g_MagicShardOffsets[SHARD_COUNT];

void MagicInitShards(void);
void MagicMoveShards(void);

#endif
