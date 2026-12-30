//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect siva.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

// g_MagicSparkleFrames is its number of frames.
SPRITE_ANIM(8) g_SivaSparkleAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(0, -16, -16, 0, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 32, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 64, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 96, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 128, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 160, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 192, 32, PAGE(1, 896, 0), PALETTE(2), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 224, 32, PAGE(1, 896, 0), PALETTE(2), 32, 31, 32, 31),
    },
};

// g_MagicBurstFrames is its number of frames.
SPRITE_ANIM(16) g_SivaBurstAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(0, -24, -56, 0, 64, PAGE(1, 960, 0), PALETTE(1), 32, 32, 64, 64),
        SPRITE_FRAME(0, -24, -88, 0, 160, PAGE(1, 960, 0), PALETTE(1), 32, 32, 96, 94),
        SPRITE_FRAME(0, -24, -88, 32, 32, PAGE(1, 960, 0), PALETTE(1), 32, 32, 96, 96),
        SPRITE_FRAME(0, -24, -88, 32, 160, PAGE(1, 960, 0), PALETTE(1), 32, 32, 96, 94),
        SPRITE_FRAME(0, -24, -120, 64, 0, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 128),
        SPRITE_FRAME(0, -24, -120, 64, 128, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 126),
        SPRITE_FRAME(0, -24, -120, 96, 0, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 128),
        SPRITE_FRAME(0, -24, -120, 96, 128, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 126),
        SPRITE_FRAME(0, -24, -120, 128, 0, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 128),
        SPRITE_FRAME(0, -24, -120, 128, 128, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 126),
        SPRITE_FRAME(0, -24, -120, 160, 0, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 128),
        SPRITE_FRAME(0, -24, -120, 160, 128, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 126),
        SPRITE_FRAME(0, -24, -120, 192, 0, PAGE(1, 960, 0), PALETTE(1), 32, 32, 128, 128),
        SPRITE_FRAME(0, -24, -120, 192, 128, PAGE(1, 960, 0), PALETTE(1), 32, 32, 96, 96),
        SPRITE_FRAME(0, -24, -120, 224, 0, PAGE(1, 960, 0), PALETTE(1), 32, 31, 96, 96),
        SPRITE_FRAME(0, -24, -120, 224, 128, PAGE(1, 960, 0), PALETTE(1), 32, 31, 96, 96),
    },
};

SPRITE_ANIM(1) g_SivaSnowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -16, 0, 0, PAGE(1, 896, 0), PALETTE(0), 32, 31, 32, 31),
    },
};
