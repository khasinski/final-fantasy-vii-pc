//! PSYQ=3.3 CC1=2.6.3
// Animations and descriptors of the effect seed.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicPuffFrameCount is its number of frames.
static SPRITE_ANIM(8) s_PuffAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 1, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 2, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 3, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 4, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 5, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 6, 5, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 7, 5, TEXTURE_PAGE, PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {128, 128, 128, SPRITE_POLY}};
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedPuffWord = 0;
