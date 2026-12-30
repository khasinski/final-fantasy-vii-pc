//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect odin2, between its pictures and models.
#include "../magic/effect_data.h"

SPRITE_ANIM_OF(1, 4) g_Odin2CloudsAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(0, -128, -256, 0, 0, PAGE_256(1, 768, 0), getClut(768, 254), 128, 128, 128, 128),
            SPRITE_QUAD(0, 0, -256, 128, 0, PAGE_256(1, 768, 0), getClut(768, 254), 128, 127, 128, 128),
            SPRITE_QUAD(0, -128, -128, 0, 128, PAGE_256(1, 768, 0), getClut(768, 254), 128, 128, 128, 125),
            SPRITE_QUAD(0, 0, -128, 128, 128, PAGE_256(1, 768, 0), getClut(768, 254), 128, 127, 128, 125),
        }},
    },
};

SPRITE_ANIM(1) g_Odin2MoonAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -64, -192, 0, 0, PAGE_256(1, 896, 0), getClut(768, 255), 128, 127, 128, 124),
    },
};

SPRITE_ANIM_OF(1, 2) g_Odin2FogAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(0, -128, -128, 0, 0, PAGE(1, 960, 0), PALETTE(0), 128, 128, 128, 127),
            SPRITE_QUAD(0, 0, -128, 128, 0, PAGE(1, 960, 0), PALETTE(0), 128, 127, 128, 127),
        }},
    },
};

SPRITE_ANIM(8) g_MagicGlintFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(0, 0, 0, 0, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 32, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 64, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 96, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 128, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 160, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 192, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 224, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 31, 32, 32),
    },
};
