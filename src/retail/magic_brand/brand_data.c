//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect brand, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/brand.h"

extern SpriteAnim g_BrandBoltAnim;
extern s32 g_BrandRingModel[];
extern s32 g_BrandWaveModel[];

SpriteRenderDesc g_MagicBolt = {&g_BrandBoltAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicBoltScale = {0x3000, 0x3000, 0x3000};
SpriteRenderDesc g_MagicSpark = {&g_MagicSparkA, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicRing = {g_BrandRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicWave = {g_BrandWaveModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
