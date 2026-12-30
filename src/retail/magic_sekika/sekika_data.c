//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect sekika.
#include "../magic/effect_data.h"

extern s32 g_SekikaPulseModel[];
extern s32 g_SekikaRockModel[];
extern s32 g_SekikaRockModel2[];
extern s32 g_SekikaRockModel3[];
extern s32 g_SekikaRockModel4[];
extern s32 g_SekikaRockModel5[];
extern s32 g_SekikaRockModel6[];
extern s32 g_SekikaRockModel7[];
extern s32 g_SekikaRockModel8[];

SPRITE_ANIM(8) g_SekikaBeamImpactAnim0 = {
#include "../magic/anim_sprite_8_2.h"
};

SPRITE_ANIM(12) g_SekikaBeamImpactAnim1 = {
#include "../magic/anim_sprite_12.h"
};

static SPRITE_ANIM(6) s_FlareAnim0 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, PAGE(1, 896, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, PAGE(1, 896, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(6) s_FlareAnim1 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_TRANS | SPRITE_PALETTE(1), 0, PAGE(1, 896, 0), PALETTE(4)),
        SPRITE_CELL(64, SPRITE_TRANS | SPRITE_PALETTE(1), 0, 1, PAGE(1, 896, 0), PALETTE(4)),
        SPRITE_CELL(64, SPRITE_TRANS | SPRITE_PALETTE(1), 1, 1, PAGE(1, 896, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(6) s_FlareAnim2 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_TRANS | SPRITE_PALETTE(2), 0, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_CELL(64, SPRITE_TRANS | SPRITE_PALETTE(2), 0, 1, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_CELL(64, SPRITE_TRANS | SPRITE_PALETTE(2), 1, 1, PAGE(1, 896, 0), PALETTE(5)),
    },
};

// g_MagicSparkFrames is its number of frames.
static SPRITE_ANIM(8) s_SparkAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(6), 2, PAGE(1, 640, 256), getClut(112, 486)),
    },
};

SpriteRenderDesc g_MagicBeamImpact = {0, {96, 96, 96, SPRITE_POLY}};
SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[3] = {(SpriteAnim*)&s_FlareAnim0, (SpriteAnim*)&s_FlareAnim1, (SpriteAnim*)&s_FlareAnim2};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicPulseModel = {
    g_SekikaPulseModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
SVECTOR g_MagicRockAngles = {0, 0, 0};
VECTOR g_MagicRockScale = {0x2800, 0x2800, 0x2800};
ModelRenderDesc g_MagicRock = {0, MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicRockModels[8] = {
    g_SekikaRockModel, g_SekikaRockModel2, g_SekikaRockModel3, g_SekikaRockModel4, g_SekikaRockModel5,
    g_SekikaRockModel6, g_SekikaRockModel7, g_SekikaRockModel8,
};
s16 g_MagicBeamLevel = 0;
ModelRenderDesc g_MagicBeam = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
