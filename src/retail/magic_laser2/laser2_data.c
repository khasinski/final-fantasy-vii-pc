//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect laser2, after its pictures and models.
#include "../magic/effect_data.h"

SPRITE_ANIM(4) g_MagicMuzzleFrames = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_PLAIN_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 160, PAGE(1, 768, 256), getClut(112, 499)),
    },
};

s16 g_MagicLaserDir = 1;
SpriteRenderDesc g_MagicMuzzle = {(SpriteAnim*)&g_MagicMuzzleFrames, {96, 96, 96, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
