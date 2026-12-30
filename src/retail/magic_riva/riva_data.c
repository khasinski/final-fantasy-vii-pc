//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect riva.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/riva.h"

extern s32 g_RivaSeaModel[];
extern s32 g_RivaWaveModel[];
extern s32 g_RivaWaveBackModel[];
extern s32 g_RivaTidalWaveModel[];
extern SpriteAnim g_RivaSprayAnim;

s16 g_MagicCameraScript2[] = {
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_SET_POS(CAM_EYE, -2000, -500, 15000),
    CAM_HOLD(CAM_TARGET, 74),
    CAM_HOLD(CAM_EYE, 74),
    CAM_SET_POS(CAM_TARGET, 0, -2400, 1500),
    CAM_SET_POS(CAM_EYE, -1000, -2500, 4500),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 2500),
    CAM_SET_POS(CAM_EYE, -10000, -2000, -2000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_ATTACH(CAM_TARGET, EFFECT_MODEL_SLOT, 8),
    CAM_ATTACH(CAM_EYE, EFFECT_MODEL_SLOT, 8),
    CAM_SET_POS(CAM_TARGET, 0, 300, 0),
    CAM_SET_POS(CAM_EYE, -10000, 300, 0),
    CAM_HOLD(CAM_TARGET, 45),
    CAM_DOLLY_TO(CAM_EYE, 30, -1000, 300, 3000),
    CAM_HOLD(CAM_EYE, 15),
    CAM_DETACH(CAM_TARGET),
    CAM_DETACH(CAM_EYE),
    CAM_SET_POS(CAM_TARGET, 0, -1000, -5000),
    CAM_SET_POS(CAM_EYE, 0, -400, 15000),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -2000, 0),
    CAM_MOVE_TO(CAM_EYE, 45, 0, -400, 15000),
    CAM_SET_POS(CAM_TARGET, -1000, 0, 3000),
    CAM_SET_POS(CAM_EYE, -3000, -3000, -2000),
    CAM_HOLD(CAM_TARGET, 27),
    CAM_MOVE_TO(CAM_EYE, 27, -15000, -10000, 0),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_HOLD(CAM_EYE, 35),
    CAM_END,
};
s16 g_MagicCameraScript1[] = {
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_SET_POS(CAM_EYE, 2000, -1000, 5000),
    CAM_HOLD(CAM_TARGET, 74),
    CAM_MOVE_TO(CAM_EYE, 74, 4000, -500, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -2400, 1500),
    CAM_SET_POS(CAM_EYE, 3000, -600, 2500),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 2500),
    CAM_SET_POS(CAM_EYE, -5000, -500, -10000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_ATTACH(CAM_TARGET, EFFECT_MODEL_SLOT, 8),
    CAM_ATTACH(CAM_EYE, EFFECT_MODEL_SLOT, 8),
    CAM_SET_POS(CAM_TARGET, 0, 300, 0),
    CAM_SET_POS(CAM_EYE, 10000, 300, 0),
    CAM_HOLD(CAM_TARGET, 45),
    CAM_DOLLY_TO(CAM_EYE, 30, 3000, 300, 2000),
    CAM_HOLD(CAM_EYE, 15),
    CAM_DETACH(CAM_TARGET),
    CAM_DETACH(CAM_EYE),
    CAM_SET_POS(CAM_TARGET, 0, -1000, -5000),
    CAM_SET_POS(CAM_EYE, -1000, -400, 15000),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -2000, 0),
    CAM_MOVE_TO(CAM_EYE, 45, 1000, -400, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 2000),
    CAM_SET_POS(CAM_EYE, 2000, -1500, 8000),
    CAM_MOVE_TO(CAM_TARGET, 27, 0, -500, 6000),
    CAM_MOVE_TO(CAM_EYE, 27, -2000, -15000, 19000),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_HOLD(CAM_EYE, 35),
    CAM_END,
};
MATRIX g_MagicSpriteMatrix = {0};
SVECTOR g_MagicSphereRotation1 = {0, 0, 0};
SVECTOR g_MagicSphereRotation2 = {0, 0, 0};
ModelRenderDesc g_MagicSphere = {g_MagicSphereModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
MovedModelRenderDesc g_MagicBurst = {
    {g_MagicSphereModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 255, TPAGE(0, 1, 0, 0), 0}, g_MagicFaceOffsets,
};
BattleSpriteDesc g_MagicDroplet = {
    -24, -24, 128, 0, 48, 48, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(3),
};
MATRIX g_MagicDropletMatrix = {0};
BattleSpriteDesc g_MagicSplash = {
    -24, -24, 128, 0, 48, 48, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(3),
};
MATRIX g_MagicSplashMatrix = {0};
ModelRenderDesc g_MagicSea = {g_RivaSeaModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSeaMatrix = {IDENTITY_ROTATION, {0, -200, 0}};
ModelRenderDesc g_MagicWave = {g_RivaWaveModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicWaveBack = {g_RivaWaveBackModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicWaveRotation1 = {0, 0, 0};
SVECTOR g_MagicWaveRotation2 = {0, 0, 0};
SVECTOR g_MagicWaveOrigin = {0, 0, 0};
ModelRenderDesc g_MagicTidalWave = {
    g_RivaTidalWaveModel, MODEL_PRIM_TPAGE | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicTidalRotation = {0, 0x800, 0};
// not used
VECTOR g_MagicUnusedScale = {0x800, 0x800, 0x800};
SpriteRenderDesc g_MagicSpray = {&g_RivaSprayAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicDropletRotation = {0, 0, 0};
SVECTOR g_MagicDropletOffset = {3000, 0, 0};
