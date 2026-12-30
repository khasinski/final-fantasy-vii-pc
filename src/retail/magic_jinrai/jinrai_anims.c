//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect jinrai.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicBattleImpactFrameCount is its number of frames.
struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(3) frame0to2[3];
    SPRITE_FRAME_OF(2) frame3to4[2];
} g_JinraiBattleImpactAnim = {
    SPRITE_ANIM_MARK, 5,
    {
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
    },
    {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
    },
};
