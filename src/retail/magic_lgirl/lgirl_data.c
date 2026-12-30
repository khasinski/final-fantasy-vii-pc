//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect lgirl, after its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

extern SpriteAnim g_LgirlGirlAnim;

static SPRITE_ANIM(1) s_HeartAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};

SpriteRenderDesc g_MagicGirl = {&g_LgirlGirlAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlyingHeart = {(SpriteAnim*)&s_HeartAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicHeart = {(SpriteAnim*)&s_HeartAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
