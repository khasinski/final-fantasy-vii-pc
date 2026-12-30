//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect koudan2, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_Koudan2PulseDiscModel[];

#define SHOT_TEXELS(size, n) SPRITE_CELL_TEXELS(size, n)
#include "../magic/shot_anims.h"

static SPRITE_ANIM(7) s_OrbAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(17), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(1), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(18), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(2), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(19), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(3), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(20), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(4), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(21), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(22), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(6), -24, -24, 0, 128, PAGE(1, 896, 0), PALETTE(23), 48, 48, 48, 48),
    },
};

#include "../magic/shot_spark_anims.h"

SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSpark = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicSparkAnimations[3] = {
    (SpriteAnim*)&s_SparkAnim0,
    (SpriteAnim*)&s_SparkAnim1,
    (SpriteAnim*)&s_SparkAnim2,
};
SpriteRenderDesc g_MagicShot = {NULL, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicPulseModel = {
    g_Koudan2PulseDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
