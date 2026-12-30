//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect tbreath.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/tbreath.h"

u8 g_TbreathPage[65536];
extern s32 g_TbreathBallModel[];
extern s32 g_TbreathBallModel2[];
extern s32 g_TbreathBallModel3[];
extern s32 g_TbreathBallModel4[];
extern s32 g_TbreathBallModel5[];
extern s32 g_TbreathBallModel6[];
extern s32 g_TbreathBallModel7[];
extern s32 g_TbreathBallModel8[];
extern s32 g_TbreathRockModel[];
extern s32 g_TbreathRockModel2[];
extern s32 g_TbreathRockModel3[];
extern s32 g_TbreathRockModel4[];

static SPRITE_ANIM(7) s_PebbleAnim = {
#include "../magic/anim_stone_7.h"
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactExactAnim = {
#include "../magic/anim_impact_exact_16_2.h"
};

static SPRITE_ANIM(1) s_BallGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 960, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM_OF(1, 2) s_BurstGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -16, 240, 0, PAGE(1, 896, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 240, 32, PAGE(1, 896, 0), PALETTE(9), 16, 15, 32, 32),
        }},
    },
};

static SPRITE_ANIM(16) s_SparkAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 0, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 16, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 32, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 48, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 64, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 80, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 96, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 112, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 128, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 144, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 160, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 176, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 192, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 208, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 224, 0, PAGE(1, 896, 0), PALETTE(1), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 224, 136, PAGE(1, 896, 0), PALETTE(1), 16, 16, 112,
            112),
    },
};

static SPRITE_ANIM(16) s_SparkAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 0, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 16, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 32, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 48, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 64, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 80, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 96, 0, PAGE(1, 896, 0), PALETTE(1), 16,
            16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 112, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 128, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 144, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 160, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 176, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 192, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 208, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 224, 0, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(1), -8, -248, 224, 136, PAGE(1, 896, 0), PALETTE(1),
            16, 16, 112, 112),
    },
};

static SPRITE_ANIM(14) s_BoltAnim0 = {
    SPRITE_ANIM_MARK, 14, {
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 64, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 80, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 96, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 112, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 128, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 144, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 160, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 176, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 192, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 208, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
    },
};

static SPRITE_ANIM(14) s_BoltAnim1 = {
    SPRITE_ANIM_MARK, 14, {
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 64, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 80, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 96, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 112, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 128, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 144, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 160, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 176, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 192, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, 0, 208, 0, PAGE(1, 896, 0), PALETTE(0), 16, 16, 248, 248),
    },
};

// The second page takes the place of the pictures, which are in the video memory by then.
void* g_MagicPageTable[2] = {g_TbreathPage, g_MagicTexture};
SpriteRenderDesc g_MagicBolt = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicBoltAnims[2] = {(SpriteAnim*)&s_BoltAnim0, (SpriteAnim*)&s_BoltAnim1};
s16 g_MagicFlareLevel = 0;
ModelRenderDesc g_MagicBurst = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicBurstGlow = {(SpriteAnim*)&s_BurstGlowAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSpark = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicSparkAnims[2] = {(SpriteAnim*)&s_SparkAnim0, (SpriteAnim*)&s_SparkAnim1};
s16 g_MagicSparkPictures[BURST_FRAMES] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
ModelRenderDesc g_MagicBall = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBallModels[8] = {
    g_TbreathBallModel, g_TbreathBallModel2, g_TbreathBallModel3, g_TbreathBallModel4, g_TbreathBallModel5,
    g_TbreathBallModel6, g_TbreathBallModel7, g_TbreathBallModel8,
};
SpriteRenderDesc g_MagicBallGlow = {(SpriteAnim*)&s_BallGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBoltDirections[12] = {2, 8, 5, 0, 3, 10, 1, 4, 6, 11, 7, 9};
s16 g_MagicBallLevel = 16;
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicShardModel = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicShardModels[4] = {g_TbreathRockModel, g_TbreathRockModel2, g_TbreathRockModel3, g_TbreathRockModel4};
SpriteRenderDesc g_MagicStone = {(SpriteAnim*)&s_PebbleAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicBlast = {
    g_MagicBlastUpperRing, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
