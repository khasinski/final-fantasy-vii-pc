//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect mod, between its pictures and models.
#include "../magic/effect_data.h"

SPRITE_ANIM(4) g_ModStreakAnim0 = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 48, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240,
            240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 32, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240,
            240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 16, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240,
            240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 0, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240,
            240),
    },
};

SPRITE_ANIM(4) g_ModStreakAnim1 = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 112, 0, PAGE(1, 960, 0), PALETTE(4), 16, 16,
            240, 240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 96, 0, PAGE(1, 960, 0), PALETTE(4), 16, 16, 240,
            240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 80, 0, PAGE(1, 960, 0), PALETTE(4), 16, 16, 240,
            240),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -240, 64, 0, PAGE(1, 960, 0), PALETTE(4), 16, 16, 240,
            240),
    },
};

SPRITE_ANIM(8) g_ModSparkleAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 640, 256), getClut(112, 480)),
    },
};

SPRITE_ANIM(8) g_ModSparkleAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(9), 0, PAGE(1, 640, 256), getClut(112, 489)),
    },
};

SPRITE_ANIM(8) g_ModSparkleAnim2 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(7), 3, PAGE(1, 640, 256), getClut(112, 487)),
    },
};
