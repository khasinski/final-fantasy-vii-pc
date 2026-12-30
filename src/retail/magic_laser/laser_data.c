//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect laser, after its pictures and models.
#include "../magic/effect_data.h"

static SPRITE_ANIM(3) s_MuzzleAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_PLAIN_CELL(32, SPRITE_TRANS, 0, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(8) s_HitAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 0, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 64, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 128, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 192, 0, PAGE(1, 768, 0), PALETTE(0), 63, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 0, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 64, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 128, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, 0, -64, 192, 64, PAGE(1, 768, 0), PALETTE(0), 63, 64),
    },
};

SpriteRenderDesc g_MagicMuzzle = {(SpriteAnim*)&s_MuzzleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicHit = {(SpriteAnim*)&s_HitAnim, {128, 128, 128, SPRITE_POLY}};
