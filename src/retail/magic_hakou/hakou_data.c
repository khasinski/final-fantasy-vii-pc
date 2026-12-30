//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hakou, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/hakou.h"

extern SpriteAnim g_HakouFlameAnim;
extern SpriteAnim g_HakouSparkAnim;
extern s32 g_HakouWaveModel[];
extern SpriteAnim g_HakouBurstAnim;

SpriteRenderDesc g_MagicWake = {&g_HakouFlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSpark = {&g_HakouSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicSparkRotation = {0, 0x400, 0};
ModelRenderDesc g_MagicWave = {
    g_HakouWaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicBurst = {&g_HakouBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuff = {&g_HakouBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlame = {&g_HakouFlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicFlameScale = {0x2000, 0x2000, 0x2000};
MATRIX* g_MagicFlameMatrix = (MATRIX*)getScratchAddr(0);
