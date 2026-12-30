//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect odin1, after its pictures and models.
#define CAM_NO_PROJECTION
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/odin1.h"
#include "../magic/work_types.h"

typedef struct MagicBandWork MagicBandWork;
typedef struct MagicRainWork MagicRainWork;
typedef struct MagicSmokeWork MagicSmokeWork;
typedef struct MagicSpearWork MagicSpearWork;
typedef struct MagicSpriteWork MagicSpriteWork;

u8 g_Odin1Texture[246608];
extern SpriteAnim g_Odin1UnusedRippleAnim;
extern s32 g_Odin1RingModel[];
extern s32 g_Odin1ShockwaveModel[];
extern s32 g_Odin1GlareModel[];
extern s32 g_Odin1PortalModel[];
extern s32 g_Odin1SpearModel[];
extern s32 g_Odin1SpearShineModel[];

MagicSpriteWork* g_MagicSpriteWork = (MagicSpriteWork*)getScratchAddr(0);
MagicBandWork* g_MagicBandWork = (MagicBandWork*)getScratchAddr(0);
s16 g_MagicCameraScriptA[] = {
#include "../magic/odin1_camera.h"
};
s16 g_MagicCameraScriptB[] = {
#include "../magic/odin1_camera.h"
};
MagicParticle* g_MagicParticles = (MagicParticle*)g_Odin1Texture;
MATRIX g_MagicSpriteMatrix = {0};
// not used
SpriteRenderDesc g_MagicUnusedRipple = {&g_Odin1UnusedRippleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// not used; it lays the ripple flat on the ground
MATRIX g_MagicUnusedRippleMatrix = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
MagicRainWork* g_MagicRainWork = (MagicRainWork*)getScratchAddr(0);
s32 g_MagicRainNext = 0;
SpriteRenderDesc g_MagicSwirl = {&g_MagicSmokeFrames, {32, 32, 32, SPRITE_POLY_TRANS}};
MATRIX g_MagicSwirlMatrix = {{{0x2000, 0, 0}, {0, 0x2000, 0}, {0, 0, 0x2000}}, {0, 0, 0}};
VectorWork* g_MagicSwirlWork = (VectorWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicMist = {&g_MagicSmokeFrames, {32, 32, 32, SPRITE_POLY_TRANS}};
MATRIX g_MagicMistMatrix = {{{0x2000, 0, 0}, {0, 0x2000, 0}, {0, 0, 0x2000}}, {0, 0, 0}};
MagicSmokeWork* g_MagicMistWork = (MagicSmokeWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicDust = {&g_MagicSmokeFrames, {32, 32, 32, SPRITE_POLY_TRANS}};
MATRIX g_MagicDustMatrix = {{{0x2000, 0, 0}, {0, 0x2000, 0}, {0, 0, 0x2000}}, {0, 0, 0}};
MagicSmokeWork* g_MagicDustWork = (MagicSmokeWork*)getScratchAddr(0);
ModelRenderDesc g_MagicUpperClouds = {
    g_MagicUpperCloudsModel, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicLowerClouds = {
    g_MagicLowerCloudsModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicUpperCloudsMatrix = {IDENTITY_ROTATION, {0, -20000, 0}};
MATRIX g_MagicLowerCloudsMatrix = {IDENTITY_ROTATION, {-100, -19850, 0}};
TILE g_MagicSky[2] = {
    {PRIM_LENGTH(3), 64, 192, 255, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 64, 192, 255, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
CVECTOR g_MagicSkyColor = {0, 0, 0, 0};
// not used
s32 g_MagicUnusedMorph = 0;
s32 g_MagicSkyIndex = 0;
ModelRenderDesc g_MagicRing = {g_Odin1RingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicShockwave = {
    g_Odin1ShockwaveModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicShockwaveMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, ODIN_DISTANCE}};
ModelRenderDesc g_MagicGlare = {
    g_Odin1GlareModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicPortal = {
    g_Odin1PortalModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicPortalMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, -2000, -3000}};
MATRIX* g_MagicPortalView = (MATRIX*)getScratchAddr(0);
SVECTOR g_MagicBeamCorners[4] = {{2000, 0, -100}, {2000, 0, 100}, {4000, 0, -300}, {4000, 0, 300}};
ScaledProjectWork* g_MagicBeamWork = (ScaledProjectWork*)getScratchAddr(0);
SVECTOR g_MagicRayCorners[3] = {{0, 0, 0}, {3000, 0, -300}, {3000, 0, 300}};
ScaledProjectWork* g_MagicRayWork = (ScaledProjectWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicSplash = {&g_MagicSplashFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicFlashFrames[8] = {20, 43, 80, 83, 105, 150, 196, -1};
TILE g_MagicFlashTiles[2] = {
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
s32 g_MagicFlashBuffer = 0;
s32 g_MagicFlashLevel = 0;
ModelRenderDesc g_MagicSpear = {g_Odin1SpearModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicSpearShine = {
    g_Odin1SpearShineModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicSpearMatrix = {{{0x1000, 0, 0}, {0, -0x1000, 0}, {0, 0, -0x1000}}, {0, 0, 0}};
MATRIX g_MagicSpearOffset = {IDENTITY_ROTATION, {0, 0, 0}};
SVECTOR g_MagicSpearEnds[2] = {{0, -2515, 0}, {0, 2681, 0}};
s32 g_MagicSpearTrailStep = 0;
s32 g_MagicSpearHasTrail = 0;
MagicSpearWork* g_MagicSpearWork = (MagicSpearWork*)getScratchAddr(0);
SVECTOR g_MagicRiderPos = {0, -1000, -3000};
SVECTOR* g_MagicRiderWork = (SVECTOR*)getScratchAddr(0);
SVECTOR g_MagicRingPos[4] = {{-200, 0, 3200}, {200, -200, 3400}, {-250, -400, 3500}, {50, -600, 3600}};
s16 g_MagicRingScales[4] = {0x300, 0x400, 0x500, 0x400};
