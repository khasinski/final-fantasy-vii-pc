// The puff of smoke of many effects: twelve pictures of 64 x 64 texels, four in a row, made of quads of 32.
// The two empty quads of the last picture are left out, and in PuffAnim also the one of the picture before it.
#ifndef RETAIL_MAGIC_PUFF_ANIM_H
#define RETAIL_MAGIC_PUFF_ANIM_H

#include "effect_data.h"

typedef struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(4) frame0to9[10];
    SPRITE_FRAME_OF(3) frame10;
    SPRITE_FRAME_OF(2) frame11;
} PuffAnim;

typedef struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(4) frame0to10[11];
    SPRITE_FRAME_OF(2) frame11;
} PuffAnimFull;

// The texture has six rows of quads. Its last column and row are a texel smaller.
#define PUFF_QUAD(flags, x, y, column, row, page, palette)                                                             \
    SPRITE_QUAD(flags, x, y, (column) * 32, (row) * 32, page, palette, 32, SPRITE_CELL_TEXELS(32, column), 32,         \
                (row) == 5 ? 31 : 32)
#define PUFF_LEFT(flags, column, row, page, palette)                                                                   \
    PUFF_QUAD(flags, -32, -32, 2 * (column), 2 * (row), page, palette),                                                \
        PUFF_QUAD(flags, -32, 0, 2 * (column), 2 * (row) + 1, page, palette)
#define PUFF_FRAME(flags, column, row, page, palette)                                                                  \
    {0, 4, {                                                                                                           \
        PUFF_QUAD(flags, -32, -32, 2 * (column), 2 * (row), page, palette),                                            \
        PUFF_QUAD(flags, 0, -32, 2 * (column) + 1, 2 * (row), page, palette),                                          \
        PUFF_QUAD(flags, -32, 0, 2 * (column), 2 * (row) + 1, page, palette),                                          \
        PUFF_QUAD(flags, 0, 0, 2 * (column) + 1, 2 * (row) + 1, page, palette),                                        \
    }}
#define PUFF_ROW(flags, row, page, palette)                                                                            \
    PUFF_FRAME(flags, 0, row, page, palette), PUFF_FRAME(flags, 1, row, page, palette),                                \
        PUFF_FRAME(flags, 2, row, page, palette), PUFF_FRAME(flags, 3, row, page, palette)

#define PUFF_ANIM(flags, page, palette)                                                                                \
    {                                                                                                                  \
        SPRITE_ANIM_MARK, 12,                                                                                          \
        {                                                                                                              \
            PUFF_ROW(flags, 0, page, palette), PUFF_ROW(flags, 1, page, palette),                                      \
            PUFF_FRAME(flags, 0, 2, page, palette), PUFF_FRAME(flags, 1, 2, page, palette),                            \
        },                                                                                                             \
        {0, 3, {PUFF_LEFT(flags, 2, 2, page, palette), PUFF_QUAD(flags, 0, 0, 5, 5, page, palette)}},                  \
        {0, 2, {PUFF_LEFT(flags, 3, 2, page, palette)}},                                                               \
    }
#define PUFF_ANIM_FULL(flags, page, palette)                                                                           \
    {                                                                                                                  \
        SPRITE_ANIM_MARK, 12,                                                                                          \
        {                                                                                                              \
            PUFF_ROW(flags, 0, page, palette), PUFF_ROW(flags, 1, page, palette),                                      \
            PUFF_FRAME(flags, 0, 2, page, palette), PUFF_FRAME(flags, 1, 2, page, palette),                            \
            PUFF_FRAME(flags, 2, 2, page, palette),                                                                    \
        },                                                                                                             \
        {0, 2, {PUFF_LEFT(flags, 3, 2, page, palette)}},                                                               \
    }

#endif
