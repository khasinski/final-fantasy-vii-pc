//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect knights.
#include "../magic/effect_data.h"

#define PALETTE_112(row) getClut(112, 481 + (row))

SPRITE_ANIM(16) g_MagicSparkleFrames = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_CELL(64, 0, 3, 3, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_ROW_64(0, 0, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_ROW_64(0, 1, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_ROW_64(0, 2, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_CELL(64, 0, 0, 3, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_CELL(64, 0, 1, 3, PAGE(1, 768, 256), PALETTE_112(0)),
        SPRITE_CELL(64, 0, 2, 3, PAGE(1, 768, 256), PALETTE_112(0)),
    },
};

SPRITE_ANIM(8) g_MagicEmberFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_HALF_ROW_32(0, 4, 2, PAGE(1, 640, 256), PALETTE_112(1)),
        SPRITE_LOW_CELL_32(0, 4, 96, PAGE(1, 640, 256), PALETTE_112(1)),
        SPRITE_LOW_CELL_32(0, 5, 96, PAGE(1, 640, 256), PALETTE_112(1)),
        SPRITE_LOW_CELL_32(0, 6, 96, PAGE(1, 640, 256), PALETTE_112(1)),
        SPRITE_FRAME(0, -16, -16, 224, 96, PAGE(1, 640, 256), PALETTE_112(1), 32, 31, 32, 31),
    },
};
