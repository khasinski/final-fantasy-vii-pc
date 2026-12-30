//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect northern, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_NorthernStarModel[];

static SPRITE_ANIM(1) s_FallingLightAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 960, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 64, PAGE(1, 768, 256), getClut(112, 502)),
    },
};

static SPRITE_ANIM(12) s_SequenceAnim1 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_SequenceAnim2 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_SequenceAnim3 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_SequenceAnim4 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(16) s_SequenceAnim5 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[6] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
    (SpriteAnim*)&s_SequenceAnim4,
    (SpriteAnim*)&s_SequenceAnim5,
};
ModelRenderDesc g_MagicBurst = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicFallingLight = {(SpriteAnim*)&s_FallingLightAnim, {96, 96, 96, SPRITE_POLY}};
ModelRenderDesc g_MagicStar = {g_NorthernStarModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
