//! PSYQ=3.3 CC1=2.6.3
#include "hyper.h"

SVECTOR g_MagicShardVelocities[SHARD_COUNT];

void MagicInitShards(void) {
    s16 radius;
    s16 angle;
    s16 i;

    for (i = 0; i < SHARD_COUNT; i++) {
        radius = rand() % 200;
        angle = rand() % 0x1000;
        g_MagicShardOffsets[i].vx = g_MagicShardOffsets[i].vy = g_MagicShardOffsets[i].vz = 0;
        g_MagicShardVelocities[i].vx = (rcos(angle) * radius) >> 12;
        g_MagicShardVelocities[i].vz = (rsin(angle) * radius) >> 12;
        g_MagicShardVelocities[i].vy = -rand() % 100 - 100;
    }
}

#include "shards_move.c"
