//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect odin2, after its pictures and models.
#define CAM_NO_PROJECTION
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/odin2.h"

typedef struct MagicRideWork MagicRideWork;
typedef struct MagicSwordWork MagicSwordWork;

extern SpriteAnim g_Odin2CloudsAnim;
extern SpriteAnim g_Odin2MoonAnim;
extern s32 g_Odin2HorizonModel[];
extern SpriteAnim g_Odin2FogAnim;
extern s32 g_Odin2BladeModel[];

s16 g_MagicCameraScriptA[] = {
#include "../magic/odin2_camera.h"
};
s16 g_MagicCameraScriptB[] = {
#include "../magic/odin2_camera.h"
};
MATRIX g_MagicSpriteMatrix = {0};
SpriteRenderDesc g_MagicClouds = {&g_Odin2CloudsAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s32 g_MagicCloudShift = 0x400;
SpriteRenderDesc g_MagicMoon = {&g_Odin2MoonAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicHorizon = {g_Odin2HorizonModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicHorizonMatrix = {{{0x200, 0, 0}, {0, 0x200, 0}, {0, 0, 0x200}}, {0, 0, -2000}};
MATRIX* g_MagicHorizonView = (MATRIX*)getScratchAddr(0);
SpriteRenderDesc g_MagicFog = {&g_Odin2FogAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
MATRIX g_MagicFogMatrix = {{{0x1000, 0, 0}, {0, 0x800, 0}, {0, 0, 0}}, {0, 0, 0}};
s32 g_MagicFogShift = -0xC00;
TILE g_MagicPictureClear = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, 0, 0};
SVECTOR g_MagicPictureCenter = {0, 0, 0};
RECT g_MagicPictureRect = {768, 0, 256, 256};
s32 g_MagicHalvesFrame = 0;
// not used
void* g_MagicUnusedHalvesWork = (void*)getScratchAddr(0);
VectorWork* g_MagicCutWork = (VectorWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicGlint = {&g_MagicGlintFrames, {128, 128, 128, SPRITE_POLY_TRANS}, 0, 512};
s16 g_MagicGlintBones[6] = {22, 26, 30, 34, 42, 47};
ModelRenderDesc g_MagicGhost = {g_Odin2BladeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX* g_MagicGhostView = (MATRIX*)getScratchAddr(0);
CVECTOR g_MagicEdgeColor = {0, 128, 255, 0};
SVECTOR g_MagicSwordEnds[2] = {{0, -100, -500}, {0, -1500, -500}};
MagicSwordWork* g_MagicSwordWork = (MagicSwordWork*)getScratchAddr(0);
SVECTOR g_MagicRiderPos = {0, -900, -2000};
BattleModel* g_MagicRider = &g_BattleModels[EFFECT_MODEL_SLOT];
MATRIX g_MagicShadowMatrix = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x2000}}, {0, 0, 0}};
ModelRenderDesc g_MagicShadow = {g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicSword = {g_Odin2BladeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32 g_MagicSwordGlows = 0;
s32 g_MagicSwordPulse = 0;
MagicRideWork* g_MagicRideWork = (MagicRideWork*)getScratchAddr(0);
// not used
RECT g_MagicUnusedPicture = {320, 504, 256, 8};
RECT g_MagicPalettesFrom = {320, 504, 256, 8};
RECT g_MagicPalettesTo = {768, 0, 256, 8};
// not used
void* g_MagicUnusedWork = (void*)getScratchAddr(0);
