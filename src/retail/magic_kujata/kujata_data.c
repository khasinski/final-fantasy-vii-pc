//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect kujata, after its pictures, models and animations.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/kujata.h"

extern SpriteAnim g_KujataSmokeAnim0;
extern SpriteAnim g_KujataSmokeAnim1;
extern SpriteAnim g_KujataSmokeAnim2;
extern SpriteAnim g_KujataSmokeAnim3;
extern SpriteAnim g_KujataSmokeAnim4;
extern SpriteAnim g_KujataSmokeAnim5;
extern SpriteAnim g_KujataSmokeAnim6;
extern SpriteAnim g_KujataSmokeAnim7;
extern SpriteAnim g_KujataSmokeAnim8;
extern SpriteAnim g_KujataSmokeAnim9;
extern SpriteAnim g_KujataSmokeAnim10;
extern SpriteAnim g_KujataSmokeAnim11;
extern SpriteAnim g_KujataSmokeAnim12;
extern SpriteAnim g_KujataSmokeAnim13;
extern SpriteAnim g_KujataSmokeAnim14;
extern SpriteAnim g_KujataSmokeAnim15;
extern s32 g_KujataFlashModel[];
extern s32 g_KujataIceRayModel[];
extern s32 g_KujataWhirlModel[];
extern s32 g_KujataPillarModel[];
extern s32 g_KujataDomeModel[];
extern s32 g_KujataDomeRingModel[];
extern s32 g_KujataRayModel[];

SpriteAnim* g_MagicSmokeFrames[KUJATA_SMOKE_FRAMES] = {
    &g_KujataSmokeAnim0,
    &g_KujataSmokeAnim1,
    &g_KujataSmokeAnim2,
    &g_KujataSmokeAnim3,
    &g_KujataSmokeAnim4,
    &g_KujataSmokeAnim5,
    &g_KujataSmokeAnim6,
    &g_KujataSmokeAnim7,
    &g_KujataSmokeAnim8,
    &g_KujataSmokeAnim9,
    &g_KujataSmokeAnim10,
    &g_KujataSmokeAnim11,
    &g_KujataSmokeAnim12,
    &g_KujataSmokeAnim13,
    &g_KujataSmokeAnim14,
    &g_KujataSmokeAnim15,
};
MATRIX g_MagicPlace = {0};
SVECTOR g_MagicPlaceAngle = {0, 0, 0};
ModelRenderDesc g_MagicCrystalModel = {g_MagicCrystalData, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicCrystalBase = {IDENTITY_ROTATION, {0, 0, 0}};
MATRIX g_MagicSpriteMatrix = {0};
SpriteRenderDesc g_MagicShardGlint = {&g_KujataSmokeAnim0, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicStageModel = {NULL, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicShadowModel = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, 0, 0};
MATRIX g_MagicShadowMat = {{{0x4000, 0, 0}, {0, 0, 0}, {0, 0, 0x6000}}, {0, 0, 0}};
// not used
POLY_FT4 g_MagicUnusedMaskQuad = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    64, 64, 127, 243, 0,
    192, 64, 127, 243, TPAGE(2, 1, 0, 256),
    64, 192, 127, 243, 0,
    192, 192, 127, 243,
};
s16 g_MagicCamScriptB[] = {
    CAM_SET_POS(CAM_TARGET, 0, -10000, 0),
    CAM_SET_POS(CAM_EYE, 0, 0, -2000),
    CAM_HOLD(CAM_TARGET, 9),
    CAM_HOLD(CAM_EYE, 9),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -500, 0),
    CAM_MOVE_TO(CAM_EYE, 10, 0, -3000, -10000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 0, -3000, -10000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 30, 10000, -1000, -5000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 10000, -1000, -5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, 8000, -15000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 8000, -15000, 15000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, 5000, -15000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 5000, -15000, 15000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, 6000, -20000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 6000, -20000, 15000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, -3000, -8000, -20000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, -3000, -8000, -20000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, -5000, -3000, -14000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, -5000, -3000, -14000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 30, -4000, -1000, -13000),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, 0, -5000),
    CAM_DOLLY_TO(CAM_EYE, 25, -2000, -3000, 12000),
    CAM_HOLD(CAM_TARGET, 25),
    CAM_HOLD(CAM_EYE, 25),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, -2000, -3000, 12000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, -4000, -6000, 16000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, -4000),
    CAM_SET_POS(CAM_EYE, -5000, 0, 5000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -8000, -5000, -14000),
    CAM_HOLD(CAM_TARGET, 45),
    CAM_HOLD(CAM_EYE, 45),
    CAM_SET_POS(CAM_TARGET, 0, 0, -4000),
    CAM_SET_POS(CAM_EYE, -10000, -8000, 12000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_END,
};
s16 g_MagicCamScriptA[] = {
    CAM_SET_POS(CAM_TARGET, 0, -10000, 0),
    CAM_SET_POS(CAM_EYE, 0, 0, -2000),
    CAM_HOLD(CAM_TARGET, 9),
    CAM_HOLD(CAM_EYE, 9),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -500, 0),
    CAM_MOVE_TO(CAM_EYE, 10, 0, -8000, 12000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 0, -8000, 12000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 30, 8000, -4000, 4000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 10000, -4000, 5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, 8000, -13000, -20000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 8000, -13000, -20000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, 5000, -15000, -20000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 5000, -15000, -20000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, 2000, -5000, -20000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 2000, -5000, -20000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, 0, -20000, -20000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, 0, -20000, -20000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, -3000, -15000, -15000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_SET_POS(CAM_EYE, -3000, -15000, -15000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 30, -5000, -5000, -10000),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, 0, -5000),
    CAM_DOLLY_TO(CAM_EYE, 25, -5000, -3000, 15000),
    CAM_HOLD(CAM_TARGET, 25),
    CAM_MOVE_TO(CAM_EYE, 25, -8000, -3000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, -8000, -3000, 5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_EYE, 15, -5000, -3000, 18000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, -4000),
    CAM_SET_POS(CAM_EYE, -8000, 0, -2000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -4000, -2500, 11000),
    CAM_HOLD(CAM_TARGET, 45),
    CAM_HOLD(CAM_EYE, 45),
    CAM_SET_POS(CAM_TARGET, 0, 0, -4000),
    CAM_SET_POS(CAM_EYE, 10000, -8000, 12000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_END,
};
s32 g_MagicLightningNodeCount = 0;
s32 g_MagicLightningSwayCount = 0;
SpriteRenderDesc g_MagicSparkDesc = {
    &g_MagicSparkFrames, {128, 128, 128, SPRITE_POLY_TRANS}, SPRITE_CLUT_BIAS, 20 << 6,
};
// not used
SpriteRenderDesc g_MagicUnusedSpark = {
    &g_MagicSparkFrames, {128, 128, 128, SPRITE_POLY_TRANS}, SPRITE_CLUT_BIAS, 20 << 6,
};
// not used
s32 g_MagicUnusedLightning = 0;
// The corners of the pictures of the lightning
KujataQuadUv g_MagicLightningUv[32] = {
    {UV(0, 0), UV(63, 0), UV(0, 63), UV(63, 63)},
    {UV(64, 0), UV(127, 0), UV(64, 63), UV(127, 63)},
    {UV(128, 0), UV(191, 0), UV(128, 63), UV(191, 63)},
    {UV(192, 0), UV(255, 0), UV(192, 63), UV(255, 63)},
    {UV(63, 0), UV(1, 0), UV(63, 63), UV(1, 63)},
    {UV(127, 0), UV(65, 0), UV(127, 63), UV(65, 63)},
    {UV(191, 0), UV(129, 0), UV(191, 63), UV(129, 63)},
    {UV(255, 0), UV(193, 0), UV(255, 63), UV(193, 63)},
    {UV(0, 63), UV(63, 63), UV(0, 1), UV(63, 1)},
    {UV(64, 63), UV(127, 63), UV(64, 1), UV(127, 1)},
    {UV(128, 63), UV(191, 63), UV(128, 1), UV(191, 1)},
    {UV(192, 63), UV(255, 63), UV(192, 1), UV(255, 1)},
    {UV(63, 63), UV(1, 63), UV(63, 1), UV(1, 1)},
    {UV(127, 63), UV(65, 63), UV(127, 1), UV(65, 1)},
    {UV(191, 63), UV(129, 63), UV(191, 1), UV(129, 1)},
    {UV(255, 63), UV(193, 63), UV(255, 1), UV(193, 1)},
    {UV(0, 64), UV(63, 64), UV(0, 127), UV(63, 127)},
    {UV(64, 64), UV(127, 64), UV(64, 127), UV(127, 127)},
    {UV(128, 64), UV(191, 64), UV(128, 127), UV(191, 127)},
    {UV(192, 64), UV(255, 64), UV(192, 127), UV(255, 127)},
    {UV(0, 64), UV(63, 64), UV(0, 127), UV(63, 127)},
    {UV(64, 64), UV(127, 64), UV(64, 127), UV(127, 127)},
    {UV(128, 64), UV(191, 64), UV(128, 127), UV(191, 127)},
    {UV(192, 64), UV(255, 64), UV(192, 127), UV(255, 127)},
    {UV(0, 64), UV(63, 64), UV(0, 127), UV(63, 127)},
    {UV(64, 64), UV(127, 64), UV(64, 127), UV(127, 127)},
    {UV(128, 64), UV(191, 64), UV(128, 127), UV(191, 127)},
    {UV(192, 64), UV(255, 64), UV(192, 127), UV(255, 127)},
    {UV(0, 64), UV(63, 64), UV(0, 127), UV(63, 127)},
    {UV(64, 64), UV(127, 64), UV(64, 127), UV(127, 127)},
    {UV(128, 64), UV(191, 64), UV(128, 127), UV(191, 127)},
    {UV(192, 64), UV(255, 64), UV(192, 127), UV(255, 127)},
};
KujataQuadWork* g_MagicLightningQuad = (KujataQuadWork*)getScratchAddr(0);
VectorTurnWork* g_MagicLightningTurn = (VectorTurnWork*)getScratchAddr(0);
u16 g_MagicShardUvBase[4][3] = {
    {UV(0, 0), UV(63, 0), UV(32, 32)},
    {UV(0, 63), UV(0, 0), UV(32, 32)},
    {UV(63, 0), UV(63, 63), UV(32, 32)},
    {UV(63, 63), UV(0, 63), UV(32, 32)},
};
KujataCrystalWork* g_MagicGatherWork = (KujataCrystalWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFlashModel = {
    g_KujataFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicFlashMat = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0x200}};
FaceWork* g_MagicNormalWork = (FaceWork*)getScratchAddr(0);
KujataCrystalWork* g_MagicCrystalWork = (KujataCrystalWork*)getScratchAddr(0);
ModelRenderDesc g_MagicIceRayModel = {
    g_KujataIceRayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicIceRayWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicIceBurstModel = {
    g_KujataFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicGatheringGlint = {&g_KujataSmokeAnim0, {128, 128, 128, SPRITE_POLY_TRANS}};
KujataGlintWork* g_MagicGlintWork = (KujataGlintWork*)getScratchAddr(0);
ModelRenderDesc g_MagicWhirlModel = {
    g_KujataWhirlModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicWhirlWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPillarModel = {
    g_KujataPillarModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicPillarWork = (ScaleWork*)getScratchAddr(0);
s32 g_MagicSmokeNext = 0;
// not used
s32 g_MagicUnusedSmoke = 0;
KujataSmokeWork* g_MagicSmokeWork = (KujataSmokeWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicFlame = {&g_KujataSmokeAnim0, {128, 128, 128, SPRITE_POLY_TRANS}};
KujataFlameWork* g_MagicFlameWork = (KujataFlameWork*)getScratchAddr(0);
ModelRenderDesc g_MagicDomeModel = {
    g_KujataDomeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicDomeRingModel = {
    g_KujataDomeRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicDomeMatA = {IDENTITY_ROTATION, {0, 0, KUJATA_SUMMON_Z}};
MATRIX g_MagicDomeMatB = {IDENTITY_ROTATION, {0, 0, KUJATA_SUMMON_Z}};
MATRIX g_MagicDomeRingMat = {IDENTITY_ROTATION, {0, 0, KUJATA_SUMMON_Z}};
ScaleWork* g_MagicDomeWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicRayModel = {
    g_KujataRayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicRayWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFireFlashModel = {
    g_KujataFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
KujataWaveGrid* g_MagicWaveGrid = (KujataWaveGrid*)g_MagicTimData; // reuses TIM buffer after VRAM upload
MATRIX g_MagicWaveBaseMat = {{{0x400, 0, 0}, {0, 0, -0x400}, {0, 0x400, 0}}, {0, -1250, 0x3000}};
MATRIX g_MagicWaveMat = {IDENTITY_ROTATION, {0, 0, 0}};
RECT g_MagicWaveRect = {768, 0, 256, 256};
s32 g_MagicWaveQuadPage = 0;
CVECTOR g_MagicWaveColor = {128, 128, 128, 0};
ProjectWork* g_MagicWaveWork = (ProjectWork*)getScratchAddr(0);
KujataFloatWork* g_MagicFloatWork = (KujataFloatWork*)getScratchAddr(0);
ModelRenderDesc g_MagicSummonShadowModel = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicSummonShadowMat = {{{0x4000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x6000}}, {0, 0, KUJATA_SUMMON_Z}};
MATRIX* g_MagicSummonShadowWork = (MATRIX*)getScratchAddr(0);
CVECTOR g_MagicStageColors[3] = {{0, 48, 128, 0}, {128, 0, 0, 0}, {0, 0, 0, 0}};
SVECTOR g_MagicBodyStart = {0, 0, KUJATA_SUMMON_Z};
RotTransWork* g_MagicBodyStartWork = (RotTransWork*)getScratchAddr(0);
// Unused source image path. The effect requests KUJATA1.LZS on disc.
char g_MagicKujata2TimPath[] = "j:/data/kujata/kujata2.tim";
