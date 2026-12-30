//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect dokueki, after its pictures.
#include "../magic/effect_data.h"

SPRITE_ANIM(16) g_MagicPuffAnimation = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(16) s_CloudAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(8) s_CloudAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 64, PAGE(1, 768, 256), getClut(112, 502)),
    },
};

SpriteRenderDesc g_MagicCloud = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicCloudAnimations[] = {(SpriteAnim*)&s_CloudAnim0, (SpriteAnim*)&s_CloudAnim1};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&g_MagicPuffAnimation, {96, 96, 96, SPRITE_POLY}};
