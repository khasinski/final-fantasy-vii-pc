//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect graviga2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/graviga2.h"

extern s32 g_Graviga2TunnelModel[];
extern s32 g_Graviga2DiscModel[];
extern SpriteAnim g_Graviga2LightningAnim;
extern s32 g_Graviga2ShockwaveModel[];

ModelRenderDesc g_MagicTunnel = {
    g_Graviga2TunnelModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicTunnelRotation = {0, 0, 0};
BattleSpriteDesc g_MagicSpark = {
    -24, -24, 0, 0, 47, 47, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 960, 0), PALETTE(3),
};
CVECTOR g_MagicSparkColor = {128, 128, 128, 0};
ModelRenderDesc g_MagicSphere = {g_Graviga2DiscModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 0, 0, 0), 0};
SpriteRenderDesc g_MagicLightning = {&g_Graviga2LightningAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicLightningScale = {0xD00, 0xD00, 0xD00};
VECTOR g_MagicLightningTurned = {-0xD00, -0xD00, 0xD00};
ModelRenderDesc g_MagicShockwave = {
    g_Graviga2ShockwaveModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 0, 0, 0), 0,
};
