//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect phoenix.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

SPRITE_ANIM(1) g_PhoenixBallAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -24, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(8) g_MagicSparkleFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(0, -16, -16, 0, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 32, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 64, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 96, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 128, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 160, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 192, 64, TEXTURE_PAGE, PALETTE(1), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 224, 64, TEXTURE_PAGE, PALETTE(1), 32, 31, 32, 31),
    },
};

SPRITE_ANIM(1) g_PhoenixLightAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -16, 64, 0, TEXTURE_PAGE, PALETTE(2), 32, 31, 32, 31),
    },
};
