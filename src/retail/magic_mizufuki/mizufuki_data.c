//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect mizufuki, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/mizufuki.h"

extern s32 g_MizufukiFountainModel[];

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(8)),
    },
};

static SPRITE_ANIM(12) s_JetAnim = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicStreamFrames is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(3) frame0;
    SPRITE_FRAME_OF(1) frame1to15[15];
} s_StreamAnim = {
    SPRITE_ANIM_MARK, 16,
    {0, 3, {
        SPRITE_PLAIN_QUAD(SPRITE_TRANS, -32, -32, 248, 224, PAGE(1, 832, 0), PALETTE(1), 0, 0),
        SPRITE_PLAIN_QUAD(SPRITE_TRANS, -32, -32, 248, 224, PAGE(1, 832, 0), PALETTE(1), 0, 0),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 0, PAGE(1, 832, 0), PALETTE(1), 64, 64, 64, 64),
    }},
    {
        SPRITE_CELL(64, SPRITE_TRANS, 1, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_SplashAnim0 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(8) s_SplashAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 160, PAGE(1, 768, 256), getClut(112, 499)),
    },
};

// not used: a small glow
static SPRITE_ANIM(1) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(16, SPRITE_TRANS, 10, 12, PAGE(1, 768, 0), PALETTE(5)),
    },
};

static SPRITE_ANIM(1) s_FoamAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(32, SPRITE_TRANS, 4, 6, PAGE(1, 768, 0), PALETTE(6)),
    },
};

// not used: a bubble
static SPRITE_ANIM(1) s_UnusedAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 3, PAGE(1, 768, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(1) s_FoamAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 1, 3, PAGE(1, 768, 0), PALETTE(4)),
    },
};

SpriteRenderDesc g_MagicSplash = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicSplashAnims[2] = {(SpriteAnim*)&s_SplashAnim0, (SpriteAnim*)&s_SplashAnim1};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicStream = {(SpriteAnim*)&s_StreamAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicFoam = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicFoamAnims[2] = {(SpriteAnim*)&s_FoamAnim0, (SpriteAnim*)&s_FoamAnim1};
SpriteRenderDesc g_MagicDrop = {(SpriteAnim*)&s_FoamAnim1, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicFountainScale = {0x5000, 0x5000, 0x5000};
ModelRenderDesc g_MagicFountain = {
    g_MizufukiFountainModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicFountainLevel = 0;
SpriteRenderDesc g_MagicJet = {(SpriteAnim*)&s_JetAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
