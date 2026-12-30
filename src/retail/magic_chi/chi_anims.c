//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect chi.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicBattleImpactFrameCount is its number of frames.
SPRITE_ANIM(8) g_ChiBattleImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};
