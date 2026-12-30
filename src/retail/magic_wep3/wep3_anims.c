//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect wep3.
#include "../magic/effect_data.h"
// A blue ball. The shared code that lets it rise calls it a spark.
SPRITE_ANIM(1) g_Wep3BallAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 0, PAGE_256(1, 896, 0), getClut(768, 254), 64, 63, 64, 64),
    },
};

SPRITE_ANIM(16) g_Wep3BlastAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 0, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 0, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 0, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 0, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 63, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 63, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 63, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 63, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 126, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 126, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 126, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 126, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 189, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 189, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 189, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 189, PAGE_256(1, 768, 0), getClut(768, 255), 64, 63, 63, 62),
    },
};

SPRITE_ANIM_OF(1, 16) g_Wep3RayAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 16, {
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 0, 64, 0, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32, 32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 0, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 32, 64, 32, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32, 32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 96, 32, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 64, 64, 64, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32, 32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 64, 96, 64, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 96, 64, 96, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32, 32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 96, 96, 96, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 128, 64, 128, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32,
                32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 128, 96, 128, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 160, 64, 160, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32,
                32},
            {SPRITE_TRANS | SPRITE_TEXEL_SIZE, -32, 192, 64, 192, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 32,
                32},
            SPRITE_QUAD(SPRITE_TRANS, 0, 192, 96, 192, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 224, 64, 224, PAGE_256(1, 896, 0), getClut(768, 253), 32, 32, 27, 26),
            SPRITE_QUAD(SPRITE_TRANS, 0, 224, 96, 224, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 27, 26),
            SPRITE_QUAD(SPRITE_TRANS, 0, 160, 96, 160, PAGE_256(1, 896, 0), getClut(768, 253), 32, 31, 32, 32),
        }},
    },
};

SPRITE_ANIM(1) g_Wep3OrbAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, PAGE(1, 896, 0), PALETTE(0), 64, 63, 64, 63),
    },
};
