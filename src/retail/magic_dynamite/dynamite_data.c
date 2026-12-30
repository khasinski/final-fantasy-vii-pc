//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect dynamite, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_DynamiteStickModel[];
extern SpriteAnim g_DynamiteDebrisAnim;
extern s32 g_DynamiteBlastModel[];

SVECTOR g_MagicFuseEnd = {0, -180, 0};
SVECTOR g_MagicSparkOffset = {0, 0, 80};
VECTOR g_MagicStickScale = {0xC00, 0xC00, 0xC00};
ModelRenderDesc g_MagicStick = {g_DynamiteStickModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicStickRotation = {0, 0, 0};
VECTOR g_MagicHeldStickScale = {0xC00, 0xC00, 0xC00};
ModelRenderDesc g_MagicHeldStick = {g_DynamiteStickModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicDebris = {&g_DynamiteDebrisAnim, {128, 128, 128, SPRITE_POLY}};
// not used
s32 g_MagicUnusedCount = 8;
ModelRenderDesc g_MagicBlast = {
    g_DynamiteBlastModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
