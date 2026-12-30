//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_stream.h"
#include "world_terrain.h"

#define NUM_LOADED_BLOCKS 4

// Loads the four blocks around the player. Parts of the map change with the progress of the story
void WorldLoadFirstBlocks(void) {
    VECTOR position;
    s32 x;
    s32 z;
    s32 map;
    s32 quarter;
    s32 i;
    s32 j;

    WorldGetPosFromPcEntity(&position);
    x = (position.vx - BLOCK_SIZE / 2) >> BLOCK_SHIFT;
    z = (position.vz - BLOCK_SIZE / 2) >> BLOCK_SHIFT;
    map = WorldGetMapId();
    if (map == WORLD_MAP_UNDERWATER) {
        x -= 3;
        z -= 2;
    }
    if (x < 0) {
        x += g_WorldMapColumns[map];
    }
    if (z < 0) {
        z += g_WorldMapRows[map];
    }
    quarter = g_WorldMapColumns[map] * z + x;
    if (map == WORLD_MAP_OVERWORLD) {
        if (g_WorldProgress > 0 && x >= 4 && x < 6 && z >= 4 && z < 6) {
            quarter = (z - 4) * 2 + (x - 4) + 63;
        }
        if (g_WorldProgress > 1 && x >= 4 && x < 7 && z >= 3 && z < 5) {
            quarter = (z - 3) * 3 + (x - 4) + 67;
        }
        if (g_WorldProgress > 2 && x >= 5 && x < 7 && z >= 5) {
            quarter = (z - 5) * 2 + (x - 5) + 73;
        }
        if (g_WorldProgress > 3 && x >= 1 && x < 4 && z >= 4 && z < 6) {
            quarter = (z - 4) * 3 + (x - 1) + 77;
        }
    }
    SystemLoadFileBySector(g_WorldMapQuarters[map * 2 + FILE_SECTOR] + quarter * (NUM_LOADED_BLOCKS * BLOCK_SECTORS),
                           NUM_LOADED_BLOCKS * BLOCK_BYTES, (u32*)g_WorldBlockData, NULL);
    while (SystemCdromReadChain()) {
    }
    g_WorldFreeBlocks = &g_WorldBlocks[NUM_LOADED_BLOCKS];
    g_WorldLoadedBlocks = g_WorldBlocks;
    g_WorldBlocks[NUM_LOADED_BLOCKS - 1].next = NULL;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            g_WorldBlocks[i * 2 + j].id =
                map == WORLD_MAP_UNDERWATER ? ((z + i) % 4 + 2) * BLOCK_COLUMNS + (x + j) % 3 + 3
                : map == WORLD_MAP_SNOW     ? ((z + i) & 1) * BLOCK_COLUMNS + ((x + j) & 1)
                                            : (z + i) % BLOCK_ROWS * BLOCK_COLUMNS + (x + j) % BLOCK_COLUMNS;
        }
    }
}
