//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect lasboss2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/lasboss2.h"

extern s32 g_Lasboss2BlastModel[];
extern s32 g_Lasboss2CoreModel[];

// The swirl of 160 x 160 texels, five rows of five quads: s_SwirlAnim and s_GalaxyAnim are equal.
#define SWIRL_QUAD(x, y, uw)                                                                                           \
    SPRITE_QUAD(SPRITE_TRANS, (x)-80, (y)-80, x, y, PAGE_256(1, 896, 0), PALETTE_256(0), 32, uw, 32, 32)
#define SWIRL_ROW(y)                                                                                                   \
    SWIRL_QUAD(0, y, 32), SWIRL_QUAD(32, y, 32), SWIRL_QUAD(64, y, 32), SWIRL_QUAD(96, y, 32), SWIRL_QUAD(128, y, 31)
#define SWIRL_ANIM                                                                                                     \
    {SPRITE_ANIM_MARK, 1, {{0, 25, {SWIRL_ROW(0), SWIRL_ROW(32), SWIRL_ROW(64), SWIRL_ROW(96), SWIRL_ROW(128)}}}}

static SPRITE_ANIM_OF(1, 25) s_SwirlAnim = SWIRL_ANIM;

static SPRITE_ANIM_OF(1, 40) s_SkyAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 40, {
            SPRITE_QUAD(SPRITE_TRANS, -128, -80, 0, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -96, -80, 32, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -80, 64, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -80, 96, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -80, 128, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -80, 160, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, -80, 192, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, -80, 224, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -128, -48, 0, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -96, -48, 32, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -48, 64, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -48, 96, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -48, 128, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -48, 160, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, -48, 192, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, -48, 224, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -128, -16, 0, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -96, -16, 32, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -16, 64, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -16, 96, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 128, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -16, 160, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, -16, 192, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, -16, 224, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -128, 16, 0, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -96, 16, 32, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, 16, 64, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 16, 96, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 16, 128, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 16, 160, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 16, 192, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 16, 224, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -128, 48, 0, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -96, 48, 32, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, 48, 64, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 48, 96, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 48, 128, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 48, 160, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 48, 192, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 48, 224, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 25) s_GalaxyAnim = SWIRL_ANIM;

static SPRITE_ANIM_OF(1, 4) s_GlowAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 160, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 160, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 192, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 192, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 4) s_GlowAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 160, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 160, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 192, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 192, PAGE_256(1, 896, 0), PALETTE_256(0), 32, 32, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 30) s_BackdropAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 30, {
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 0, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 32, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 0, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 32, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 32, 64, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 64, 0, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 64, 32, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 64, 64, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 64, 96, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 64, 128, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 160, 64, 160, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 192, 64, 192, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 32, 96, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 32, 128, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 160, 32, 160, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 0, 64, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 96, 0, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 96, 32, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 96, 64, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 96, 96, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 96, 128, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 160, 96, 160, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 192, 96, 192, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 128, 0, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 32, 128, 32, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 64, 128, 64, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 96, 128, 96, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 128, 128, 128, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 160, 128, 160, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 192, 128, 192, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
        }},
    },
};

static SPRITE_ANIM_OF(1, 18) s_BackdropAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 18, {
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 128, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 0, 160, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 0, 192, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 0, 224, 0, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 96, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 128, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 32, 160, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 32, 192, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 32, 224, 32, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 64, 128, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 64, 160, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 64, 192, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 64, 224, 64, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 96, 160, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 96, 192, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 96, 224, 96, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 128, 224, 128, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 14) s_PlanetAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 14, {
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 128, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 0, 160, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 0, 192, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 0, 224, 160, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 96, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 128, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 32, 160, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 96, 32, 192, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 128, 32, 224, 192, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 64, 64, 160, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 96, 64, 192, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 128, 64, 224, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 31, 32, 30),
            SPRITE_QUAD(SPRITE_TRANS, 32, 64, 128, 224, PAGE_256(1, 768, 0), PALETTE_256(0), 32, 32, 32, 30),
        }},
    },
};

SpriteRenderDesc g_MagicBackdrop = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicBackdropRotation = {0, 0, 0};
SpriteAnim* g_MagicBackdropFrames[2] = {(SpriteAnim*)&s_BackdropAnim0, (SpriteAnim*)&s_BackdropAnim1};
SVECTOR g_MagicBlastRotation = {0, 0, 0};
ModelRenderDesc g_MagicBlast = {
    g_Lasboss2BlastModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicCoreRotation = {0, 0, 0};
ModelRenderDesc g_MagicCore = {
    g_Lasboss2CoreModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicGlow = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicGlowRotation = {0, 0, 0};
SpriteAnim* g_MagicGlowFrames[2] = {(SpriteAnim*)&s_GlowAnim0, (SpriteAnim*)&s_GlowAnim1};
SVECTOR g_MagicBubbleRotation = {0, 0, 0};
ModelRenderDesc g_MagicBubble = {
    g_Lasboss2CoreModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicBurstRotation = {0, 0, 0};
ModelRenderDesc g_MagicBurst = {
    g_Lasboss2CoreModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicFlashRotation = {0, 0, 0};
ModelRenderDesc g_MagicFlash = {
    g_Lasboss2CoreModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicSwirl = {(SpriteAnim*)&s_SwirlAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SVECTOR g_MagicSwirlRotation = {0, 0, 0};
SpriteRenderDesc g_MagicSky = {(SpriteAnim*)&s_SkyAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SVECTOR g_MagicSkyRotation = {0, 0, 0};
SpriteRenderDesc g_MagicGalaxy = {(SpriteAnim*)&s_GalaxyAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SVECTOR g_MagicGalaxyRotation = {0, 0, 0};
SpriteRenderDesc g_MagicPlanet = {(SpriteAnim*)&s_PlanetAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicPlanetRotation = {0, 0, 0};
MATRIX g_MagicStarView = {IDENTITY_ROTATION, {0, 0, 0}};
s16 g_MagicBurstIndex = 0;
s16 g_MagicBurstX[4] = {400, 1200, 0, 800};
