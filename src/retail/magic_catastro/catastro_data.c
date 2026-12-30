//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect catastro, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/work_types.h"
#include "../magic/catastro.h"

typedef struct MagicWaveWork MagicWaveWork; // of catastro_wave.c

extern s32 g_CatastroFlareModel[];
extern s32 g_CatastroGlowModel[];
extern s32 g_CatastroBeamModel[];
extern SpriteAnim g_CatastroPuffAnim;

s16 g_MagicCameraScript[] = {
    CAM_ATTACH(CAM_TARGET, 0, -1), CAM_ATTACH(CAM_EYE, 0, -1), CAM_SET_POS(CAM_TARGET, 0, -800, 0),
    CAM_SET_POS(CAM_EYE, 0, -800, 1000), CAM_HOLD(CAM_TARGET, 10), CAM_HOLD(CAM_EYE, 10),
    CAM_EASE_TO(CAM_TARGET, 43, 0x4FF, 0, 0, 0), CAM_EASE_TO(CAM_EYE, 43, 0x4FF, 0, -800, 8000),
    CAM_MOVE_TO(CAM_TARGET, 24, 0, -700, 0), CAM_MOVE_TO(CAM_EYE, 24, 300, -1200, 1000), CAM_HOLD(CAM_TARGET, 5),
    CAM_HOLD(CAM_EYE, 5), CAM_MOVE_TO(CAM_TARGET, 15, 0, 0, 0), CAM_EASE_TO(CAM_EYE, 15, 0x1FF, 8000, -2000, 8000),
    CAM_DETACH(CAM_TARGET), CAM_DETACH(CAM_EYE), CAM_SET_POS(CAM_TARGET, 0, 0, -1000),
    CAM_SET_POS(CAM_EYE, -5000, -8000, -8000), CAM_HOLD(CAM_TARGET, 100),
    CAM_DOLLY_TO(CAM_EYE, 100, 0, -15000, -10000), CAM_ATTACH(CAM_TARGET, 0, -1), CAM_ATTACH(CAM_EYE, 0, -1),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0), CAM_SET_POS(CAM_EYE, -3000, -500, 3000), CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, -3000, -2000, 3000), CAM_END,
};
ModelRenderDesc g_MagicFlare = {
    g_CatastroFlareModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicStageMat = {{{0, 0, 0x400}, {0x400, 0, 0}, {0, 0x400, 0}}, {0, 0, 0}};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, 0, 0};
MATRIX g_MagicWavePlace = {IDENTITY_ROTATION, {0, 0, 0}};
MagicWaveWork* g_MagicWaveWork = (MagicWaveWork*)getScratchAddr(0);
s32 g_MagicWaveBuffer = 0;
SVECTOR g_MagicWavePos = {0, 0, 0};
SpriteRenderDesc g_MagicFlash = {&g_MagicFlashFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSmoke = {&g_MagicSmokeFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicGlow = {
    g_CatastroGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicGlowPlace = {IDENTITY_ROTATION, {0, 0, -150}};
MatrixScaleWork* g_MagicGlowWork = (MatrixScaleWork*)getScratchAddr(0);
LineWork* g_MagicLineWork = (LineWork*)getScratchAddr(0);
s32 g_MagicBeamStarted = 0;
s32 g_MagicMoveTarget = -1;
s32 g_MagicNextTarget = 0;
ModelRenderDesc g_MagicBeam = {
    g_CatastroBeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicChargePlace = {{{0x1000, 0, 0}, {0, 0, 0x1000}, {0, -0x1000, 0}}, {0, 0, -150}};
VECTOR g_MagicBeamScale = {0xD00, 0xD00, 0xD00};
// not used
void* g_MagicUnusedWork = (void*)getScratchAddr(0);
SpriteRenderDesc g_MagicPuff = {&g_CatastroPuffAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicTrailEnd = {0, 0, 0};
// not used
s32 g_MagicUnusedEnd = 0;
SVECTOR* g_MagicTrailPos = (SVECTOR*)getScratchAddr(0);
SVECTOR* g_MagicSparklePos = (SVECTOR*)getScratchAddr(0);
SVECTOR g_MagicWeaponEnd = {0, 0, -150};
s32 g_MagicHitCount = 0;
MATRIX* g_MagicWeaponMatrix = (MATRIX*)getScratchAddr(0);
