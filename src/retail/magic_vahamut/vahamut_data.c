//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect vahamut, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/vahamut.h"
#include "../magic/camera_script.h"
#include "../magic/work_types.h"

typedef struct MagicBeamWork MagicBeamWork; // of vahamut_beam.c
typedef struct MagicHaloWork MagicHaloWork; // of vahamut_beam.c

extern s32 g_VahamutSkyModel[];
extern s32 g_VahamutGlowModel[];
extern s32 g_VahamutRingModel[];
extern s32 g_VahamutBurstSphereModel[];
extern SpriteAnim g_VahamutBlastAnim0;
extern SpriteAnim g_VahamutBlastAnim1;
extern SpriteAnim g_VahamutBlastAnim2;
extern SpriteAnim g_VahamutBlastAnim3;
extern SpriteAnim g_VahamutBlastAnim4;
extern SpriteAnim g_VahamutBlastAnim5;
extern SpriteAnim g_VahamutBlastAnim6;
extern SpriteAnim g_VahamutBlastAnim7;
extern SpriteAnim g_VahamutBlastAnim8;
extern SpriteAnim g_VahamutBlastAnim9;
extern SpriteAnim g_VahamutBlastAnim10;
extern SpriteAnim g_VahamutBlastAnim11;
extern SpriteAnim g_VahamutBlastAnim12;
extern SpriteAnim g_VahamutBlastAnim13;
extern SpriteAnim g_VahamutBlastAnim14;
extern SpriteAnim g_VahamutBlastAnim15;
extern s32 g_VahamutChargeModel[];
extern s32 g_VahamutPillarModel[];
extern s32 g_VahamutStormModel[];
extern s32 g_VahamutHaloModel[];
extern s32 g_VahamutBeamHeadModel[];
extern s32 g_VahamutBeamModel[];

SVECTOR g_MagicPlaceAngle = {0, 0, 0};
MATRIX g_MagicPlace = {0};
MATRIX g_MagicSpriteMatrix = {0};
s16 g_MagicPathA[] = {
    CAM_SET_POS(CAM_EYE, -5000, -1000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_MOVE_TO(CAM_EYE, 9, -5000, -2000, 0),
    CAM_MOVE_TO(CAM_TARGET, 9, 0, -5000, 0),
    CAM_SET_POS(CAM_EYE, -7000, -16000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -19500, 0),
    CAM_MOVE_TO(CAM_EYE, 75, -9000, -14000, 0),
    CAM_HOLD(CAM_TARGET, 75),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_PROJECTION(0, 256),
    CAM_SET_POS(CAM_TARGET, 0, -20000, -300),
    CAM_SET_POS(CAM_EYE, 0, -5000, -200),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -5000, -400),
    CAM_MOVE_TO(CAM_EYE, 45, 0, 0, -100),
    CAM_MOVE_TO(CAM_TARGET, 15, 0, -4500, 0),
    CAM_DOLLY_TO(CAM_EYE, 15, 0, -6000, 5000),
    CAM_MOVE_TO(CAM_TARGET, 55, 0, -8800, 0),
    CAM_DOLLY_TO(CAM_EYE, 55, 0, -9000, 2000),
    CAM_PROJECTION(0, 512),
    CAM_SET_POS(CAM_EYE, 2000, -15000, -2000),
    CAM_SET_POS(CAM_TARGET, 0, -2500, 5000),
    CAM_DOLLY_TO(CAM_EYE, 35, -3000, -8500, 2000),
    CAM_MOVE_TO(CAM_TARGET, 35, 0, -9000, 1500),
    CAM_SET_POS(CAM_EYE, -3000, -8500, 2000),
    CAM_SET_POS(CAM_TARGET, 0, -9000, 1500),
    CAM_HOLD(CAM_EYE, 50),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_MOVE_TO(CAM_EYE, 10, -10000, -4000, 10000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -3500, 6000),
    CAM_SET_POS(CAM_EYE, 0, 1000, 14000),
    CAM_SET_POS(CAM_TARGET, 0, -1800, 10000),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, -1000, -2000, -1000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 10000),
    CAM_MOVE_TO(CAM_EYE, 15, -11000, -10000, -5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_END,
};
s16 g_MagicPathB[] = {
    CAM_SET_POS(CAM_EYE, -5000, -1000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_MOVE_TO(CAM_EYE, 9, -5000, -2000, 0),
    CAM_MOVE_TO(CAM_TARGET, 9, 0, -5000, 0),
    CAM_SET_POS(CAM_EYE, 9000, -15000, 0),
    CAM_SET_POS(CAM_TARGET, 0, -19500, 0),
    CAM_HOLD(CAM_EYE, 75),
    CAM_HOLD(CAM_TARGET, 75),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_PROJECTION(0, 256),
    CAM_SET_POS(CAM_TARGET, 0, -20000, 0),
    CAM_SET_POS(CAM_EYE, 0, -8000, 5000),
    CAM_MOVE_TO(CAM_TARGET, 50, 0, -4000, 1000),
    CAM_MOVE_TO(CAM_EYE, 50, -4000, -4000, 5000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -4000, 1000),
    CAM_DOLLY_TO(CAM_EYE, 10, -3000, -3500, 4000),
    CAM_MOVE_TO(CAM_TARGET, 55, 0, -8800, 1000),
    CAM_DOLLY_TO(CAM_EYE, 55, -2000, -9000, 2300),
    CAM_PROJECTION(0, 512),
    CAM_SET_POS(CAM_EYE, -4000, -6000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -7500, 5000),
    CAM_MOVE_TO(CAM_EYE, 35, 4000, -6000, 15000),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_SET_POS(CAM_EYE, 1500, -8500, 1500),
    CAM_SET_POS(CAM_TARGET, 0, -8500, 1500),
    CAM_MOVE_TO(CAM_EYE, 50, 3000, -8000, 5000),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_MOVE_TO(CAM_EYE, 10, 4000, -4000, 10000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -3500, 6000),
    CAM_SET_POS(CAM_EYE, 4000, -4000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, -3500, 6000),
    CAM_MOVE_TO(CAM_EYE, 10, 4500, -2000, -1000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, 0, 10000),
    CAM_SET_POS(CAM_EYE, 4500, -2000, -1000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 10000),
    CAM_MOVE_TO(CAM_EYE, 15, 5000, -6000, -6000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_END,
};
ModelRenderDesc g_MagicSky = {g_VahamutSkyModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicSkyAngle = {0, 0, 0};
ModelRenderDesc g_MagicGlow = {
    g_VahamutGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicRing = {g_VahamutRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicBurstSphere = {
    g_VahamutBurstSphereModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelWork* g_MagicBurstSphereWork = (ModelWork*)getScratchAddr(0);
SpriteAnim* g_MagicBlastFrames[] = {
    &g_VahamutBlastAnim0,
    &g_VahamutBlastAnim1,
    &g_VahamutBlastAnim2,
    &g_VahamutBlastAnim3,
    &g_VahamutBlastAnim4,
    &g_VahamutBlastAnim5,
    &g_VahamutBlastAnim6,
    &g_VahamutBlastAnim7,
    &g_VahamutBlastAnim8,
    &g_VahamutBlastAnim9,
    &g_VahamutBlastAnim10,
    &g_VahamutBlastAnim11,
    &g_VahamutBlastAnim12,
    &g_VahamutBlastAnim13,
    &g_VahamutBlastAnim14,
    &g_VahamutBlastAnim15,
};
SpriteRenderDesc g_MagicBlast = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicCharge = {
    g_VahamutChargeModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
LineWork* g_MagicLineWork = (LineWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPillar = {g_VahamutPillarModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicStorm = {g_VahamutStormModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicPillarAngle = {0, 0, 0};
MATRIX g_MagicStormMatrix = {{{0x1C00, 0, 0}, {0, 0x1C00, 0}, {0, 0, 0x1C00}}, {0, 0, 0}};
VECTOR g_MagicPillarScale = {0x1C00, 0x1C00, 0x1C00};
s32 g_MagicStormFlicker = 0;
ModelRenderDesc g_MagicHalo = {g_VahamutHaloModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicHaloPlace = {IDENTITY_ROTATION, {0, 0, 0}};
MagicHaloWork* g_MagicHaloWork = (MagicHaloWork*)getScratchAddr(0);
ModelRenderDesc g_MagicBeamHead = {
    g_VahamutBeamHeadModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicBeam = {g_VahamutBeamModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicBeamPlace = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, -8300, 2000}};
MATRIX g_MagicBeamHeadPlace = {IDENTITY_ROTATION, {0, 0, 0}};
VECTOR g_MagicBeamHeadScale = {80, 80, 80};
VECTOR g_MagicBeamScale = {0x700, 0x700, 0x700};
MagicBeamWork* g_MagicBeamWork = (MagicBeamWork*)getScratchAddr(0);
// not used
SVECTOR g_MagicUnusedPos = {0, 220, -600};
// not used
void* g_MagicUnusedWork = (void*)getScratchAddr(0);
SVECTOR g_MagicSummonPos = {0, -27500, 0};
SVECTOR* g_MagicSummonWork = (SVECTOR*)getScratchAddr(0);
