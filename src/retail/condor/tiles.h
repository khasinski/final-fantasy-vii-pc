#ifndef CONDOR_TILES_H
#define CONDOR_TILES_H

#include "condor.h"

// Gives all the tiles of the map one line of colors and one light.
static inline void CondorSetMapTiles(u16 clutY, u8 light) {
    CondorBuffer* buf;
    SPRT_16* tile;
    u16 clut;
    s32 y;
    s32 x;

    buf = g_CondorDrawBuf;
    clut = GetClut(0, clutY);
    tile = buf->tiles;
    for (y = 0; y < CONDOR_TILE_ROWS; y++) {
        for (x = 0; x < CONDOR_TILES_IN_ROW; x++) {
            tile->clut = clut;
            tile->r0 = tile->g0 = tile->b0 = light;
            tile++;
        }
    }
}

// Draws three frames with these tiles, so that both buffers have them and the screen shows them.
static inline void CondorShowMapTiles(u16 clutY, u8 light) {
    CondorSetMapTiles(clutY, light);
    CondorSwapFrame();
    CondorDrawScene();
    CondorSetMapTiles(clutY, light);
    CondorSwapFrame();
    CondorDrawScene();
    CondorSetMapTiles(clutY, light);
    CondorSwapFrame();
    CondorDrawScene();
}

#endif
