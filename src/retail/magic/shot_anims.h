// The shot of koudan1 and koudan2: the star, its ring and glow, and the parts of the lens flare, one picture each.
// SHOT_TEXELS(size, n): the texels that a side of cell n shows
#ifndef RETAIL_MAGIC_SHOT_ANIMS_H
#define RETAIL_MAGIC_SHOT_ANIMS_H

#include "effect_data.h"

#define SHOT_CELL(size, column, row, page, palette)                                                                    \
    SPRITE_FRAME(SPRITE_TRANS, -(size) / 2, -(size) / 2, (column) * (size), (row) * (size), page, palette, size,       \
                 SHOT_TEXELS(size, column), size, SHOT_TEXELS(size, row))
// A quarter of a picture of 224 x 224 texels
#define SHOT_QUARTER(flags, x, y, u, v, palette)                                                                       \
    SPRITE_QUAD((flags) | SPRITE_TRANS, x, y, u, v, PAGE(1, 832, 0), palette, 112, SHOT_TEXELS(112, 0), 112,           \
                SHOT_TEXELS(112, 0))

SPRITE_ANIM(1) g_MagicShotHead = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 0, 0, PAGE(1, 768, 0), PALETTE(0))},
};

SPRITE_ANIM(1) g_MagicShotStar = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 0, 0, PAGE(1, 960, 0), PALETTE(13))},
};

SPRITE_ANIM(1) g_MagicShotRing = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(128, 0, 0, PAGE(1, 832, 0), PALETTE(10))},
};

SPRITE_ANIM_OF(1, 4) g_MagicShotGlow = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SHOT_QUARTER(0, -112, -112, 136, 8, PALETTE(12)),
            SHOT_QUARTER(SPRITE_FLIP_U, 0, -112, 136, 8, PALETTE(12)),
            SHOT_QUARTER(SPRITE_FLIP_U | SPRITE_FLIP_V, 0, 0, 136, 8, PALETTE(12)),
            SHOT_QUARTER(SPRITE_FLIP_V, -112, 0, 136, 8, PALETTE(12)),
        }},
    },
};

SPRITE_ANIM(1) g_MagicShotFlare0 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 1, 0, PAGE(1, 768, 0), PALETTE(1))},
};

SPRITE_ANIM(1) g_MagicShotFlare1 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 2, 0, PAGE(1, 768, 0), PALETTE(2))},
};

SPRITE_ANIM(1) g_MagicShotFlare2 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 3, 0, PAGE(1, 768, 0), PALETTE(3))},
};

SPRITE_ANIM(1) g_MagicShotFlare3 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(32, 0, 2, PAGE(1, 768, 0), PALETTE(4))},
};

SPRITE_ANIM(1) g_MagicShotFlare4 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(32, 1, 2, PAGE(1, 768, 0), PALETTE(5))},
};

SPRITE_ANIM(1) g_MagicShotFlare5 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(128, 0, 1, PAGE(1, 768, 0), PALETTE(6))},
};

SPRITE_ANIM(1) g_MagicShotFlare6 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 1, 1, PAGE(1, 768, 0), PALETTE(7))},
};

SPRITE_ANIM(1) g_MagicShotFlare7 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(64, 2, 1, PAGE(1, 768, 0), PALETTE(8))},
};

SPRITE_ANIM(1) g_MagicShotFlare8 = {
    SPRITE_ANIM_MARK, 1, {SHOT_CELL(128, 1, 1, PAGE(1, 768, 0), PALETTE(9))},
};

SPRITE_ANIM_OF(1, 4) g_MagicShotFlare9 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SHOT_QUARTER(0, -112, -112, 0, 128, PALETTE(11)),
            SHOT_QUARTER(SPRITE_FLIP_U, 0, -112, 0, 128, PALETTE(11)),
            SHOT_QUARTER(SPRITE_FLIP_V, -112, 0, 0, 128, PALETTE(11)),
            SHOT_QUARTER(SPRITE_FLIP_U | SPRITE_FLIP_V, 0, 0, 0, 128, PALETTE(11)),
        }},
    },
};

#endif
