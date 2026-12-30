//! PSYQ=3.3 CC1=2.6.3
// Animations and descriptors of the effect threat.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicSpriteFrames is its number of frames.
static SPRITE_ANIM(10) s_SpriteAnim = {
    SPRITE_ANIM_MARK, 10, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_TRANS, 0, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_CELL(64, SPRITE_TRANS, 1, 2, TEXTURE_PAGE, PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicSprite = {(SpriteAnim*)&s_SpriteAnim, {128, 128, 128, SPRITE_POLY}};
