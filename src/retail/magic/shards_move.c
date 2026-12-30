// Included by the effects whose models fall apart: they define SHARD_COUNT and declare the arrays.

// The shards fly up, fall and bounce at the height they started from.
void MagicMoveShards(void) {
    s16 i;

    for (i = 0; i < SHARD_COUNT; i++) {
        g_MagicShardOffsets[i].vx += g_MagicShardVelocities[i].vx;
        g_MagicShardOffsets[i].vy += g_MagicShardVelocities[i].vy;
        g_MagicShardOffsets[i].vz += g_MagicShardVelocities[i].vz;
        g_MagicShardVelocities[i].vy += 20;
        if (g_MagicShardOffsets[i].vy > 0) {
            g_MagicShardOffsets[i].vy = 0;
            g_MagicShardVelocities[i].vy = -g_MagicShardVelocities[i].vy;
        }
    }
}
