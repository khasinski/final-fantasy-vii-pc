//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect mrain, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_MrainMeteorRockModel[];
extern s32 g_MrainMeteorFlameModel[];
extern SpriteAnim g_MrainBurstAnim;

ModelRenderDesc g_MagicMeteorRock = {g_MrainMeteorRockModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 0, 0, 0), 0};
ModelRenderDesc g_MagicMeteorFlame = {
    g_MrainMeteorFlameModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicRockRotation = {0, 0, 0};
VECTOR g_MagicMeteorScale = {0xA00, 0xA00, 0xA00};
MATRIX g_MagicShadowMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicMeteorShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
SpriteRenderDesc g_MagicBurst = {&g_MrainBurstAnim, {104, 104, 104, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBlastSprite = {&g_MrainBurstAnim, {96, 96, 96, SPRITE_POLY_TRANS}};
BattleSpriteDesc g_MagicGlint = {
    -16, -16, 0, 160, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 488),
};
