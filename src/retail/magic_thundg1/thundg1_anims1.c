//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect thundg1.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

// The bolt itself
SPRITE_ANIM_OF(1, 2) g_MagicBoltAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, 12, -248, 64, 0, TEXTURE_PAGE, PALETTE(0), 64, 64, 96, 96),
            SPRITE_QUAD(SPRITE_TRANS, -68, -152, 0, 96, TEXTURE_PAGE, PALETTE(0), 128, 128, 160, 159),
        }},
    },
};
