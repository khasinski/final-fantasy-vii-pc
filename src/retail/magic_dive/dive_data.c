//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect dive, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/dive.h"
#include "../magic/dive_spark.h"

extern s32 g_DiveBurstModel[];

s16 g_MagicFlashRed = 0;
s16 g_MagicFlashBlue = 0;
SpriteRenderDesc g_MagicSpark = {&g_MagicSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicBurstRotation = {0, 0, 0};
ModelRenderDesc g_MagicBurst = {g_DiveBurstModel, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicHits = 0;
// The frame in which each dive begins
s16 g_MagicDiveFrames[HIT_COUNT] = {70, 98, 126, 154, 182, 210};
