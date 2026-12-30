//! PSYQ=3.3 CC1=2.6.3
// The animation of the puffs of the effect freeze.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

SPRITE_ANIM(12) g_MagicPuffFrames = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, TEXTURE_PAGE, PALETTE(0)),
    },
};
