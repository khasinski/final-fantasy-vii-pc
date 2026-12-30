//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect ifleet, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/ifleet.h"
#include "../magic/work_types.h"

u32 g_IfleetTexture[33128];
extern s32 g_IfleetGroundBurstModel[];
extern s32 g_IfleetGroundBurstShadowModel[];
extern SVECTOR g_IfleetGroundBurstShape1[];
extern SVECTOR g_IfleetGroundBurstShape2[];
extern SVECTOR g_IfleetGroundBurstShape3[];
extern SVECTOR g_IfleetGroundBurstShape4[];
extern SVECTOR g_IfleetGroundBurstShape5[];
extern SVECTOR g_IfleetGroundBurstShape6[];
extern SVECTOR g_IfleetGroundBurstShape7[];
extern SVECTOR g_IfleetGroundBurstShape8[];
extern SVECTOR g_IfleetGroundBurstShape9[];
extern s32 g_IfleetPillarModel[];
extern s32 g_IfleetShellModel[];
extern s32 g_IfleetShockModel[];
extern s32 g_IfleetChargeModel[];
extern SpriteAnim g_IfleetFlameAnim0;
extern SpriteAnim g_IfleetFlameAnim1;
extern SpriteAnim g_IfleetFlameAnim2;
extern SpriteAnim g_IfleetFlameAnim3;
extern SpriteAnim g_IfleetFlameAnim4;
extern SpriteAnim g_IfleetFlameAnim5;
extern SpriteAnim g_IfleetFlameAnim6;
extern SpriteAnim g_IfleetFlameAnim7;
extern SpriteAnim g_IfleetFlameAnim8;
extern s32 g_IfleetRingModel[];
extern SpriteAnim g_IfleetBreathAnim;

SVECTOR* g_MagicGroundBurstSteps = (SVECTOR*)g_IfleetTexture; // reuses TIM buffer after VRAM upload
SVECTOR g_MagicPlaceAngle = {0, 0, 0};
s16 g_MagicCameraScript1[] = {
    CAM_SET_POS(CAM_EYE, 0, -5000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 13),
    CAM_HOLD(CAM_TARGET, 13),
    CAM_HOLD(CAM_TARGET, 5),
    CAM_HOLD(CAM_EYE, 5),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, -3500, 0),
    CAM_MOVE_TO(CAM_EYE, 25, -1000, -1000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, 2000, -2000, 2000),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_EASE_TO(CAM_EYE, 50, 767, 6000, -2000, 6000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 2000),
    CAM_SET_POS(CAM_EYE, -2000, -10000, -2000),
    CAM_MOVE_TO(CAM_TARGET, 21, 0, 0, 2000),
    CAM_MOVE_TO(CAM_EYE, 21, -2000, -9000, -3000),
    CAM_SET_POS(CAM_EYE, -700, -3500, 1000),
    CAM_SET_POS(CAM_TARGET, 0, -3500, 700),
    CAM_HOLD(CAM_EYE, 29),
    CAM_HOLD(CAM_TARGET, 29),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, -7000, -3000, 1000),
    CAM_HOLD(CAM_TARGET, 18),
    CAM_HOLD(CAM_EYE, 18),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, -6000, -3000, 3000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, 0, 5000),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_MOVE_TO(CAM_TARGET, 20, -1000, 0, 5000),
    CAM_MOVE_TO(CAM_EYE, 20, -12000, -6000, 1000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_END,
};
s16 g_MagicCameraScript2[] = {
    CAM_SET_POS(CAM_EYE, 2500, -5000, 2500),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 13),
    CAM_HOLD(CAM_TARGET, 13),
    CAM_HOLD(CAM_TARGET, 5),
    CAM_HOLD(CAM_EYE, 5),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, -3500, 0),
    CAM_MOVE_TO(CAM_EYE, 25, -6000, -1000, 6000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, -1000, -2000, 2000),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_EASE_TO(CAM_EYE, 50, 767, -4000, 0, 6000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 2000),
    CAM_SET_POS(CAM_EYE, 2000, -10000, -2000),
    CAM_MOVE_TO(CAM_TARGET, 21, 0, 0, 2000),
    CAM_MOVE_TO(CAM_EYE, 21, 2000, -9000, -3000),
    CAM_SET_POS(CAM_EYE, -200, -3500, 1500),
    CAM_SET_POS(CAM_TARGET, 0, -3500, 700),
    CAM_HOLD(CAM_EYE, 29),
    CAM_HOLD(CAM_TARGET, 29),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, -2000, -3000, 1000),
    CAM_HOLD(CAM_TARGET, 18),
    CAM_MOVE_TO(CAM_EYE, 18, -11000, -3000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, -5000, -1000, 7000),
    CAM_MOVE_TO(CAM_TARGET, 20, -1000, 0, 5000),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 0),
    CAM_MOVE_TO(CAM_TARGET, 20, -1000, 0, 5000),
    CAM_MOVE_TO(CAM_EYE, 20, -12000, -2000, -6000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_END,
};
MATRIX g_MagicSpriteMatrix = {0};
ModelRenderDesc g_MagicGroundBurst = {g_IfleetGroundBurstModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicGroundBurstShadow = {
    g_IfleetGroundBurstShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicGroundBurstMat = {IDENTITY_ROTATION, {0, 0, 0}};
SVECTOR* g_MagicGroundBurstShapes[9] = {
    g_IfleetGroundBurstShape1, g_IfleetGroundBurstShape2, g_IfleetGroundBurstShape3,
    g_IfleetGroundBurstShape4, g_IfleetGroundBurstShape5, g_IfleetGroundBurstShape6,
    g_IfleetGroundBurstShape7, g_IfleetGroundBurstShape8, g_IfleetGroundBurstShape9,
};
ModelRenderDesc g_MagicPillarModel = {
    g_IfleetPillarModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicPillarMat = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicShell = {g_IfleetShellModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicShellAngles = {0, 0, 0};
ModelRenderDesc g_MagicShockModel = {
    g_IfleetShockModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicShockMat = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicCharge = {g_IfleetChargeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicChargeMat = {{{-0x300, 0, 0}, {0, 0x300, 0}, {0, 0, -0x300}}, {0, -1000, 0}};
SpriteRenderDesc g_MagicFlameDesc = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicFlameAnims[FLAME_FRAMES] = {
    &g_IfleetFlameAnim0,
    &g_IfleetFlameAnim1,
    &g_IfleetFlameAnim2,
    &g_IfleetFlameAnim3,
    &g_IfleetFlameAnim4,
    &g_IfleetFlameAnim5,
    &g_IfleetFlameAnim6,
    &g_IfleetFlameAnim7,
    &g_IfleetFlameAnim8,
};
MATRIX g_MagicFlameMat = {{{0, 0, 0x1000}, {0, 0x1000, 0}, {-0x1000, 0, 0}}, {0, 0, 0}};
POLY_FT4* g_MagicStripBuffer = (POLY_FT4*)g_IfleetTexture; // reuses TIM buffer after VRAM upload
RECT g_MagicHeatTextureRect = {1022, 255, 2, 1};
// Two black texels with the transparency bit
u32 g_MagicHeatTexture[1] = {0x80008000};
SVECTOR g_MagicIfritPos = {0, 0, 0};
RotTransWork* g_MagicFlightWork = (RotTransWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFireball = {g_IfleetChargeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicFireballAngles = {0x100, 0x800, 0};
VECTOR g_MagicFireballScale = {0x400, 0x400, 0x100};
MATRIX g_MagicFireballMat = {{{0x400, 0, 0}, {0, 0x400, 0}, {0, 0, 0x400}}, {0, -2500, 1500}};
MATRIX* g_MagicFireballView = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicRingModel = {g_IfleetRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
// not used
MATRIX g_MagicUnusedRingMatrix = {0};
MatrixScaleWork* g_MagicRingWork = (MatrixScaleWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicBreath = {&g_IfleetBreathAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR* g_MagicBreathWork = (SVECTOR*)getScratchAddr(0);
SVECTOR g_MagicBreathVelocities[2] = {{-10, 0, -10}, {20, 0, -30}};
SVECTOR g_MagicMouthOffset = {0, 150, 0};
PlaceWork* g_MagicMouthWork = (PlaceWork*)getScratchAddr(0);
