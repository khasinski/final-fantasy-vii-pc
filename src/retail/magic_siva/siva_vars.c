//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect siva.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/siva.h"
#include "../magic/work_types.h"

extern s32 g_SivaIceModel[];
extern s32 g_SivaIceModel2[];
extern s32 g_SivaIceModel3[];
extern s32 g_SivaIceModel4[];
extern SpriteAnim g_SivaSnowAnim;
extern s32 g_SivaVeilModel[];
extern s32 g_SivaGlowModel[];
extern s32 g_SivaFlashModel[];
extern SpriteAnim g_SivaSparkleAnim;
extern s32 g_SivaIceShardModel[];
extern SpriteAnim g_SivaBurstAnim;

s32* g_MagicIceModels[ICE_COUNT] = {g_SivaIceModel, g_SivaIceModel2, g_SivaIceModel3, g_SivaIceModel4};
SVECTOR g_MagicSceneRotation = {0, 0, 0};
MATRIX g_MagicScene = {0};
MATRIX g_MagicSpriteMatrix = {0};
s16 g_MagicCameraScript1[] = {
    CAM_RELEASE(CAM_TARGET, 4),
    CAM_RELEASE(CAM_EYE, 4),
    CAM_SET_POS(CAM_EYE, 0, -1500, 10000),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 2000),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_SET_POS(CAM_EYE, 0, -3000, 8000),
    CAM_SET_POS(CAM_TARGET, 0, -4000, 0),
    CAM_DOLLY_TO(CAM_EYE, 45, -1000, -4150, 600),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -3800, 0),
    CAM_HOLD(CAM_EYE, 5),
    CAM_HOLD(CAM_TARGET, 5),
    CAM_SET_POS(CAM_EYE, 0, -6000, 2000),
    CAM_MOVE_TO(CAM_EYE, 25, 1000, -4000, 2000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, -3000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, 1000, -4000, 2000),
    CAM_HOLD(CAM_TARGET, 60),
    CAM_DOLLY_TO(CAM_EYE, 60, -8000, -2000, 5000),
    CAM_SET_POS(CAM_EYE, 0, -4000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, -1800, 0),
    CAM_MOVE_TO(CAM_EYE, 30, 0, -2000, 20000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_SET_POS(CAM_EYE, -3000, -5000, -5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 5000),
    CAM_MOVE_TO(CAM_EYE, 35, -3000, -12000, -12000),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_END,
};
s16 g_MagicCameraScript2[] = {
    CAM_RELEASE(CAM_TARGET, 4),
    CAM_RELEASE(CAM_EYE, 4),
    CAM_SET_POS(CAM_EYE, -12000, -1000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 1000),
    CAM_MOVE_TO(CAM_EYE, 30, -8000, -1000, -1000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_SET_POS(CAM_EYE, -8000, -1000, -1000),
    CAM_SET_POS(CAM_TARGET, 0, -2000, 1000),
    CAM_DOLLY_TO(CAM_EYE, 50, -2000, -3000, -2500),
    CAM_MOVE_TO(CAM_TARGET, 50, 0, -3800, 0),
    CAM_SET_POS(CAM_EYE, -2000, -3000, -2500),
    CAM_MOVE_TO(CAM_EYE, 25, 0, -4000, 2000),
    CAM_SET_POS(CAM_TARGET, 0, -3800, 0),
    CAM_MOVE_TO(CAM_TARGET, 25, 0, -3000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, 0, -4000, 2000),
    CAM_HOLD(CAM_TARGET, 60),
    CAM_DOLLY_TO(CAM_EYE, 60, 6000, -2000, 8000),
    CAM_SET_POS(CAM_EYE, 0, -2000, 4000),
    CAM_SET_POS(CAM_TARGET, 0, -1800, 0),
    CAM_MOVE_TO(CAM_EYE, 30, 0, -500, 20000),
    CAM_MOVE_TO(CAM_TARGET, 30, 0, -800, 0),
    CAM_SET_POS(CAM_EYE, -10000, -5000, -3000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 5000),
    CAM_HOLD(CAM_EYE, 35),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_END,
};
LooseFaceWork* g_MagicShardWork = (LooseFaceWork*)getScratchAddr(192);
MagicForce g_MagicSnowForces[2] = {{FORCE_WIND, 0, {0, 0, 0}, {0, 30, 0}}, {FORCE_END}};
MagicForce g_MagicHandForces[3] = {
    {FORCE_PULL, 0, {0, -2000, 0}, {100, 100, 100}},
    {FORCE_SWIRL, 0, {0, -2000, 0}, {0, -1536, 0}},
    {FORCE_END},
};
MagicForce g_MagicReleaseForces[2] = {{FORCE_WIND, 0, {0, 0, 0}, {0, 100, 800}}, {FORCE_END}};
SpriteRenderDesc g_MagicSnow = {&g_SivaSnowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicSnowVelocity = {0, 0, 0};
SVECTOR* g_MagicSnowWork = (SVECTOR*)getScratchAddr(0);
ModelRenderDesc g_MagicVeil = {g_SivaVeilModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicGlow = {
    g_SivaGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicFlash = {
    g_SivaFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicFlashWork = (ScaleWork*)getScratchAddr(0);
s32 g_MagicSparkleTimer = 0;
SpriteRenderDesc g_MagicSparkle = {&g_SivaSparkleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicIceShard = {g_SivaIceShardModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicIceShardWork = (ModelWork*)getScratchAddr(0);
s32 g_MagicIceShardCursor = 0;
VectorWork* g_MagicReleaseWork = (VectorWork*)getScratchAddr(0);
SVECTOR g_MagicIcePositions[ICE_COUNT] = {{0, 0, 3000}, {2500, 0, 2500}, {-3000, 0, 2000}, {4800, 0, 1200}};
FaceWork* g_MagicFaceWork = (FaceWork*)getScratchAddr(192);
// not used
FaceWork* g_MagicUnusedFaceWork = (FaceWork*)getScratchAddr(192);
ModelRenderDesc g_MagicIce = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
IceWork* g_MagicIceWork = (IceWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicBurst = {&g_SivaBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ScaleWork* g_MagicBurstWork = (ScaleWork*)getScratchAddr(0);
s32 g_MagicBurstCursor = 0;
SVECTOR g_MagicBurstRotation = {-0x200, 0, 0};
VectorWork* g_MagicBurstsWork = (VectorWork*)getScratchAddr(0);
SVECTOR g_MagicSwirlAxis = {0, 0, -0x400};
MATRIX* g_MagicFingerWork = (MATRIX*)getScratchAddr(0);
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedFingerWord = 0;
