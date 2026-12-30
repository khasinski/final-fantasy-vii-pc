//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kaen, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/debris_anim.h"

extern s32 g_KaenFireballModel1[];
extern s32 g_KaenFireballModel2[];
extern s32 g_KaenFireballModel3[];
extern s32 g_KaenFireballModel4[];
extern s32 g_KaenFireballModel5[];
extern s32 g_KaenFireballModel6[];
extern s32 g_KaenFireballModel7[];
extern s32 g_KaenFireballModel8[];

static SPRITE_ANIM(1) s_FireballGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 896, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(8) s_ExplosionAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(8) s_ExplosionAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 1, PAGE(1, 768, 256), getClut(112, 503)),
    },
};

static SPRITE_ANIM(8) s_ExplosionAnim2 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(5)),
    },
};

static SPRITE_ANIM(20) s_DebrisAnim = DEBRIS_ANIM(SPRITE_TRANS, 0, 0, PAGE(1, 896, 0), PALETTE(1));

SpriteRenderDesc g_MagicExplosion = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicExplosionAnimations[3] = {
    (SpriteAnim*)&s_ExplosionAnim0,
    (SpriteAnim*)&s_ExplosionAnim1,
    (SpriteAnim*)&s_ExplosionAnim2,
};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicFireballRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicFireball = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicFireballGlow = {(SpriteAnim*)&s_FireballGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s32* g_MagicFireballModels[8] = {
    g_KaenFireballModel1, g_KaenFireballModel2, g_KaenFireballModel3, g_KaenFireballModel4, g_KaenFireballModel5,
    g_KaenFireballModel6, g_KaenFireballModel7, g_KaenFireballModel8,
};
