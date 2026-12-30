//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect search.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};

// not used: the same pictures, mirrored
static SPRITE_ANIM(8) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_PLAIN_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_PLAIN_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicBeamLevel = 0;
ModelRenderDesc g_MagicBeam = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
