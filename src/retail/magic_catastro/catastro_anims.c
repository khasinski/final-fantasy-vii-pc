//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect catastro.
#include "../magic/effect_data.h"

SPRITE_ANIM(12) g_MagicSmokeFrames = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(0, 0, PAGE(2, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(0, 1, PAGE(2, 832, 0), PALETTE(1)),
        SPRITE_FRAME(0, -32, -32, 0, 128, PAGE(2, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 64, 128, PAGE(2, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 128, 128, PAGE(2, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 192, 128, PAGE(2, 832, 0), PALETTE(1), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(8) g_MagicFlashFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(0, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 0, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 128, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 192, 64, PAGE(1, 768, 0), PALETTE(0), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(12) g_CatastroPuffAnim = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(0, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(0, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_FRAME(0, -32, -32, 0, 128, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 64, 128, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 128, 128, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 192, 128, PAGE(1, 832, 0), PALETTE(1), 64, 63, 64, 63),
    },
};
