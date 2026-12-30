//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect debucho, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/debucho.h"
#define CAM_NO_PROJECTION
#include "../magic/camera_script.h"

extern s32 g_DebuchoRingModel[];
extern SpriteAnim g_DebuchoDustAnim0;
extern SpriteAnim g_DebuchoDustAnim1;
extern SpriteAnim g_DebuchoDustAnim2;
extern SpriteAnim g_DebuchoDustAnim3;
extern SpriteAnim g_DebuchoDustAnim4;
extern SpriteAnim g_DebuchoDustAnim5;
extern SpriteAnim g_DebuchoDustAnim6;
extern SpriteAnim g_DebuchoDustAnim7;
extern SpriteAnim g_DebuchoDustAnim8;
extern SpriteAnim g_DebuchoDustAnim9;
extern SpriteAnim g_DebuchoDustAnim10;
extern SpriteAnim g_DebuchoDustAnim11;
extern SpriteAnim g_DebuchoDustAnim12;
extern SpriteAnim g_DebuchoDustAnim13;
extern SpriteAnim g_DebuchoDustAnim14;
extern SpriteAnim g_DebuchoDustAnim15;

MATRIX g_MagicScene = {0};
SVECTOR g_MagicSceneRotation = {0, 0, 0};
MATRIX g_MagicSpriteMatrix = {0};
s16 g_MagicCameraNear[] = {
#include "../magic/debucho_camera.h"
};
s16 g_MagicCameraFar[] = {
#include "../magic/debucho_camera.h"
};
ModelRenderDesc g_MagicShadow = {g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0};
MATRIX g_MagicShadowMatrix = {0};
MATRIX* g_MagicShadowView = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicRing = {
    g_DebuchoRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicRingMatrix = {0};
MATRIX* g_MagicRingView = (MATRIX*)getScratchAddr(0);
SpriteAnim* g_MagicDustFrames[16] = {
    &g_DebuchoDustAnim0,
    &g_DebuchoDustAnim1,
    &g_DebuchoDustAnim2,
    &g_DebuchoDustAnim3,
    &g_DebuchoDustAnim4,
    &g_DebuchoDustAnim5,
    &g_DebuchoDustAnim6,
    &g_DebuchoDustAnim7,
    &g_DebuchoDustAnim8,
    &g_DebuchoDustAnim9,
    &g_DebuchoDustAnim10,
    &g_DebuchoDustAnim11,
    &g_DebuchoDustAnim12,
    &g_DebuchoDustAnim13,
    &g_DebuchoDustAnim14,
    &g_DebuchoDustAnim15,
};
SpriteRenderDesc g_MagicDust = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
TILE g_MagicBackdrop[2] = {
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
