//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect dejon.
#include "../magic/effect_data.h"

SPRITE_ANIM_OF(1, 4) g_DejonGroundAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_PLAIN_QUAD(SPRITE_TRANS, -128, -128, 128, 128, PAGE(2, 832, 0), PALETTE(3), 127, 127),
            SPRITE_PLAIN_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -1, -128, 128, 128, PAGE(2, 832, 0), PALETTE(3), 127, 127),
            SPRITE_PLAIN_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -128, -1, 128, 128, PAGE(2, 832, 0), PALETTE(3), 127, 127),
            SPRITE_PLAIN_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -1, -1, 128, 128, PAGE(2, 832, 0),
                PALETTE(3), 127, 127),
        }},
    },
};

SPRITE_ANIM_OF(1, 4) g_DejonGroundGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_PLAIN_QUAD(SPRITE_TRANS, -128, -128, 0, 0, PAGE(1, 768, 0), PALETTE(0), 128, 128),
            SPRITE_PLAIN_QUAD(SPRITE_TRANS, 0, -128, 128, 0, PAGE(1, 768, 0), PALETTE(0), 127, 128),
            SPRITE_PLAIN_QUAD(SPRITE_TRANS, -128, 0, 0, 128, PAGE(1, 768, 0), PALETTE(0), 128, 127),
            SPRITE_PLAIN_QUAD(SPRITE_TRANS, 0, 0, 128, 128, PAGE(1, 768, 0), PALETTE(0), 127, 127),
        }},
    },
};
