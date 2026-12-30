//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect seija.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

SPRITE_ANIM(8) g_SeijaSequenceAnim0 = {
#include "../magic/anim_sprite_8_2.h"
};

SPRITE_ANIM(3) g_SeijaSparkAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_FRAME(SPRITE_TRANS, -12, -12, 0, 0, PAGE(1, 832, 0), PALETTE(0), 24, 24, 24, 24),
        SPRITE_FRAME(SPRITE_TRANS, -8, -8, 24, 0, PAGE(1, 832, 0), PALETTE(0), 16, 16, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -8, -8, 40, 0, PAGE(1, 832, 0), PALETTE(0), 16, 16, 16, 16),
    },
};

SPRITE_ANIM(8) g_SeijaSequenceAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(1)),
    },
};

SPRITE_ANIM(8) g_SeijaSequenceAnim2 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(2)),
    },
};

SPRITE_ANIM(1) g_SeijaFlashAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(32, SPRITE_TRANS, 1, 0, PAGE(1, 896, 0), PALETTE(5)),
    },
};

SPRITE_ANIM(1) g_SeijaFlashAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(32, SPRITE_TRANS | SPRITE_PALETTE(1), 1, 0, PAGE(1, 896, 0), PALETTE(6)),
    },
};

SPRITE_ANIM(1) g_SeijaFlashAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 896, 0), PALETTE(3)),
    },
};

SPRITE_ANIM(1) g_SeijaFlashAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(32, SPRITE_TRANS | SPRITE_PALETTE(1), 0, 0, PAGE(1, 896, 0), PALETTE(4)),
    },
};
