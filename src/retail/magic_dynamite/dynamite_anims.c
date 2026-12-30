//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect dynamite.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(3) g_DynamiteDebrisAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_FRAME(0, -16, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 48, 48),
        SPRITE_FRAME(0, -16, -24, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 48, 48),
        SPRITE_CELL(32, 0, 2, 0, TEXTURE_PAGE, PALETTE(0)),
    },
};
