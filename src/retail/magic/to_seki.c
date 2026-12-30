//! PSYQ=3.3 CC1=2.6.3
#include "to_seki.h"

SVECTOR g_MagicShardVelocities[SHARD_COUNT];

// The shards fly in all directions.
void MagicInitShards(void) {
    MATRIX rotation;
    SVECTOR angles;
    SVECTOR forward;
    s16 i;

    for (i = 0; i < SHARD_COUNT; i++) {
        g_MagicShardOffsets[i].vx = g_MagicShardOffsets[i].vy = g_MagicShardOffsets[i].vz = 0;
        forward.vx = 0;
        forward.vy = 0;
        forward.vz = 600;
        angles.vx = rand();
        angles.vy = rand();
        angles.vz = 0;
        RotMatrixYXZ(&angles, &rotation);
        ApplyMatrixSV(&rotation, &forward, &g_MagicShardVelocities[i]);
    }
}

void MagicMoveShards(void) {
    s16 i;

    for (i = 0; i < SHARD_COUNT; i++) {
        g_MagicShardOffsets[i].vx += g_MagicShardVelocities[i].vx;
        g_MagicShardOffsets[i].vy += g_MagicShardVelocities[i].vy;
        g_MagicShardOffsets[i].vz += g_MagicShardVelocities[i].vz;
    }
}
