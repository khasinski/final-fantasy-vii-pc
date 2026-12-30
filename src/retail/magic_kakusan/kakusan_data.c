//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kakusan, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_KakusanMuzzleModel1[];
extern s32 g_KakusanMuzzleModel2[];
extern s32 g_KakusanMuzzleModel3[];
extern s32 g_KakusanMuzzleModel4[];

static SPRITE_ANIM(2) s_FlareAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(32, SPRITE_TRANS, 4, 0, PAGE(1, 960, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 0, PAGE(1, 960, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(3) s_GlowAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -24, 0, 80, PAGE(1, 768, 0), PALETTE(5), 32, 32, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -16, -24, 32, 80, PAGE(1, 768, 0), PALETTE(5), 32, 32, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -16, -24, 64, 80, PAGE(1, 768, 0), PALETTE(5), 32, 32, 48, 48),
    },
};

// g_MagicLineFrameCount is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(3) frame0;
    SPRITE_FRAME_OF(4) frame1to2[2];
    SPRITE_FRAME_OF(3) frame3to5[3];
} s_LineAnim = {
    SPRITE_ANIM_MARK, 6,
    {0, 3, {
        SPRITE_QUAD(SPRITE_TRANS, 0, -16, 0, 64, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 64, -16, 64, 64, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 64, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
    }},
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 0, 96, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, -16, 64, 96, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 96, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 192, -16, 192, 96, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 0, 128, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, -16, 64, 128, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 128, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 192, -16, 192, 128, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
        }},
    },
    {
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, 192, -16, 192, 160, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 160, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 80, -16, 80, 160, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
        }},
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, 192, -16, 192, 192, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 192, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 80, -16, 80, 192, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 32),
        }},
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, 192, -16, 192, 224, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 128, -16, 128, 224, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 80, -16, 80, 224, PAGE(1, 896, 0), PALETTE(0), 48, 48, 32, 31),
        }},
    },
};

SPRITE_ANIM(16) g_MagicShortDashes = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 64, 64),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 64, 64),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 112, 112),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 112, 112),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 160, 160),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 160, 160),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 192, 192),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 192, 192),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, PAGE(1, 960, 0), PALETTE(2), 16, 16, 240, 240),
    },
};

SPRITE_ANIM(8) g_MagicLongDashes = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 64, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 80, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 96, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 120, 120),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 112, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 144, 144),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 64, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 168, 168),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 80, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 208, 208),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 96, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 112, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 240, 240),
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(4)),
    },
};

SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicGlow = {(SpriteAnim*)&s_GlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s32 g_MagicGlowLevel = 8;
SpriteRenderDesc g_MagicRay = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicRayScale = {0x1000, 0x1000, 0x1000};
// The pictures of a ray by its age. They count from 1, so the first picture is never seen, and the last
// number is past the end: it falls on the mark of the next animation, which draws nothing.
static s16 s_ShortDashSteps[20] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 13, 14, 15, 16};
static s16 s_LongDashSteps[12] = {1, 2, 3, 4, 5, 6, 7, 8, 5, 6, 7, 8};
s16* g_MagicRaySteps[2] = {s_ShortDashSteps, s_LongDashSteps};
SpriteRenderDesc g_MagicFlare = {(SpriteAnim*)&s_FlareAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicMuzzle = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicMuzzleModels[4] = {
    g_KakusanMuzzleModel1, g_KakusanMuzzleModel2, g_KakusanMuzzleModel3, g_KakusanMuzzleModel4,
};
s16 g_MagicMuzzleLevel = 8;
SVECTOR g_MagicMuzzleAngles = {0, 0, 0};
VECTOR g_MagicMuzzleScale = {0x800, 0x800, 0x800};
SpriteRenderDesc g_MagicLine = {(SpriteAnim*)&s_LineAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicLineAngles = {0, -0x400, 0};
