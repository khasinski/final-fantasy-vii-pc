//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect koudan1, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_Koudan1PulseDiscModel[];

#ifdef RETAIL_JP
#define SHOT_TEXELS(size, n) SPRITE_CELL_TEXELS(size, n)
#else
#define SHOT_TEXELS(size, n) ((size) - 1)
#endif
#include "../magic/shot_anims.h"

#include "../magic/shot_spark_anims.h"

SpriteRenderDesc g_MagicSequence = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicAnimations[3] = {
    (SpriteAnim*)&s_SparkAnim0,
    (SpriteAnim*)&s_SparkAnim1,
    (SpriteAnim*)&s_SparkAnim2,
};
SpriteRenderDesc g_MagicShot = {NULL, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicPulseModel = {
    g_Koudan1PulseDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
