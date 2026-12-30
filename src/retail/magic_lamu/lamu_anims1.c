//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect lamu, between its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM_OF(4, 2) g_LamuArcAnim = {
    SPRITE_ANIM_MARK, 4, {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -248, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -16, -120, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -248, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -16, -120, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -248, 64, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -16, -120, 64, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -248, 96, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -16, -120, 96, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 128, 127),
        }},
    },
};
