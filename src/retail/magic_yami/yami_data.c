//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect yami.
#include "../magic/effect_data.h"
#include "../magic/yami.h"

extern s32 g_YamiMissileModel[];
extern s32 g_YamiMissileModel2[];
extern s32 g_YamiMissileModel3[];
extern s32 g_YamiMissileModel4[];
extern s32 g_YamiMissileModel5[];
extern s32 g_YamiMissileModel6[];
extern s32 g_YamiMissileModel7[];
extern s32 g_YamiMissileModel8[];
extern s32 g_YamiMissileModel9[];
extern s32 g_YamiMissileModel10[];

// g_MagicFlameFrameCount is its number of frames.
static SPRITE_ANIM(3) s_FlameAnim = {
#include "../magic/anim_flame_3.h"
};

static SPRITE_ANIM(6) s_ExhaustAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 4, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 4, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_CELL(32, SPRITE_TRANS, 2, 4, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_CELL(32, SPRITE_TRANS, 3, 4, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_CELL(32, SPRITE_TRANS, 4, 4, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 4, PAGE(1, 768, 0), PALETTE(2)),
    },
};

// g_MagicPuffFrameCount is its number of frames.
static SPRITE_ANIM(16) s_PuffAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(2, 960, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(2, 960, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(2, 960, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(2, 960, 0), PALETTE(1)),
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(3), 4, PAGE(1, 640, 256), getClut(112, 483)),
    },
};

SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {96, 96, 96, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {16, 16, 16, SPRITE_POLY_TRANS}};
VECTOR g_MagicMissileScale = {0xC00, 0xC00, 0xC00};
ModelRenderDesc g_MagicMissile = {0, MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicFlame = {(SpriteAnim*)&s_FlameAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicExhaust = {(SpriteAnim*)&s_ExhaustAnim, {128, 128, 128, SPRITE_POLY}};
s32* g_MagicMissileModels[FIN_FRAMES] = {
    g_YamiMissileModel, g_YamiMissileModel2, g_YamiMissileModel3, g_YamiMissileModel4, g_YamiMissileModel5,
    g_YamiMissileModel6, g_YamiMissileModel7, g_YamiMissileModel8, g_YamiMissileModel9, g_YamiMissileModel10,
};
