//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect thundg1.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

// g_MagicBoltSparkFrames is its number of frames.
SPRITE_ANIM(7) g_Thundg1BoltSparkAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};
