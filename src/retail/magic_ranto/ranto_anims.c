//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect ranto.
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// Not PUFF_ANIM: the quads of the last row of the texture are 32 texels high here, not 31.
PuffAnim g_MagicDustFrames = {
    SPRITE_ANIM_MARK, 12,
    {
        PUFF_ROW(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)), PUFF_ROW(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
    },
    {0, 3, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
    }},
    {0, 2, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 192, 160, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
    }},
};
