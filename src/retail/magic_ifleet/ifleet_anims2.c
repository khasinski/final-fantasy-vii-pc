//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect ifleet.
#define PALETTE_ROW 492
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

SPRITE_ANIM(16) g_IfleetBreathAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(0, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(0, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(0, 3, TEXTURE_PAGE, PALETTE(0)),
    },
};
