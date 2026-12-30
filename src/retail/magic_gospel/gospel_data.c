//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect gospel, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/gospel.h"
#include "../magic/camera_script.h"

typedef struct MagicDomeWork MagicDomeWork; // of gospel_dome.c
typedef struct MagicDropWork MagicDropWork; // of gospel_rain.c

extern s32 g_GospelPuddlesModel[];
extern s32 g_GospelSkyModel[];
extern s32 g_GospelAngelModel[];
extern SVECTOR g_GospelAngelVertices1[];
extern SVECTOR g_GospelAngelVertices2[];
extern SVECTOR g_GospelAngelVertices3[];
extern SVECTOR g_GospelAngelVertices4[];
extern SVECTOR g_GospelAngelVertices5[];
extern SVECTOR g_GospelAngelVertices6[];
extern SVECTOR g_GospelAngelVertices7[];
extern SVECTOR g_GospelAngelVertices8[];
extern SVECTOR g_GospelAngelVertices9[];
extern SVECTOR g_GospelAngelVertices10[];
extern s32 g_GospelShaftModel[];
extern s32 g_GospelFlareModel[];

MATRIX g_MagicScene = {0};
SVECTOR g_MagicSceneAngles = {0, 0, 0};
MATRIX g_MagicSpriteMatrix = {0};
s16 g_MagicCameraScriptA[] = {
#include "../magic/gospel_camera.h"
};
s16 g_MagicCameraScriptB[] = {
#include "../magic/gospel_camera.h"
};
s32 g_MagicDiscRest = 0;
SpriteRenderDesc g_MagicSplash = {&g_MagicSplashFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicSplashPlace = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
MATRIX* g_MagicSplashMatrix = (MATRIX*)getScratchAddr(0);
MagicDropWork* g_MagicDropWork = (MagicDropWork*)getScratchAddr(0);
MATRIX g_MagicDomePlace = {IDENTITY_ROTATION, {0, 0, 300}};
MagicDomeWork* g_MagicDomeWork = (MagicDomeWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPuddles = {g_GospelPuddlesModel, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicPuddlesPlace = {{{0x500, 0, 0}, {0, 0x500, 0}, {0, 0, 0x500}}, {0, 0, 1300}};
MATRIX* g_MagicPuddlesMatrix = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicSky = {g_GospelSkyModel, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSkyPlace = {IDENTITY_ROTATION, {0, -10000, 0}};
MATRIX* g_MagicSkyMatrix = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicAngel = {g_GospelAngelModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR* g_MagicAngelShapes[ANGEL_SHAPES] = {
    g_GospelAngelVertices1, g_GospelAngelVertices2, g_GospelAngelVertices3, g_GospelAngelVertices4,
    g_GospelAngelVertices5, g_GospelAngelVertices6, g_GospelAngelVertices7, g_GospelAngelVertices8,
    g_GospelAngelVertices9, g_GospelAngelVertices10,
};
ScaleWork* g_MagicAngelWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicShaft = {
    g_GospelShaftModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicShaftWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFlare = {
    g_GospelFlareModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicFlareMatrix = {0};
ModelRenderDesc g_MagicColumn = {
    g_GospelShaftModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicColumnWork = (ScaleWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicBurst = {&g_MagicBurstFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
CVECTOR g_MagicBurstColor = {128, 128, 128, 0};
CVECTOR g_MagicBurstFarColors[3] = {{128, 64, 64, 0}, {64, 128, 64, 0}, {64, 64, 128, 0}};
