//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect reito.
#include "../magic/effect_data.h"

extern s32 g_ReitoIceModel[];
extern s32 g_ReitoIceModel2[];
extern s32 g_ReitoIceModel3[];
extern s32 g_ReitoIceModel4[];
extern s32 g_ReitoIceModel5[];
extern s32 g_ReitoIceModel6[];
extern s32 g_ReitoIceModel7[];
extern s32 g_ReitoIceModel8[];
extern s32 g_ReitoWindModel[];
extern s32 g_ReitoBeamModel[];

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactExactAnim = {
#include "../magic/anim_impact_exact_16.h"
};

// g_MagicSparkFrames is its number of frames.
static SPRITE_ANIM(8) s_SparkAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(5), 2, PAGE(1, 640, 256), getClut(112, 485)),
    },
};

// g_MagicMuzzleFrames is its number of frames.
static SPRITE_ANIM(4) s_MuzzleAnim = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
    },
};

SpriteRenderDesc g_MagicMuzzle = {(SpriteAnim*)&s_MuzzleAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicMuzzleAngles = {0, -0x400, 0};
VECTOR g_MagicMuzzleScale = {0x1200, 0x1200, 0x1200};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicNextShard = 0;
SVECTOR g_MagicIceAngles = {0, 0, 0};
VECTOR g_MagicIceScale = {0x2800, 0x2800, 0x2800};
ModelRenderDesc g_MagicIce = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicIceModels[9] = {
    g_ReitoIceModel,
    g_ReitoIceModel2,
    g_ReitoIceModel3,
    g_ReitoIceModel4,
    g_ReitoIceModel5,
    g_ReitoIceModel6,
    g_ReitoIceModel7,
    g_ReitoIceModel8,
    0,
};
ModelRenderDesc g_MagicWind = {g_ReitoWindModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 32, TPAGE(0, 1, 0, 0), 0};
VECTOR g_MagicBoltScale = {0x400, 0x400, 0x400};
ModelRenderDesc g_MagicBolt = {g_ReitoBeamModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBoltAngles = {-0x400, 0, 0};
