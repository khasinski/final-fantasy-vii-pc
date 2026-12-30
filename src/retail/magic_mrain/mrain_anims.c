//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect mrain, between its pictures and models.
#define PALETTE_ROW 484
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

// g_MagicBurstFrameCount is its number of frames.
SPRITE_ANIM(8) g_MrainBurstAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 64, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};
