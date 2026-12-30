//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect boost.
#include "../magic/effect_data.h"

SPRITE_ANIM(8) g_MagicDustFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
SPRITE_ANIM(6) g_BoostBattleImpactAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 832, 0), PALETTE(1)),
    },
};
