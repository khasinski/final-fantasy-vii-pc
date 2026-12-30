//! PSYQ=3.3 CC1=2.6.3
// The animation of the effect daichi and the count of its ribbons.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(10) g_MagicSparkles = {
    SPRITE_ANIM_MARK, 10, {
        SPRITE_FRAME(0, -8, -8, 24, 24, TEXTURE_PAGE, PALETTE(0), 16, 16, 16, 16),
        SPRITE_FRAME(0, -16, -16, 80, 16, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_FRAME(0, -24, -24, 8, 72, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -24, -24, 72, 72, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -24, -24, 136, 8, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -16, -16, 208, 16, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_FRAME(0, -24, -24, 136, 72, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -24, -16, 200, 80, TEXTURE_PAGE, PALETTE(0), 48, 48, 32, 32),
        SPRITE_FRAME(0, -16, -8, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 16, 16),
        SPRITE_FRAME(0, -16, -8, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 16, 16),
    },
};

s32 g_MagicRibbonCount = 0;
