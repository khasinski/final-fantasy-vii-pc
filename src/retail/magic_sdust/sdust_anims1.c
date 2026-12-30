//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect sdust.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(1) g_SdustStarAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(1) g_SdustGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -16, 64, 0, TEXTURE_PAGE, PALETTE(1), 32, 31, 32, 31),
    },
};

SPRITE_ANIM(1) g_SdustGrainAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -16, 0, 64, TEXTURE_PAGE, PALETTE(2), 32, 31, 32, 31),
    },
};
