//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect hikari.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicImpactExactFrameCount is its number of frames.
SPRITE_ANIM(6) g_HikariImpactExactAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_TRANS, 0, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_TRANS, 1, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};
