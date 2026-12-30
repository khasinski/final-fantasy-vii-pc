//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect cho_kyu, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/cho_kyu.h"

extern s32 g_ChoKyuPulseDiscModel[];
extern s32 g_ChoKyuShardModel1[];
extern s32 g_ChoKyuShardModel2[];
extern s32 g_ChoKyuShardModel3[];
extern s32 g_ChoKyuShardModel4[];
extern s32 g_ChoKyuBurstModel[];
extern s32 g_ChoKyuHaloModel[];

static SPRITE_ANIM(2) s_CoreAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_BattleImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 0, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 1, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 2, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 3, PAGE(1, 960, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(7) s_DebrisAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 2, 4, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(32, 0, 2, 5, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(32, 0, 2, 6, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 4, 14, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 5, 14, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 4, 15, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 5, 15, PAGE(1, 768, 0), PALETTE(3)),
    },
};

SPRITE_ANIM(16) g_MagicDriftFrames = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(6)),
    },
};

static SPRITE_ANIM(2) s_SparkAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(32, SPRITE_TRANS, 4, 2, PAGE(1, 768, 0), PALETTE(16)),
        SPRITE_FRAME(SPRITE_TRANS, -8, -8, 168, 72, PAGE(1, 768, 0), PALETTE(16), 16, 16, 16, 16),
    },
};

s16 g_MagicFlareLevel = 0;
SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicPulseModel = {
    g_ChoKyuPulseDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicShardScale = {0x800, 0x800, 0x800};
ModelRenderDesc g_MagicShardModel = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicShardModels[] = {g_ChoKyuShardModel1, g_ChoKyuShardModel2, g_ChoKyuShardModel3, g_ChoKyuShardModel4};
SVECTOR g_MagicBurstRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBurstModel = {
    g_ChoKyuBurstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicHaloRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicHalo = {
    g_ChoKyuHaloModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicDrift = {(SpriteAnim*)&g_MagicDriftFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicCore = {(SpriteAnim*)&s_CoreAnim, {128, 128, 128, SPRITE_POLY_TRANS}, 128, 0};
ModelRenderDesc g_MagicLayer = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicLayerRotation = {0, 0, 0};
s16 g_MagicPlumeFade = 8;
ModelRenderDesc g_MagicPlumeModel = {
    0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPlumeRotation = {-0x400, 0, 0};
s16 g_MagicShotLevel = 8;
VECTOR g_MagicShotScale = {0x3000, 0x3000, 0x3000};
ModelRenderDesc g_MagicShot = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicShotGlow = {(SpriteAnim*)&s_CoreAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicShotRotation = {-0x400, 0, 0};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
