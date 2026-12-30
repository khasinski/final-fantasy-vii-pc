//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect tifa.
#include "../magic/effect_data.h"

SPRITE_ANIM(8) g_TifaHitBurstAAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 64, PAGE(1, 768, 0), PALETTE(0), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(8) g_TifaHitBurstBAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(3)),
    },
};

SPRITE_ANIM(1) g_TifaRiseDropAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 128, 128, PAGE(1, 832, 0), PALETTE(9), 48, 48, 48, 48),
    },
};
