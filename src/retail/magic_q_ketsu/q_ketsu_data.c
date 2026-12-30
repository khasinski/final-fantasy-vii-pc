//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect q_ketsu. q_shu has the same.
#define PALETTE_ROW 496
#include "../magic/effect_data.h"

#ifndef DROP_PALETTE // q_shu has its palettes in another order
#define DROP_PALETTE PALETTE(2)
#define SWIRL_PALETTE PALETTE(3)
#define IMPACT_PALETTE PALETTE(1)
#endif

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(6) s_DropAnim0 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 0, PAGE(1, 896, 0), DROP_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 0, PAGE(1, 896, 0), DROP_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 0, PAGE(1, 896, 0), DROP_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 0, PAGE(1, 896, 0), DROP_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 0, PAGE(1, 896, 0), DROP_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 0, PAGE(1, 896, 0), DROP_PALETTE),
    },
};

SPRITE_ANIM(8) g_MagicSwirlAnimation = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(16, SPRITE_TRANS, 8, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 9, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 10, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 11, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 12, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 13, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 14, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
        SPRITE_CELL(16, SPRITE_TRANS, 15, 0, PAGE(1, 896, 0), SWIRL_PALETTE),
    },
};

SPRITE_ANIM(1) g_MagicBallAnimation = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 960, 0), PALETTE(0)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 832, 0), IMPACT_PALETTE),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicDrop = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicDropAnimations[2] = {(SpriteAnim*)&s_DropAnim0, (SpriteAnim*)&g_MagicSwirlAnimation};
SpriteRenderDesc g_MagicSwirl = {(SpriteAnim*)&g_MagicSwirlAnimation, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_DropAnim0, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBall = {(SpriteAnim*)&g_MagicBallAnimation, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicCapColor = 0;
VECTOR g_MagicCapScale = {0x3000, 0x3000, 0x3000};
