// Included by reito_sort.c and nadare.c.
#include "model_prims.h"

// Sorts the shards by height, the lowest first: they fall in this order.
void MagicSortShards(void) {
    MagicShardPtr faces;
    SVECTOR* vertex;
    u8* vertices;
    s16 lowest;
    s16 shard;
    s16 y;
    s16 i;
    s16 j;

    for (i = 0; i < SHARD_COUNT; i++) {
        g_MagicShardFalls[i] = 0;
        g_MagicShardOffsets[i].vx = g_MagicShardOffsets[i].vy = g_MagicShardOffsets[i].vz = 0;
    }
    for (i = 0; i < SHARD_COUNT; i++) {
        vertices = (u8*)g_MagicIceVertices;
        faces.bytes = vertices + g_MagicIceSize;
        faces.count++;
        lowest = -0x8000;
        for (j = 0; j < SHARD_COUNT; j++) {
            if (g_MagicShardFalls[j] == 0) {
                vertex = MODEL_VERTEX(vertices, faces.face[j].v0);
                y = vertex->vy;
                if (y > lowest) {
                    lowest = y;
                    shard = j;
                }
            }
        }
        g_MagicShardOrder[i] = shard;
        g_MagicShardFalls[shard] = 1;
    }
    for (i = 0; i < SHARD_COUNT; i++) {
        g_MagicShardFalls[i] = 0;
    }
}
