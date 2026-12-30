#ifndef MAGIC_SPRITE_TILE_H
#define MAGIC_SPRITE_TILE_H

#include "effect.h"

// A sprite on the screen and its texture page.
typedef struct {
    s16 x;
    s16 y;
    u8 u;
    u8 pad05;
    u8 v;
    u8 pad07;
    s32 wh;        // TILE_SIZE()
    CVECTOR color; // cd: the command, PRIM_SPRT
    u16 tpage;
    u16 clut;
} MagicTileDesc;

#define TILE_SIZE(w, h) ((h) << 16 | (w))

void* MagicAddSpriteTile(MagicTileDesc* desc, OT_TYPE* ot, SPRT* prim);

#endif
