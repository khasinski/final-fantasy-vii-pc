//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect bio, after its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

static SPRITE_ANIM(7) s_SlimeAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_PLAIN_CELL(32, 0, 0, 0, TEXTURE_PAGE, PALETTE(1)),
        SPRITE_PLAIN_FRAME(0, -16, -16, 48, 16, TEXTURE_PAGE, PALETTE(1), 32, 32),
        SPRITE_PLAIN_FRAME(0, -40, -32, 96, 0, TEXTURE_PAGE, PALETTE(1), 64, 64),
        SPRITE_PLAIN_FRAME(0, -40, -32, 176, 0, TEXTURE_PAGE, PALETTE(1), 79, 64),
        SPRITE_PLAIN_FRAME(0, -56, -32, 0, 64, TEXTURE_PAGE, PALETTE(1), 112, 64),
        SPRITE_PLAIN_FRAME(0, -32, -24, 112, 64, TEXTURE_PAGE, PALETTE(1), 64, 48),
        SPRITE_PLAIN_FRAME(0, -16, -16, 192, 80, TEXTURE_PAGE, PALETTE(1), 32, 32),
    },
};

static SPRITE_ANIM(6) s_BubblesAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 4, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -24, -24, 32, 128, TEXTURE_PAGE, PALETTE(0), 48, 48),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -40, -40, 80, 128, TEXTURE_PAGE, PALETTE(0), 80, 80),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -44, -44, 160, 128, TEXTURE_PAGE, PALETTE(0), 88, 88),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -24, -24, 32, 128, TEXTURE_PAGE, PALETTE(0), 48, 48),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 4, TEXTURE_PAGE, PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicSlime = {(SpriteAnim*)&s_SlimeAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBubbles = {(SpriteAnim*)&s_BubblesAnim, {128, 128, 128, SPRITE_POLY}};
