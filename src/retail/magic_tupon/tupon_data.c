//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect tupon.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/tupon.h"
#include "../magic/whirlwind.h"

typedef struct TuponFlipWork TuponFlipWork;
typedef struct TuponHoleWork TuponHoleWork;

extern s32 g_TuponSpiralModel[];
extern s32 g_TuponWhirlModel[];
extern s32 g_TuponFlareModel[];
extern SpriteAnim g_TuponCloudAnim0;
extern SpriteAnim g_TuponCloudAnim1;
extern SpriteAnim g_TuponCloudAnim2;
extern SpriteAnim g_TuponCloudAnim3;
extern SpriteAnim g_TuponCloudAnim4;
extern SpriteAnim g_TuponCloudAnim5;
extern SpriteAnim g_TuponCloudAnim6;
extern SpriteAnim g_TuponCloudAnim7;
extern SpriteAnim g_TuponCloudAnim8;
extern SpriteAnim g_TuponCloudAnim9;
extern SpriteAnim g_TuponCloudAnim10;
extern SpriteAnim g_TuponCloudAnim11;
extern SpriteAnim g_TuponCloudAnim12;
extern SpriteAnim g_TuponCloudAnim13;
extern SpriteAnim g_TuponCloudAnim14;
extern SpriteAnim g_TuponCloudAnim15;
extern s32 g_TuponDebrisModel[];
extern s32 g_TuponDebrisModel2[];
extern s32 g_TuponDebrisModel3[];
extern s32 g_TuponSkyDiscModel[];

MATRIX g_MagicPlace = {0};
SVECTOR g_MagicPlaceAngle = {0, 0, 0};
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE};
POLY_FT4 g_MagicMaskPoly = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 127, 224, 0,
    0, 0, 127, 224, TPAGE(2, 1, 0, 256),
    0, 0, 127, 224, 0,
    0, 0, 127, 224,
};
s16 g_MagicCameraScript[] = {
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, 5000, -4000, 5000),
    CAM_HOLD(CAM_TARGET, 4),
    CAM_HOLD(CAM_EYE, 4),
    CAM_MOVE_TO(CAM_TARGET, 70, 0, -2000, 2500),
    CAM_DOLLY_TO(CAM_EYE, 70, 3000, -15000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -4000, 0),
    CAM_SET_POS(CAM_EYE, 0, -4000, 7000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 5),
    CAM_EASE_TO(CAM_EYE, 25, 4, 0, -4000, 17000),
    CAM_SET_POS(CAM_TARGET, 0, -4000, 2000),
    CAM_SET_POS(CAM_EYE, -15000, -3000, 10000),
    CAM_MOVE_TO(CAM_TARGET, 35, 0, -3000, 2000),
    CAM_MOVE_TO(CAM_EYE, 35, -15000, -500, 10000),
    CAM_MOVE_TO(CAM_TARGET, 15, 0, -500, 7000),
    CAM_HOLD(CAM_EYE, 15),
    CAM_MOVE_TO(CAM_TARGET, 50, 0, -3000, 7000),
    CAM_DOLLY_TO(CAM_EYE, 50, -10000, -5000, 25000),
    CAM_SET_POS(CAM_TARGET, 0, -4000, 0),
    CAM_SET_POS(CAM_EYE, -8000, -5000, 8000),
    CAM_MOVE_TO(CAM_TARGET, 30, 0, -3000, 1500),
    CAM_MOVE_TO(CAM_EYE, 30, -8500, -6000, 10000),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_HOLD(CAM_EYE, 35),
    CAM_SET_POS(CAM_TARGET, 0, -10000, 7000),
    CAM_SET_POS(CAM_EYE, -30000, -10000, 7000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_SET_POS(CAM_TARGET, 0, 0, 7000),
    CAM_SET_POS(CAM_EYE, -20000, -5000, 7000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, -20000, 7000),
    CAM_MOVE_TO(CAM_EYE, 25, -10000, -15000, 7000),
    CAM_MOVE_TO(CAM_TARGET, 50, -3000, -20000, 7000),
    CAM_MOVE_TO(CAM_EYE, 50, -10000, 0, 2000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 7000),
    CAM_SET_POS(CAM_EYE, -10000, -5000, 2000),
    CAM_HOLD(CAM_TARGET, CAM_VAR(0)),
    CAM_HOLD(CAM_EYE, CAM_VAR(0)),
    CAM_END,
};
MATRIX g_MagicSpriteMatrix = {0};
TuponFadeEffect* g_MagicFadeSlot = 0;
TILE g_MagicFadeTiles[2] = {
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
s32 g_MagicFadeFlip = 0;
CVECTOR g_MagicFarColors[6] = {
    {144, 144, 0, 0},
    {176, 176, 176, 0},
    {64, 144, 64, 0},
    {64, 64, 64, 0},
    {0, 144, 144, 0},
    {160, 0, 160, 0},
};
ModelRenderDesc g_MagicSpiralModel = {
    g_TuponSpiralModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelWork* g_MagicSpiralWork = (ModelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicWhirlModel = {
    g_TuponWhirlModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicWhirlWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFlareModel = {
    g_TuponFlareModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteAnim* g_MagicCloudFrames[16] = {
    &g_TuponCloudAnim0,
    &g_TuponCloudAnim1,
    &g_TuponCloudAnim2,
    &g_TuponCloudAnim3,
    &g_TuponCloudAnim4,
    &g_TuponCloudAnim5,
    &g_TuponCloudAnim6,
    &g_TuponCloudAnim7,
    &g_TuponCloudAnim8,
    &g_TuponCloudAnim9,
    &g_TuponCloudAnim10,
    &g_TuponCloudAnim11,
    &g_TuponCloudAnim12,
    &g_TuponCloudAnim13,
    &g_TuponCloudAnim14,
    &g_TuponCloudAnim15,
};
SpriteRenderDesc g_MagicCloudSprite = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR* g_MagicCloudPos = (SVECTOR*)getScratchAddr(0);
SVECTOR g_MagicOriginPos = {0, -3300, 2000};
// not used
void* g_MagicUnusedCloudWork = (void*)getScratchAddr(0);
s32 g_MagicTubeFlip = 0;
WhirlwindWork* g_MagicTubeDrawWork = (WhirlwindWork*)getScratchAddr(0);
SVECTOR g_MagicTubeSway = {0, 0, 0};
SVECTOR g_MagicTubeSwayDrift = {0, 0, 0};
// not used
SVECTOR g_MagicUnusedDrift = {500, 0, 0};
WhirlwindSwayWork* g_MagicTubeSwayWork = (WhirlwindSwayWork*)getScratchAddr(0);
// not used
void* g_MagicUnusedTubeWork = (void*)getScratchAddr(0);
MATRIX g_MagicWaveBaseMat = {{{-0x200, 0, 0}, {0, 0, 0x200}, {0, 0x200, 0}}, {0, -875, 0x2000}};
MATRIX g_MagicWaveMat = {IDENTITY_ROTATION, {0, 0, 0}};
RECT g_MagicWaveRect = {896, 0, 128, 127};
ModelRenderDesc g_MagicDebrisModel = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicDebrisModels[3] = {g_TuponDebrisModel, g_TuponDebrisModel2, g_TuponDebrisModel3};
ModelWork* g_MagicDebrisWork = (ModelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicSkyDiscModel = {
    g_TuponSkyDiscModel, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSkyDiscMat = {{{0x4000, 0, 0}, {0, 0x4000, 0}, {0, 0, 0x4000}}, {0, SKY_HEIGHT, SUMMON_DISTANCE}};
MATRIX* g_MagicSkyDiscWork = (MATRIX*)getScratchAddr(0);
TuponFlipWork* g_MagicFlipWork = (TuponFlipWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicSmokeDescA = {&g_MagicSmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSmokeDescB = {&g_MagicSmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelWork* g_MagicFallWork = (ModelWork*)getScratchAddr(0);
s32 g_MagicHoleCount = 0;
TuponHoleWork* g_MagicHoleWork = (TuponHoleWork*)getScratchAddr(0);
ProjectWork* g_MagicGrainWork = (ProjectWork*)getScratchAddr(0);
// not used
SVECTOR g_MagicUnusedPos = {0, -3000, 0};
ModelRenderDesc g_MagicBoneDesc = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32 g_MagicBoneOtFlip = 0;
OT_TYPE g_MagicBoneOts[2][0x1000]; // the original has them in g_MagicTextures
MATRIX* g_MagicBoneWork = (MATRIX*)getScratchAddr(0);
SVECTOR g_MagicPassAngles = {0, 0, 0};
s32 g_MagicPassAnimPos = 0;
SVECTOR g_MagicPassStart = {7000, 1500, 20000};
SVECTOR g_MagicPassMiddle = {0, 1800, 20000};
SVECTOR g_MagicPassEnd = {-8000, 2100, 20000};
TILE g_MagicSkyTiles[2] = {
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
CVECTOR g_MagicSkyColor = {0, 0, 0, PRIM_TILE | PRIM_TRANS};
s32 g_MagicSkyFlip = 0;
SVECTOR g_MagicFlarePosA = {-400, -4400, 400};
SVECTOR g_MagicFlarePosB = {400, -4400, 400};
// Unused development path for the archive requested by the effect.
char g_MagicTupon1LzsPath[] = "x:/master/battle/data/magic/read/tupon1.lzs";
// not used
RECT g_MagicUnusedArea = {896, 0, 128, 127};
// not used
MATRIX g_MagicUnusedMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
