//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect cosmo, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/cosmo.h"

extern SpriteAnim g_CosmoBattleImpactAnim;
extern SpriteAnim g_CosmoGlintAnim;
extern s32 g_CosmoRockModel1[];
extern s32 g_CosmoRockModel2[];
extern s32 g_CosmoRockModel3[];
extern s32 g_CosmoRockModel4[];
extern s32 g_CosmoBurstModel[];
extern s32 g_CosmoShockwaveModel[];
extern s32 g_CosmoBeamGlowModel1[];
extern s32 g_CosmoBeamGlowModel2[];
extern s32 g_CosmoBeamGlowModel3[];
extern s32 g_CosmoBeamGlowModel4[];
extern s32 g_CosmoBeamGlowModel5[];
extern s32 g_CosmoBeamGlowModel6[];
extern s32 g_CosmoBeamGlowModel7[];
extern s32 g_CosmoBeamGlowModel8[];
extern s32 g_CosmoPillarModel1[];
extern s32 g_CosmoPillarModel2[];
extern s32 g_CosmoPillarModel3[];
extern s32 g_CosmoPillarModel4[];
extern s32 g_CosmoPillarModel5[];
extern s32 g_CosmoPillarModel6[];
extern s32 g_CosmoPillarModel7[];
extern s32 g_CosmoPillarModel8[];
extern s32 g_CosmoStreakModel[];
extern SpriteAnim g_CosmoOrbHaloAnim;
extern SpriteAnim g_CosmoSparkAnim;
extern s32 g_CosmoRingModel[];

s16 g_MagicFlashRed = 240;
s16 g_MagicFlashGreen = 240;
s16 g_MagicFlashBlue = 240;
SpriteRenderDesc g_MagicBattleImpact = {&g_CosmoBattleImpactAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicGlint = {&g_CosmoGlintAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicRock = {0, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicRockModels[4] = {g_CosmoRockModel1, g_CosmoRockModel2, g_CosmoRockModel3, g_CosmoRockModel4};
SVECTOR g_MagicBurstRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBurstModel = {
    g_CosmoBurstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicShockwaveRotation = {0, 0, 0};
ModelRenderDesc g_MagicShockwave = {
    g_CosmoShockwaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicBeamLevel = 8;
ModelRenderDesc g_MagicBeam = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBeamRotation = {-0x400, 0, 0};
s32* g_MagicBeamGlowModels[8] = {
    g_CosmoBeamGlowModel1, g_CosmoBeamGlowModel2, g_CosmoBeamGlowModel3, g_CosmoBeamGlowModel4, g_CosmoBeamGlowModel5,
    g_CosmoBeamGlowModel6, g_CosmoBeamGlowModel7, g_CosmoBeamGlowModel8,
};
ModelRenderDesc g_MagicPillar = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicPillarRotation = {0, 0, 0};
s32* g_MagicPillarModels[8] = {
    g_CosmoPillarModel1, g_CosmoPillarModel2, g_CosmoPillarModel3, g_CosmoPillarModel4, g_CosmoPillarModel5,
    g_CosmoPillarModel6, g_CosmoPillarModel7, g_CosmoPillarModel8,
};
ModelRenderDesc g_MagicStreak = {
    g_CosmoStreakModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicStreakScale = {0x3000, 0x3000, 0x3000};
SVECTOR g_MagicStreakRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicOrb = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicOrbHalo = {&g_CosmoOrbHaloAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicOrbRotation = {0, 0, 0};
s16 g_MagicOrbScale = 0x400;
SpriteRenderDesc g_MagicSpark = {&g_CosmoSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicSparkScale = 0x400;
ModelRenderDesc g_MagicRing = {
    g_CosmoRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
// not used
SpriteRenderDesc g_MagicUnusedSprite = {&g_CosmoSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicRingSpin = {0x400, 0, 0};
VECTOR g_MagicRingOuterScale = {0xA00, 0xA00, 0xA00};
s16 g_MagicRingLevel = 0;
