//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hyper, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/hyper.h"

extern SpriteAnim g_HyperBattleImpactAnim;
extern SpriteAnim g_HyperPuffAnim;
extern s32 g_HyperRingModel[];
extern s32 g_HyperRingModel1[];
extern s32 g_HyperPetalModel[];
extern s32 g_HyperShardsModel[];
extern SpriteAnim g_HyperUnusedAnim;
extern s32 g_HyperTrailModel[];

SpriteRenderDesc g_MagicBattleImpact = {&g_HyperBattleImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuff = {&g_HyperPuffAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicRingAngles = {0, 0, 0};
ModelRenderDesc g_MagicRing = {
    g_HyperRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s32* g_MagicRingModels[2] = {g_HyperRingModel, g_HyperRingModel1};
ModelRenderDesc g_MagicPetal = {
    g_HyperPetalModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicPetalScale = {6000, 0x6000, 0x6000};
ModelRenderDesc g_MagicShards = {g_HyperShardsModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
VECTOR g_MagicShardsScale = {0x3000, 0x3000, 0x3000};
SVECTOR g_MagicShardsAngles = {0, 0, 0};
VECTOR g_MagicShellScale = {0, 0, 0};
SVECTOR g_MagicShellAngles = {0, 0, 0};
ModelRenderDesc g_MagicShell = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
// not used
SpriteRenderDesc g_MagicUnusedSprite = {&g_HyperUnusedAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicTrailScale = {0x2000, 0x2000, 0x2000};
SVECTOR g_MagicTrailAngles = {0x400, 0, 0};
ModelRenderDesc g_MagicTrail = {
    g_HyperTrailModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicRingHeights[3] = {-600, -400, -800};
