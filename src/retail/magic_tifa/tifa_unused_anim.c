//! PSYQ=3.3 CC1=2.6.3
// An animation of the effect tifa which nothing uses: a SpriteAnim that was included as an array of words
// instead of bytes, so every byte of it takes four.
#include "../magic/effect_data.h"

#define WIDE(byte) (byte) & 0xFF
#define WIDE_16(half) WIDE(half), WIDE((half) >> 8)
#define WIDE_32(word) WIDE_16(word), WIDE_16((word) >> 16)
#define WIDE_FLAGS(column, texelHeight)                                                                                \
    (SPRITE_TRANS | ((column) == 3 || (texelHeight) != 64 ? SPRITE_TEXEL_SIZE : 0))
// A frame with one SPRITE_CELL of 64 texels
#define WIDE_CELL_64(column, row, texelHeight)                                                                         \
    WIDE_16(0), WIDE_16(1), WIDE_32(WIDE_FLAGS(column, texelHeight)), WIDE_16(-32), WIDE_16(-32),                      \
        WIDE_16((column) * 64), WIDE_16((row) * 64), WIDE_16(PAGE(1, 960, 0)), WIDE_16(PALETTE(0)),         \
        WIDE(64), WIDE(SPRITE_CELL_TEXELS(64, column)), WIDE(64), WIDE(texelHeight)

s32 g_TifaUnusedWideAnim[] = {
    WIDE_32(SPRITE_ANIM_MARK), WIDE_32(8),
    WIDE_CELL_64(0, 0, 64), WIDE_CELL_64(1, 0, 64), WIDE_CELL_64(2, 0, 64), WIDE_CELL_64(3, 0, 64),
    WIDE_CELL_64(0, 1, 63), WIDE_CELL_64(1, 1, 63), WIDE_CELL_64(2, 1, 63), WIDE_CELL_64(3, 1, 63),
};
