//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect goblinp, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

static PuffAnim s_HitAnim = PUFF_ANIM(SPRITE_TRANS, PAGE(1, 768, 0), PALETTE(0));

static SPRITE_ANIM_OF(1, 4) s_StarAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 0, 0, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, 0, -64, 64, 0, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, -64, 0, 0, 64, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 64, 64, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 63),
        }},
    },
};

SpriteRenderDesc g_MagicStar = {(SpriteAnim*)&s_StarAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicHit = {(SpriteAnim*)&s_HitAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
