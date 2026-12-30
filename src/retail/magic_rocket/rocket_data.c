//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect rocket.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/napalm.h"

extern s32 g_RocketMissileModel[];
extern s32 g_RocketBlastModel[];

#include "../magic/anims_missile.h"

// not used: MagicDrawPuff stops at the frameCount of s_TailAnim, so it does not run on into this either
static SPRITE_ANIM(16) s_UnusedAnim = {
#include "../magic/anim_orb_16.h"
};

static SPRITE_ANIM(7) s_DebrisAnim = {
    SPRITE_ANIM_MARK, 7, {
#ifdef RETAIL_JP
        SPRITE_CELL(32, 0, 6, 0, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(32, 0, 6, 1, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(32, 0, 6, 2, PAGE(1, 896, 0), PALETTE(1)),
#else
        SPRITE_FRAME(0, -16, -16, 192, 0, PAGE(1, 896, 0), PALETTE(1), 32, 31, 32, 32),
        SPRITE_FRAME(0, -16, -16, 192, 32, PAGE(1, 896, 0), PALETTE(1), 32, 31, 32, 32),
        SPRITE_FRAME(0, -16, -16, 192, 64, PAGE(1, 896, 0), PALETTE(1), 32, 31, 32, 32),
#endif
        SPRITE_CELL(16, 0, 12, 6, PAGE(1, 896, 0), PALETTE(1)),
#ifdef RETAIL_JP
        SPRITE_CELL(16, 0, 13, 6, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 12, 7, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 13, 7, PAGE(1, 896, 0), PALETTE(1)),
#else
        SPRITE_FRAME(0, -8, -8, 208, 96, PAGE(1, 896, 0), PALETTE(1), 16, 15, 16, 16),
        SPRITE_FRAME(0, -8, -8, 192, 112, PAGE(1, 896, 0), PALETTE(1), 16, 16, 16, 15),
        SPRITE_FRAME(0, -8, -8, 208, 112, PAGE(1, 896, 0), PALETTE(1), 16, 15, 16, 15),
#endif
    },
};

SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[4] = {
    (SpriteAnim*)&s_PuffAnim0,
    (SpriteAnim*)&s_PuffAnim1,
    (SpriteAnim*)&s_DustAnim,
    (SpriteAnim*)&s_TailAnim,
};
s16 g_MagicPuffSizes[4] = {0x1800, 0x2000, 0x2000, 0x3000};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
VECTOR g_MagicMissileScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicMissile = {g_RocketMissileModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicMissileAngles = {-0x400, 0, 0};
SpriteRenderDesc g_MagicFlame = {(SpriteAnim*)&s_FlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicBlastRotation = {0, 0, 0};
ModelRenderDesc g_MagicBlast = {g_RocketBlastModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicExplosionLevel = 8;
ModelRenderDesc g_MagicExplosion = {g_MagicExplosionModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
