//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect vahamut0.
#include "../magic/effect_data.h"

SPRITE_ANIM(1) g_Vahamut0LensFlareAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -64, -64, 0, 64, PAGE(1, 768, 256), PALETTE(3), 128, 127, 128, 127),
    },
};

SPRITE_ANIM(1) g_Vahamut0LensFlareAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -32, 192, 64, PAGE(1, 704, 256), PALETTE(4), 64, 63, 64, 63),
    },
};

SPRITE_ANIM(1) g_Vahamut0LensFlareAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -40, -40, 128, 0, PAGE(1, 768, 256), PALETTE(5), 80, 79, 80, 79),
    },
};

SPRITE_ANIM(1) g_Vahamut0LensFlareAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -16, 208, 0, PAGE(1, 768, 256), PALETTE(6), 32, 31, 32, 31),
    },
};

SPRITE_ANIM(16) g_MagicSmokeAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE_256(1, 768, 0), PALETTE_256(0)),
        SPRITE_ROW_64(0, 1, PAGE_256(1, 768, 0), PALETTE_256(0)),
        SPRITE_ROW_64(0, 2, PAGE_256(1, 768, 0), PALETTE_256(0)),
        SPRITE_FRAME(0, -32, -32, 0, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 64, 64, 64, 61),
        SPRITE_FRAME(0, -32, -32, 64, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 64, 64, 64, 61),
        SPRITE_FRAME(0, -32, -32, 128, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 64, 64, 64, 61),
        SPRITE_FRAME(0, -32, -32, 192, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 64, 63, 64, 61),
    },
};
