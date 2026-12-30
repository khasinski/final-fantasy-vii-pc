//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect angermax.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(8) g_MagicExplosionFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(64, 0, 0, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 64, 0, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 64),
        SPRITE_CELL(64, 0, 0, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 64, 128, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 64),
        SPRITE_CELL(64, 0, 0, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 64, 64, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 64),
        SPRITE_CELL(64, 0, 0, 3, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 64, 192, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};
