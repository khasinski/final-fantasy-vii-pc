//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect frog, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_FrogPulseModel[];

SPRITE_ANIM(8) g_FrogSmokeAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
    },
};

SPRITE_ANIM(12) g_FrogSmokeAnim1 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(12) s_ImpactExactAnim = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 128, PAGE(1, 960, 0), PALETTE(2), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 128, PAGE(1, 960, 0), PALETTE(2), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 128, PAGE(1, 960, 0), PALETTE(2), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 128, PAGE(1, 960, 0), PALETTE(2), 64, 63, 64, 63),
    },
};

SpriteRenderDesc g_MagicSmoke = {0, {96, 96, 96, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicPulseModel = {
    g_FrogPulseModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
s16 g_MagicBeamLevel = 0;
ModelRenderDesc g_MagicBeam = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
