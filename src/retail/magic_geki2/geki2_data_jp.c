//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect geki2 in the first Japanese release. See geki2_jp.c.
#ifdef RETAIL_JP
#define PALETTE_ROW 482
#include "../magic/effect_data.h"
#include "../magic/geki2.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

extern s32 g_Geki2FocusModel[];
extern s32 g_Geki2SwirlModel1[];
extern s32 g_Geki2SwirlModel2[];
extern s32 g_Geki2SwirlModel3[];
extern s32 g_Geki2SwirlModel4[];
extern s32 g_Geki2ShockwaveModel[];

static SPRITE_ANIM(6) s_StoneAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(32, 0, 2, 4, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(32, 0, 3, 4, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(16, 0, 4, 10, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(16, 0, 5, 10, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(16, 0, 4, 11, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(16, 0, 5, 11, TEXTURE_PAGE, PALETTE(0)),
    },
};

// g_MagicDustFrameCount is its number of frames.
static SPRITE_ANIM(8) s_DustAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(8), 5, PAGE(1, 640, 256), getClut(112, 488)),
    },
};

// not used
static SPRITE_ANIM(8) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 64, 192, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 80, 192, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 96, 192, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 112, 192, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 64, 224, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 80, 224, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 96, 224, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 112, 224, TEXTURE_PAGE, PALETTE(3), 16, 16, 32, 31),
    },
};

static SPRITE_ANIM_OF(1, 4) s_DomeGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 96, 160, TEXTURE_PAGE, PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 96, 160, TEXTURE_PAGE, PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 96, 160, TEXTURE_PAGE, PALETTE(5), 32, 32,
                32, 32),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 96, 160, TEXTURE_PAGE, PALETTE(5), 32, 32, 32, 32),
        }},
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 256), getClut(112, 504)),
    },
};

SpriteRenderDesc g_MagicDomeGlow = {(SpriteAnim*)&s_DomeGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicDome = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicDomeModels[4] = {g_Geki2DomeModel1, g_Geki2DomeModel2, g_Geki2DomeModel3, g_Geki2DomeModel4};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicRingScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicRing = {g_Geki2RingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_MagicFocusScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicFocus = {
    g_Geki2FocusModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicTubeScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicTube = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicTubeModels[4] = {g_Geki2TubeModel1, g_Geki2TubeModel2, g_Geki2TubeModel3, g_Geki2TubeModel4};
SVECTOR g_MagicTubeRotation = {0, 0, 0};
ModelRenderDesc g_MagicRock = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicRockModels[4] = {g_Geki2SwirlModel1, g_Geki2SwirlModel2, g_Geki2SwirlModel3, g_Geki2SwirlModel4};
SpriteRenderDesc g_MagicStone = {(SpriteAnim*)&s_StoneAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_StoneAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicShockwave = {
    g_Geki2ShockwaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
#endif

VECTOR g_MagicRockScale;
u32 g_MagicImpactExactFrameCount;
