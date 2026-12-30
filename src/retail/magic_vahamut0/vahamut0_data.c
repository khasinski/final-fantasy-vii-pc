//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect vahamut0, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/vahamut0.h"
#include "../magic/work_types.h"

extern s32 g_Vahamut0PlanetModel[];
extern s32 g_Vahamut0CloudModel[];
extern s32 g_Vahamut0SkyModel[];
extern s32 g_Vahamut0CrescentModel[];
extern s32 g_Vahamut0SunGlowModel[];
extern SpriteAnim g_Vahamut0LensFlareAnim0;
extern SpriteAnim g_Vahamut0LensFlareAnim1;
extern SpriteAnim g_Vahamut0LensFlareAnim2;
extern SpriteAnim g_Vahamut0LensFlareAnim3;
extern s32 g_Vahamut0StreakModel[];
extern s32 g_Vahamut0FlareModel[];
extern s32 g_Vahamut0RingModel[];
extern s32 g_Vahamut0GlowModel[];
extern s32 g_Vahamut0ShaftModel[];
extern s32 g_Vahamut0TipModel[];
extern s32 g_Vahamut0BallModel[];
extern s32 g_Vahamut0ShockModel[];
extern s32 g_Vahamut0DarkDiscModel[];

SVECTOR g_MagicPlaceAngle = {0, 0, 0};
MATRIX g_MagicPlace = {0};
MATRIX g_MagicSpriteMatrix = {0};
SVECTOR* g_MagicMorphWork = (SVECTOR*)getScratchAddr(0);
s16 g_MagicCameraPath[] = {
    CAM_PROJECTION(0, 256),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -200, -2000, -200),
    CAM_HOLD(CAM_TARGET, 34),
    CAM_EASE_TO(CAM_EYE, 34, -0x2E0, -3000, -30000, -3000),
    CAM_PROJECTION(0, 512),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -100, -2000, -50),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_EASE_TO(CAM_EYE, 20, 0x280, -1000, -30000, -500),
    CAM_EASE_TO(CAM_EYE, 90, -0x1FF, -1250, -14500, -4750),
    CAM_EASE_TO(CAM_TARGET, 90, -0x1FF, -750, -2250, 0),
    CAM_EASE_TO(CAM_EYE, 90, 0x1FF, -1500, -9000, -9000),
    CAM_EASE_TO(CAM_TARGET, 90, 0x1FF, -1500, -4500, 0),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_EASE_TO(CAM_EYE, 80, 0x1FF, 0, -14800, -15000),
    CAM_ATTACH(CAM_TARGET, EFFECT_MODEL_SLOT, -1),
    CAM_MOVE_TO(CAM_TARGET, 40, 0, 0, 0),
    CAM_HOLD(CAM_TARGET, 40),
    CAM_DETACH(CAM_TARGET),
    CAM_SET_POS(CAM_TARGET, -1600, -11750, -10500),
    CAM_SET_POS(CAM_EYE, -4800, 250, -8900),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_SET_POS(CAM_TARGET, 1600, -11750, -10500),
    CAM_SET_POS(CAM_EYE, 4800, 250, -8900),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_SET_POS(CAM_TARGET, 0, -10000, -10000),
    CAM_SET_POS(CAM_EYE, 0, -10000, -10000),
    CAM_HOLD(CAM_TARGET, 45),
    CAM_MOVE_TO(CAM_EYE, 45, 0, -10000, -5000),
    CAM_SET_POS(CAM_TARGET, 0, -13750, -9540),
    CAM_SET_POS(CAM_EYE, -960, -13750, -7140),
    CAM_HOLD(CAM_TARGET, 68),
    CAM_HOLD(CAM_EYE, 63),
    CAM_EASE_TO(CAM_EYE, 10, -0x1FF, -8000, -14150, -8740),
    CAM_MOVE_TO(CAM_TARGET, 5, -3200, -12950, -8740),
    CAM_HOLD(CAM_TARGET, 17),
    CAM_HOLD(CAM_EYE, 17),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -2000, -16000, -18000),
    CAM_HOLD(CAM_TARGET, 55),
    CAM_MOVE_TO(CAM_EYE, 55, -1000, -10000, -13000),
    CAM_SET_POS(CAM_TARGET, 0, -20000, -400),
    CAM_SET_POS(CAM_EYE, 0, -16000, -300),
    CAM_HOLD(CAM_TARGET, 70),
    CAM_HOLD(CAM_EYE, 70),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -5000, -6000, -5000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_MOVE_TO(CAM_EYE, 10, -20000, -20000, -15000),
    CAM_HOLD(CAM_TARGET, 90),
    CAM_MOVE_TO(CAM_EYE, 90, -20000, -20000, -15000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -15000, -10000, -5000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_END,
};
// not used
s16 g_MagicUnusedCameraPath[] = {
    CAM_PROJECTION(0, 64),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -200, -2000, -200),
    CAM_HOLD(CAM_TARGET, 34),
    CAM_EASE_TO(CAM_EYE, 34, -0x3E0, -3000, -30000, -3000),
    CAM_PROJECTION(0, 512),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -100, -5000, -50),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 20, -1000, -20000, -500),
    CAM_MOVE_TO(CAM_TARGET, 180, -1500, -4500, 0),
    CAM_MOVE_TO(CAM_EYE, 180, -1500, -9000, -9000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_SET_POS(CAM_TARGET, 0, -10000, -10000),
    CAM_SET_POS(CAM_EYE, 0, -10000, -5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_SET_POS(CAM_EYE, -1000, -10000, -9500),
    CAM_HOLD(CAM_TARGET, 90),
    CAM_HOLD(CAM_EYE, 90),
    CAM_MOVE_TO(CAM_TARGET, 5, 0, -5000, -5000),
    CAM_MOVE_TO(CAM_EYE, 5, -30000, -5000, -5000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_MOVE_TO(CAM_TARGET, 15, 0, -3000, -3000),
    CAM_MOVE_TO(CAM_EYE, 15, -2000, -10000, -10000),
    CAM_HOLD(CAM_TARGET, 25),
    CAM_HOLD(CAM_EYE, 25),
    CAM_SET_POS(CAM_TARGET, 0, -20000, -400),
    CAM_SET_POS(CAM_EYE, 0, -16000, -300),
    CAM_HOLD(CAM_TARGET, 70),
    CAM_HOLD(CAM_EYE, 70),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -100, -20000, 0),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 30, -100, -20000, 0),
    CAM_HOLD(CAM_TARGET, 100),
    CAM_HOLD(CAM_EYE, 100),
    CAM_END,
};
QuadWork* g_MagicSpriteWork = (QuadWork*)getScratchAddr(192);
ModelRenderDesc g_MagicPlanetModel = {g_Vahamut0PlanetModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicCloudModel = {
    g_Vahamut0CloudModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicPlanetScale = {0x3000, 0x3000, 0x3000};
VECTOR g_MagicCloudScale = {0x3000, 0x3000, 0x3000};
ScaleWork* g_MagicPlanetWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicSkyModel = {g_Vahamut0SkyModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSkyMat = {{{0x800, 0, 0}, {0, 0x800, 0}, {0, 0, 0x800}}, {0, 0, 15000}};
VECTOR g_MagicSkyScale = {0xE00, 0xE00, 0xE00};
MATRIX* g_MagicSkyWork = (MATRIX*)getScratchAddr(0);
MagicTileDesc g_MagicStarTile = {0, 0, 0, 0, 0, 0, TILE_SIZE(256, 256), {128, 128, 128, PRIM_SPRT},
    PAGE(1, 640, 256), PALETTE(2)};
MagicTileDesc g_MagicNebulaTiles[3] = {
    {0, 0, 0, 0, 32, 0, TILE_SIZE(96, 96), {128, 128, 128, PRIM_SPRT | PRIM_TRANS}, PAGE_256(1, 704, 256),
        getClut(768, 254)},
    {0, 0, 0, 0, 128, 0, TILE_SIZE(128, 128), {128, 128, 128, PRIM_SPRT | PRIM_TRANS}, PAGE_256(1, 704, 256),
        getClut(768, 253)},
    {0, 0, 0, 0, 0, 0, TILE_SIZE(64, 64), {128, 128, 128, PRIM_SPRT | PRIM_TRANS}, PAGE_256(1, 768, 256),
        getClut(768, 252)},
};
DVECTOR g_MagicNebulaPos[3] = {{200, 900}, {800, 500}, {500, 100}};
Vahamut0StarWork* g_MagicStarWork = (Vahamut0StarWork*)getScratchAddr(0);
ModelRenderDesc g_MagicCrescentModel = {
    g_Vahamut0CrescentModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicCrescentPos = {0, 0, 0};
ModelRenderDesc g_MagicSunGlowModel = {
    g_Vahamut0SunGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicSunGlowPos = {0, 0, 0};
Vahamut0LensFlare g_MagicLensFlares[5] = {{1, 2000}, {2, 1500}, {4, 1000}, {3, 500}, {4, 200}};
SpriteRenderDesc g_MagicLensFlareSprite = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
CVECTOR g_MagicLensFlareColor = {128, 128, 128, SPRITE_POLY_TRANS};
SpriteAnim* g_MagicLensFlareAnims[4] = {
    &g_Vahamut0LensFlareAnim0,
    &g_Vahamut0LensFlareAnim1,
    &g_Vahamut0LensFlareAnim2,
    &g_Vahamut0LensFlareAnim3,
};
SVECTOR g_MagicLensFlarePos = {0, 0, 0};
MATRIX* g_MagicLensFlareWork = (MATRIX*)getScratchAddr(0);
s32 g_MagicSunriseStage = 0;
ModelRenderDesc g_MagicStreakModel = {
    g_Vahamut0StreakModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicStreakWork = (ScaleWork*)getScratchAddr(0);
// not used
void* g_MagicUnusedWork = (void*)getScratchAddr(0);
ModelRenderDesc g_MagicFlareModel = {
    g_Vahamut0FlareModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicFlarePos = {0, -10000, -10000};
ModelRenderDesc g_MagicRingModel = {
    g_Vahamut0RingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicRingMat = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 150, -750}};
MATRIX* g_MagicRingWork = (MATRIX*)getScratchAddr(0);
s32 g_MagicRingRest = 0;
ModelRenderDesc g_MagicGlowModel = {
    g_Vahamut0GlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicGlowMat = {0};
SVECTOR g_MagicGlowPos = {0, 150, -750};
SVECTOR g_MagicTriVerts[3] = {{0, 0, 0}, {-50, 400, 0}, {50, 400, 0}};
ScreenRayWork* g_MagicSparkWork = (ScreenRayWork*)getScratchAddr(0);
ModelRenderDesc g_MagicShaftModel = {
    g_Vahamut0ShaftModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicTipModel = {
    g_Vahamut0TipModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicBallModel = {
    g_Vahamut0BallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicShaftEndMat = {{{0x200, 0, 0}, {0, 0x200, 0}, {0, 0, 0x200}}, {0, 0, 0}};
SVECTOR g_MagicShaftRot = {0x200, 0x800, 0x200};
SVECTOR g_MagicMouthRot = {0, 0, 0};
Vahamut0ShaftWork* g_MagicShaftWork = (Vahamut0ShaftWork*)getScratchAddr(0);
ModelRenderDesc g_MagicShockModel = {
    g_Vahamut0ShockModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicShockRot = {-0x200, 0x800, 0};
ScaleWork* g_MagicShockWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicDarkDiscModel = {
    g_Vahamut0DarkDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicDarkDiscRot = {-0x200, 0x800, 0};
ScaleWork* g_MagicDarkDiscWork = (ScaleWork*)getScratchAddr(0);
TILE g_MagicBgTiles[2] = {
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
s32 g_MagicBgFlip = 0;
ModelRenderDesc g_MagicHoleModelA = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicHoleModelB = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicHoleRotA = {0x400, 0x400, 0x400};
SVECTOR g_MagicHoleRotB = {0x400, 0x400, 0x400};
MATRIX g_MagicHoleMatA = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {-40, -0x100, 0x1000}};
MATRIX g_MagicHoleMatB = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {-40, -0x100, 0x1000}};
VECTOR* g_MagicHoleScale = (VECTOR*)getScratchAddr(0);
ModelRenderDesc g_MagicGleamModel = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicGleamWork = (ModelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicHoleGlowModel = {
    g_Vahamut0BallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicHoleGlowMat = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, -296, 0x1000}};
// not used
void* g_MagicUnusedWork2 = (void*)getScratchAddr(0);
// with the command byte of a translucent POLY_GT4
CVECTOR g_MagicWaveBaseColor = {128, 128, 128, PRIM_POLY_GT4 | PRIM_TRANS};
s32 g_MagicWaveBuffer = 0;
// not used
CVECTOR g_MagicUnusedColor = {128, 128, 128, 0};
ScaledProjectWork* g_MagicWaveWork = (ScaledProjectWork*)getScratchAddr(0);
ModelRenderDesc g_MagicHitFlashModel = {
    g_Vahamut0BallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicHitFlashPos = {0, 0, 0};
ModelRenderDesc g_MagicDomeModel = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ScaleWork* g_MagicDomeWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicWaveRingModel = {
    0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicWaveRingWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicRayModel = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicRayMat = {0};
MATRIX* g_MagicRayWork = (MATRIX*)getScratchAddr(0);
SpriteRenderDesc g_MagicSmokeSprite = {&g_MagicSmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicColumnModel = {
    0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicColumnGlowModel = {
    g_Vahamut0BallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicColumnMat = {{{0x7000, 0, 0}, {0, 0x4000, 0}, {0, 0, 0x7000}}, {0, 0, 0}};
MATRIX g_MagicColumnGlowMat = {{{0x200, 0, 0}, {0, 0x200, 0}, {0, 0, 0x200}}, {0, 0, 0}};
Vahamut0ColumnWork* g_MagicColumnWork = (Vahamut0ColumnWork*)getScratchAddr(0);
TurnWork* g_MagicTurnWork = (TurnWork*)getScratchAddr(0);
// not used
void* g_MagicUnusedWork3 = (void*)getScratchAddr(0);
SVECTOR g_MagicSummonPos = {-2240, -5000, 360};
TurnWork* g_MagicSummonWork = (TurnWork*)getScratchAddr(0);
