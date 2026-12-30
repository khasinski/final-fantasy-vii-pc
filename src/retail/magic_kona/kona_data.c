//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kona, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_KonaGlowDiscModel[];

// g_MagicOrbFrameCount is its number of frames.
static SPRITE_ANIM(16) s_OrbAnim = {
#include "../magic/anim_orb_16.h"
};

// g_MagicMoonFrameCount is its number of frames.
static SPRITE_ANIM(8) s_MoonAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(5), 2, PAGE(1, 640, 256), getClut(112, 485)),
    },
};

static SPRITE_ANIM(8) s_SparkleAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(2)),
    },
};

// unused (only kind 0 is started)
static SPRITE_ANIM(12) s_SplashAnim = {
#include "../magic/anim_sprite_12.h"
};

s16 g_MagicFlashDone = 0;
s16 g_MagicFlashLevel = 0;
SpriteRenderDesc g_MagicSparkle = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicSparkleFrames[2] = {(SpriteAnim*)&s_SparkleAnim, (SpriteAnim*)&s_SplashAnim};
ModelRenderDesc g_MagicGlowDisc = {
    g_KonaGlowDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicGlowDiscRotation = {-0x400, 0, 0};
SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicMoon = {(SpriteAnim*)&s_MoonAnim, {128, 128, 128, SPRITE_POLY}};
