//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect vahamut.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

SPRITE_ANIM(1) g_MagicFirstCloudFrames = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -64, -64, 0, 0, TEXTURE_PAGE, PALETTE(0), 128, 127, 128, 127),
    },
};

SPRITE_ANIM(1) g_MagicCloudFrames = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -64, -64, 128, 0, TEXTURE_PAGE, PALETTE(1), 128, 127, 128, 127),
    },
};
