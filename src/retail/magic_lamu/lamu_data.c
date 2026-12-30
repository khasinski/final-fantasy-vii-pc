//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect lamu, after its pictures and models.
#define CAM_FIXED_EASE
#define CAM_NO_PROJECTION
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/lamu.h"

extern s32 g_LamuGroundModel[];
#undef g_LamuGroundVertex
#define g_LamuGroundVertex ((SVECTOR*)(g_LamuGroundModel + 55)) // those in the model
extern SpriteAnim g_LamuArcAnim;
extern s32 g_LamuStoneModel[];
extern s32 g_LamuGroundModel[];
extern SVECTOR g_LamuGroundShape1[];
extern SVECTOR g_LamuGroundShape2[];
extern SVECTOR g_LamuGroundShape3[];
extern SVECTOR g_LamuGroundShape4[];

SVECTOR g_MagicSceneRotation = {0, 0, 0};
// Corner 27 of g_LamuGroundModel; later g_MagicStaff
SVECTOR* g_MagicSource = g_LamuGroundVertex;
SVECTOR g_MagicStaff = {0, -6500, 0};
s16 g_MagicCameraScript1[] = {
    CAM_SET_POS(CAM_EYE, -12000, -1000, 5000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_HOLD(CAM_EYE, 43),
    CAM_HOLD(CAM_TARGET, 43),
    CAM_SET_POS(CAM_EYE, -5000, -12000, 1500),
    CAM_SET_POS(CAM_TARGET, -500, -1000, 500),
    CAM_HOLD(CAM_EYE, 45),
    CAM_MOVE_TO(CAM_TARGET, 45, -500, -4000, 500),
    CAM_SET_POS(CAM_EYE, -2000, 0, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_TARGET, 80, 0, -5800, 0),
    CAM_MOVE_TO(CAM_EYE, 80, 500, -4800, 2000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_MOVE_TO(CAM_EYE, 5, 0, 0, 25000),
    CAM_MOVE_TO(CAM_TARGET, 5, 0, -3000, 0),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, -5000, -20000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 5000),
    CAM_MOVE_TO(CAM_EYE, 20, -3000, -16000, 8000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 10),
    CAM_SET_POS(CAM_EYE, -15000, -5000, -5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 5000),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_END,
};
s16 g_MagicCameraScript2[] = {
    CAM_SET_POS(CAM_EYE, -10000, -500, 3000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_HOLD(CAM_EYE, 18),
    CAM_HOLD(CAM_TARGET, 18),
    CAM_SET_POS(CAM_EYE, -10000, -500, 3000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_MOVE_TO(CAM_EYE, 25, -12000, -1500, 6000),
    CAM_HOLD(CAM_TARGET, 25),
    CAM_SET_POS(CAM_EYE, 2000, -12000, 5000),
    CAM_SET_POS(CAM_TARGET, -500, -1000, 500),
    CAM_MOVE_TO(CAM_EYE, 45, 2000, 1000, 15000),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -3000, 0),
    CAM_SET_POS(CAM_EYE, 2000, 1000, 15000),
    CAM_SET_POS(CAM_TARGET, 0, -3000, 0),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_MOVE_TO(CAM_TARGET, 80, 0, -5800, 0),
    CAM_MOVE_TO(CAM_EYE, 80, -500, -4800, 2000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_MOVE_TO(CAM_EYE, 5, 0, 0, 25000),
    CAM_MOVE_TO(CAM_TARGET, 5, 0, -3000, 0),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 5000, -10000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 5000),
    CAM_MOVE_TO(CAM_EYE, 20, 3000, -20000, 8000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 10),
    CAM_SET_POS(CAM_EYE, -15000, -5000, -5000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 5000),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_END,
};
MagicLamuEffect* g_MagicShake = NULL;
BattleSpriteDesc g_MagicGlint = {
    -16, -16, 0, 0, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 768, 256), getClut(112, 500),
};
SpriteRenderDesc g_MagicArc = {&g_LamuArcAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicArcScale = {0x4000, 0x4000, 0x4000};
ModelRenderDesc g_MagicStone = {g_LamuStoneModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicDust = {&g_MagicDustFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicGround = {g_LamuGroundModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicGroundMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SVECTOR* g_MagicGroundShapes[GROUND_STEP_COUNT / 2] = {
    g_LamuGroundShape1,
    g_LamuGroundShape2,
    g_LamuGroundShape3,
    g_LamuGroundShape4,
};
s16 g_MagicGroundTimes[GROUND_STEP_COUNT] = {15, 5, 0, 0, 15, 5, 15, 119};
SpriteRenderDesc g_MagicSpark = {&g_MagicSparkFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBolt = {&g_LamuArcAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
BattleSpriteDesc g_MagicHalo = {
    -16, -16, 0, 0, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 768, 256), getClut(112, 500),
};
MATRIX g_MagicHaloMatrix = {{{0x6000, 0, 0}, {0, 0x6000, 0}, {0, 0, 0x6000}}, {0, 0, 0}};
SpriteRenderDesc g_MagicHit = {&g_MagicSparkFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlash = {&g_MagicFlashFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicFlashMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SVECTOR g_MagicStaffTip = {0, 0, -500};
