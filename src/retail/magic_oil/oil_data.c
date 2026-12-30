//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect oil, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

extern s32 g_OilJetModel[];
extern s32 g_OilFlameModel1[];
extern s32 g_OilFlameModel2[];
extern s32 g_OilFlameModel3[];
extern s32 g_OilFlameModel4[];
extern s32 g_OilFlameModel5[];
extern s32 g_OilFlameModel6[];
extern s32 g_OilFlameModel7[];
extern s32 g_OilFlameModel8[];

// not used: a drop that grows into a long jet
static SPRITE_ANIM(8) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 0, PAGE(2, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 32, PAGE(2, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 64, PAGE(2, 896, 0), PALETTE(0), 128, 128, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 96, PAGE(2, 896, 0), PALETTE(0), 224, 224, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 128, PAGE(2, 896, 0), PALETTE(0), 240, 240, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 160, PAGE(2, 896, 0), PALETTE(0), 240, 240, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 192, PAGE(2, 896, 0), PALETTE(0), 240, 240, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 0, 224, PAGE(2, 896, 0), PALETTE(0), 240, 240, 32, 31),
    },
};

static SPRITE_ANIM(12) s_SplashAnim0 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(2, 960, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(2, 960, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(2, 960, 0), PALETTE(1)),
    },
};

static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(2) frame0to1[2];
    SPRITE_FRAME_OF(6) frame2to3[2];
    SPRITE_FRAME_OF(1) frame4;
} s_FlashAnim = {
    SPRITE_ANIM_MARK, 5,
    {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 224, PAGE(2, 960, 0), PALETTE(2), 64, 64, 32, 31),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 0, 224, PAGE(2, 960, 0), PALETTE(2), 64,
                64, 32, 31),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 224, PAGE(2, 960, 0), PALETTE(2), 64, 64, 32, 31),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 64, 224, PAGE(2, 960, 0), PALETTE(2), 64,
                64, 32, 31),
        }},
    },
    {
        {0, 6, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 224, PAGE(2, 960, 0), PALETTE(2), 56, 56, 32, 31),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, 0, 128, 224, PAGE(2, 960, 0), PALETTE(2), 56,
                56, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 24, -32, 184, 224, PAGE(2, 960, 0), PALETTE(2), 8, 8, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, 24, 184, 224, PAGE(2, 960, 0), PALETTE(2), 8,
                8, 8, 8),
            SPRITE_QUAD(SPRITE_TRANS, 24, -8, 184, 248, PAGE(2, 960, 0), PALETTE(2), 8, 8, 8, 7),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 184, 248, PAGE(2, 960, 0), PALETTE(2), 8,
                8, 8, 7),
        }},
        {0, 6, {
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 208, 224, PAGE(2, 960, 0), PALETTE(2), 48,
                47, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, -16, -32, 208, 224, PAGE(2, 960, 0), PALETTE(2), 48, 47, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, -32, -8, 192, 248, PAGE(2, 960, 0), PALETTE(2), 16, 16, 8, 7),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 16, 0, 192, 248, PAGE(2, 960, 0), PALETTE(2), 16,
                16, 8, 7),
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 224, PAGE(2, 960, 0), PALETTE(2), 16, 16, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 16, 24, 192, 224, PAGE(2, 960, 0), PALETTE(2), 16,
                16, 8, 8),
        }},
    },
    SPRITE_FRAME(SPRITE_TRANS, -8, -8, 184, 232, PAGE(2, 960, 0), PALETTE(2), 16, 16, 16, 16),
};

SpriteRenderDesc g_MagicSplash = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicSplashFrames[2] = {(SpriteAnim*)&s_SplashAnim0, (SpriteAnim*)&s_FlashAnim};
ModelRenderDesc g_MagicJet = {g_OilJetModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
VECTOR g_MagicJetScale = {0x2000, 0, 0x2000};
SVECTOR g_MagicJetRotation = {-0x400, 0, 0};
s16 g_MagicJetFrame = 1;
s16 g_MagicFlameShade = 0;
ModelRenderDesc g_MagicFlame = {0, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicFlameModels[8] = {
    g_OilFlameModel1, g_OilFlameModel2, g_OilFlameModel3, g_OilFlameModel4, g_OilFlameModel5, g_OilFlameModel6,
    g_OilFlameModel7, g_OilFlameModel8,
};
