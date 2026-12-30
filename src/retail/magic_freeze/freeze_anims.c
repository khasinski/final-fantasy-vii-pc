//! PSYQ=3.3 CC1=2.6.3
// The animation of the flakes of the effect freeze.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

SPRITE_ANIM(1) g_FreezeFlakeAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 47),
    },
};
