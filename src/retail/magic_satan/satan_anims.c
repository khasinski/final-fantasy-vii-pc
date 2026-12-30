//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect satan.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

SPRITE_ANIM(16) g_SatanTrailAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, TEXTURE_PAGE, PALETTE(0)),
    },
};
