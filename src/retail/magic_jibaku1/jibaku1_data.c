//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect jibaku1, after its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 2, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 3, TEXTURE_PAGE, PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
