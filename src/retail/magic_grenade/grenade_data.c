//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect grenade, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/grenade.h"

extern s32 g_GrenadeFireModel[];
extern s32 g_GrenadeFireShadeModel[];
extern s32 g_GrenadeGroundGlowModel[];
extern s32 g_GrenadeBlastWaveModel[];
extern SpriteAnim g_GrenadeSplinterAnim;
extern SpriteAnim g_GrenadeSmokeAnim;
extern s32 g_GrenadeShockwaveModel[];

ModelRenderDesc g_MagicFire = {g_GrenadeFireModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicFireShade = {
    g_GrenadeFireShadeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicGroundGlow = {
    g_GrenadeGroundGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicGroundGlowScale = {0x4000, 0x4000, 0x4000};
ModelRenderDesc g_MagicBlastWave = {
    g_GrenadeBlastWaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicBlastWaveMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SpriteRenderDesc g_MagicSplinter = {&g_GrenadeSplinterAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSmoke = {&g_GrenadeSmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicShockwave = {
    g_GrenadeShockwaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
