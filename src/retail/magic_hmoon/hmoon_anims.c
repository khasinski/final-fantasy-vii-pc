//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect hmoon.
#include "../magic/effect_data.h"

// not used: the whole moon as one sprite
SPRITE_ANIM(1) g_HmoonUnusedAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -128, -128, 0, 0, PAGE(1, 768, 0), PALETTE(0), 255, 255, 255, 255),
    },
};

SPRITE_ANIM(16) g_HmoonDustAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_CELL(64, SPRITE_TRANS, 3, 3, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 3, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 3, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 3, PAGE(1, 896, 0), PALETTE(1)),
    },
};
