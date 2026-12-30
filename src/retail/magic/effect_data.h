#ifndef RETAIL_MAGIC_EFFECT_DATA_H
#define RETAIL_MAGIC_EFFECT_DATA_H

// What the data files of the effects (src/retail/magic_<name>/) have in common: animations for BattleSpriteAnimAdd,
// which are SpriteAnim with the real number of frames and quads.
#include "effect.h"

// getTPage() asks for the graphics chip at run time, so it cannot stand in data.
#define TPAGE(depth, blend, x, y) ((depth) << 7 | (blend) << 5 | (y) >> 4 | (x) >> 6)
// A page of 16 colour textures. A file whose animations all use the same one calls it TEXTURE_PAGE.
#define PAGE(blend, x, y) TPAGE(0, blend, x, y)

// The palettes of an effect lie below each other in the video memory. A file whose first one is not in line 480
// defines PALETTE_ROW before it includes this header.
#ifndef PALETTE_ROW
#define PALETTE_ROW 480
#endif
#define PALETTE(row) getClut(128, PALETTE_ROW + (row))

// The same for textures of 256 colours, whose palettes lie elsewhere
#ifndef PALETTE_256_ROW
#define PALETTE_256_ROW 255
#endif
#define PAGE_256(blend, x, y) TPAGE(1, blend, x, y)
#define PALETTE_256(row) getClut(768, PALETTE_256_ROW + (row))

// The rotation of a MATRIX that turns nothing
#define IDENTITY_ROTATION {{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}

#define SPRITE_ANIM_MARK 0x2023 // in front of every animation, not read

// Colour codes of a SpriteRenderDesc, POLY_FT4
#define SPRITE_POLY PRIM_POLY_FT4
#define SPRITE_POLY_TRANS (PRIM_POLY_FT4 | PRIM_TRANS)

enum SpriteQuadFlags {
    SPRITE_FLIP_U = 0x1,
    SPRITE_FLIP_V = 0x2,
    SPRITE_TRANS = 0x100,      // translucent, whatever the descriptor says
    SPRITE_TEXEL_SIZE = 0x200, // the part of the texture has its own size, else that of the quad
};
#define SPRITE_PALETTE(n) ((n) << 2) // left by the tool that made the animations, not read

#define SPRITE_QUAD(flags, x, y, u, v, page, palette, w, uw, h, vh)                                                    \
    {(flags) | ((uw) != (w) || (vh) != (h) ? SPRITE_TEXEL_SIZE : 0), x, y, u, v, page, palette, w, uw, h, vh}
// The older animations leave the size in the texture 0 when it is that of the quad.
#define SPRITE_PLAIN_QUAD(flags, x, y, u, v, page, palette, w, h) {flags, x, y, u, v, page, palette, w, 0, h, 0}
#define SPRITE_FRAME(flags, x, y, u, v, page, palette, w, uw, h, vh)                                                   \
    {0, 1, {SPRITE_QUAD(flags, x, y, u, v, page, palette, w, uw, h, vh)}}
#define SPRITE_PLAIN_FRAME(flags, x, y, u, v, page, palette, w, h)                                                     \
    {0, 1, {SPRITE_PLAIN_QUAD(flags, x, y, u, v, page, palette, w, h)}}

// Most animations are square cells of a page with 256 x 256 texels, whose last column and row are a texel smaller.
#define SPRITE_CELL_TEXELS(size, n) (((n) + 1) * (size) == 256 ? (size) - 1 : (size))
#define SPRITE_CELL(size, flags, column, row, page, palette)                                                           \
    SPRITE_FRAME(flags, -(size) / 2, -(size) / 2, (column) * (size), (row) * (size), page, palette, size,              \
                 SPRITE_CELL_TEXELS(size, column), size, SPRITE_CELL_TEXELS(size, row))
#define SPRITE_PLAIN_CELL(size, flags, column, row, page, palette)                                                     \
    SPRITE_PLAIN_FRAME(flags, -(size) / 2, -(size) / 2, (column) * (size), (row) * (size), page, palette,              \
                       SPRITE_CELL_TEXELS(size, column), SPRITE_CELL_TEXELS(size, row))
// The four cells of 64 or eight cells of 32 texels in a row
#define SPRITE_ROW_64(flags, row, page, palette)                                                                       \
    SPRITE_CELL(64, flags, 0, row, page, palette), SPRITE_CELL(64, flags, 1, row, page, palette),                      \
        SPRITE_CELL(64, flags, 2, row, page, palette), SPRITE_CELL(64, flags, 3, row, page, palette)
#define SPRITE_PLAIN_ROW_64(flags, row, page, palette)                                                                 \
    SPRITE_PLAIN_CELL(64, flags, 0, row, page, palette), SPRITE_PLAIN_CELL(64, flags, 1, row, page, palette),          \
        SPRITE_PLAIN_CELL(64, flags, 2, row, page, palette), SPRITE_PLAIN_CELL(64, flags, 3, row, page, palette)
#define SPRITE_ROW_32(flags, row, page, palette)                                                                       \
    SPRITE_CELL(32, flags, 0, row, page, palette), SPRITE_CELL(32, flags, 1, row, page, palette),                      \
        SPRITE_CELL(32, flags, 2, row, page, palette), SPRITE_CELL(32, flags, 3, row, page, palette),                  \
        SPRITE_CELL(32, flags, 4, row, page, palette), SPRITE_CELL(32, flags, 5, row, page, palette),                  \
        SPRITE_CELL(32, flags, 6, row, page, palette), SPRITE_CELL(32, flags, 7, row, page, palette)
// Eight cells of 32 texels in a row that shows a texel less at the bottom, although it is not the last of the page
#define SPRITE_LOW_CELL_32(flags, column, y, page, palette)                                                            \
    SPRITE_FRAME(flags, -16, -16, (column) * 32, y, page, palette, 32, SPRITE_CELL_TEXELS(32, column), 32, 31)
#define SPRITE_LOW_ROW_32(flags, y, page, palette)                                                                     \
    SPRITE_LOW_CELL_32(flags, 0, y, page, palette), SPRITE_LOW_CELL_32(flags, 1, y, page, palette),                    \
        SPRITE_LOW_CELL_32(flags, 2, y, page, palette), SPRITE_LOW_CELL_32(flags, 3, y, page, palette),                \
        SPRITE_LOW_CELL_32(flags, 4, y, page, palette), SPRITE_LOW_CELL_32(flags, 5, y, page, palette),                \
        SPRITE_LOW_CELL_32(flags, 6, y, page, palette), SPRITE_LOW_CELL_32(flags, 7, y, page, palette)
// Four cells of 32 texels in a row, from a column on
#define SPRITE_HALF_ROW_32(flags, column, row, page, palette)                                                          \
    SPRITE_CELL(32, flags, column, row, page, palette), SPRITE_CELL(32, flags, (column) + 1, row, page, palette),      \
        SPRITE_CELL(32, flags, (column) + 2, row, page, palette),                                                      \
        SPRITE_CELL(32, flags, (column) + 3, row, page, palette)

#define SPRITE_FRAME_OF(quadTotal)                                                                                     \
    struct {                                                                                                           \
        s16 pad;                                                                                                       \
        s16 quadCount;                                                                                                 \
        SpriteQuad quads[quadTotal];                                                                                   \
    }
#define SPRITE_ANIM_OF(frameTotal, quadTotal)                                                                          \
    struct {                                                                                                           \
        s32 mark;                                                                                                      \
        s32 frameCount;                                                                                                \
        SPRITE_FRAME_OF(quadTotal) frames[frameTotal];                                                                 \
    }
#define SPRITE_ANIM(frameTotal) SPRITE_ANIM_OF(frameTotal, 1)

typedef struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(1) frame0;
    SPRITE_FRAME_OF(4) frame1to3[3];
    SPRITE_FRAME_OF(6) frame4;
    SPRITE_FRAME_OF(10) frame5;
} SparkAnim6;

#endif
