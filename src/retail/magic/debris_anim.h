// Twenty pieces of debris: four cells of 32 texels and, below them, two rows of eight cells of 16.
#ifndef RETAIL_MAGIC_DEBRIS_ANIM_H
#define RETAIL_MAGIC_DEBRIS_ANIM_H

#include "effect_data.h"

#define DEBRIS_ROW(flags, column, row, page, palette)                                                                  \
    SPRITE_CELL(16, flags, column, row, page, palette),                                                                \
        SPRITE_CELL(16, flags, (column) + 1, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 2, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 3, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 4, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 5, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 6, row, page, palette),                                                      \
        SPRITE_CELL(16, flags, (column) + 7, row, page, palette)
// column, row: the place of the first piece, in cells of 32
#define DEBRIS_ANIM(flags, column, row, page, palette)                                                                 \
    {                                                                                                                  \
        SPRITE_ANIM_MARK, 20, {                                                                                        \
            SPRITE_CELL(32, flags, column, row, page, palette),                                                        \
            SPRITE_CELL(32, flags, (column) + 1, row, page, palette),                                                  \
            SPRITE_CELL(32, flags, (column) + 2, row, page, palette),                                                  \
            SPRITE_CELL(32, flags, (column) + 3, row, page, palette),                                                  \
            DEBRIS_ROW(flags, 2 * (column), 2 * (row) + 2, page, palette),                                             \
            DEBRIS_ROW(flags, 2 * (column), 2 * (row) + 3, page, palette),                                             \
        },                                                                                                             \
    }

#endif
