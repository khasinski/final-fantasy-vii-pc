//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect tan.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(1) g_TanShotAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -32, -32, 64, 32, TEXTURE_PAGE, PALETTE(0), 64, 64),
    },
};
