// Arcs of lightning: twelve pictures of 128 x 128 texels on three pages. cell: SPRITE_CELL or SPRITE_PLAIN_CELL
#ifndef RETAIL_MAGIC_LIGHTNING_ANIM_H
#define RETAIL_MAGIC_LIGHTNING_ANIM_H

#include "effect_data.h"

#define LIGHTNING_PAGE(cell, x)                                                                                        \
    cell(128, SPRITE_TRANS, 0, 0, PAGE(1, x, 0), getClut(128, 482)),                                                   \
        cell(128, SPRITE_TRANS, 1, 0, PAGE(1, x, 0), getClut(128, 482)),                                               \
        cell(128, SPRITE_TRANS, 0, 1, PAGE(1, x, 0), getClut(128, 482)),                                               \
        cell(128, SPRITE_TRANS, 1, 1, PAGE(1, x, 0), getClut(128, 482))
#define LIGHTNING_ANIM(cell)                                                                                           \
    {                                                                                                                  \
        SPRITE_ANIM_MARK, 12, {LIGHTNING_PAGE(cell, 768), LIGHTNING_PAGE(cell, 832), LIGHTNING_PAGE(cell, 896)},       \
    }

#endif
