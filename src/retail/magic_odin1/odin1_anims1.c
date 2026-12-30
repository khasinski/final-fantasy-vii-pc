//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect odin1, between its pictures and models.
#include "../magic/effect_data.h"

// not used: the pictures of g_MagicSmokeFrames, but added to the background instead of subtracted
static SPRITE_ANIM(16) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 1, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 2, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 3, PAGE(1, 768, 0), PALETTE(0)),
    },
};

SPRITE_ANIM(16) g_MagicSmokeFrames = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE(2, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 1, PAGE(2, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 2, PAGE(2, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(0, 3, PAGE(2, 768, 0), PALETTE(0)),
    },
};

SPRITE_ANIM(8) g_MagicSplashFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(0, 5, PAGE(1, 640, 256), getClut(112, 488)),
    },
};
