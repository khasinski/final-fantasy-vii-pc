//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect vahamut2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/vahamut2.h"

extern s32 g_Vahamut2SkyPlaneModel[];
extern s32 g_Vahamut2FlareTubeModel[];
extern s32 g_Vahamut2OverlayModel[];
extern s32 g_Vahamut2ShaftModel[];
extern s32 g_Vahamut2TerrainPatchModel[];
extern SpriteAnim g_Vahamut2OrbAnim;
extern s32 g_Vahamut2BallModel[];
extern s32 g_Vahamut2RingModel[];
extern s32 g_Vahamut2BeamModel[];
Vahamut2Tumble g_Vahamut2Tumbles[44];
extern s32 g_Vahamut2ImpactModel[];

SVECTOR g_MagicPlaceAngle = {0, 0, 0};
MATRIX g_MagicPlace = {0};
SVECTOR g_MagicChargePos = {0, -1500, -7500};
MATRIX g_MagicSpriteMatrix = {0};
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, 0, 0};
POLY_FT4 g_MagicMaskPoly = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 127, 243, 0,
    0, 0, 127, 243, TPAGE(2, 1, 0, 256),
    0, 0, 127, 243, 0,
    0, 0, 127, 243, 0,
};
Vahamut2FaceWork* g_MagicFaceWork = (Vahamut2FaceWork*)getScratchAddr(192);
s16 g_MagicPathA[] = {
#include "../magic/vahamut2_camera.h"
};
s16 g_MagicPathB[] = {
#include "../magic/vahamut2_camera.h"
};
MATRIX g_MagicWaveBaseMat = {{{0x400, 0, 0}, {0, 0, -0x800}, {0, 0x400, 0}}, {0, 0, 0x2000}};
MATRIX g_MagicWaveMat = {IDENTITY_ROTATION, {0, 0, 0}};
RECT g_MagicWaveRect = {896, 0, 128, 256};
MATRIX* g_MagicPieceWork = (MATRIX*)getScratchAddr(192);
ModelRenderDesc g_MagicGroundDesc = {g_MagicGroundModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicGroundMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
TurnWork* g_MagicGroundWork = (TurnWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicBoltSprite = {&g_MagicBoltAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDustSprite = {&g_MagicDustAnim, {128, 128, 128, SPRITE_POLY_TRANS}, 0, 512};
ModelRenderDesc g_MagicRockDesc = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicRockWork = (ModelWork*)getScratchAddr(0);
SVECTOR* g_MagicRockSpot = (SVECTOR*)getScratchAddr(0);
ModelRenderDesc g_MagicSkyPlaneDesc = {
    g_Vahamut2SkyPlaneModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicSkyPlaneMat = {{{0x6800, 0, 0}, {0, 0x6800, 0}, {0, 0, 0x6800}}, {0, -20000, 0}};
ScaleWork* g_MagicSkyPlaneWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicFlareInnerDesc = {g_Vahamut2FlareTubeModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicFlareOuterDesc = {
    g_Vahamut2FlareTubeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s32 g_MagicFlarePage = 0;
TILE g_MagicFlareTiles[2] = {
    {PRIM_LENGTH(3), 0, 64, 128, PRIM_TILE, 80, 0, 160, 166},
    {PRIM_LENGTH(3), 0, 64, 128, PRIM_TILE, 80, 0, 160, 166},
};
ModelWork* g_MagicFlareWork = (ModelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicOverlayModel = {
    g_Vahamut2OverlayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicOverlayMat = {{{0xF00, 0, 0}, {0, 0, -2000}, {0, 0xF00, 0}}, {0, -296, 0x300}};
ModelRenderDesc g_MagicShaftDesc = {
    g_Vahamut2ShaftModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicShaftWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicTerrainPatchDesc = {g_Vahamut2TerrainPatchModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicShadowDesc = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicShadowMatrix = {{{0x4000, 0, 0}, {0, 0x4000, 0}, {0, 0, 0x4000}}, {0, 5000, 0}};
ModelWork* g_MagicTerrainWork = (ModelWork*)getScratchAddr(0);
TILE g_MagicSkyTiles[2] = {
    {PRIM_LENGTH(3), 0, 32, 128, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 32, 128, PRIM_TILE, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
// not used
TILE g_MagicUnusedTiles[2] = {
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE, 0, 0, 320, 0},
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE, 0, 0, 320, 0},
};
POLY_G4 g_MagicSkyUpper[2] = {
    {
        PRIM_LENGTH(8), 0, 0, 0, PRIM_POLY_G4 | PRIM_TRANS, 0, 0,
        0, 0, 0, 0, 320, 0,
        255, 255, 255, 0, 0, 0,
        255, 255, 255, 0, 320, 0,
    },
    {
        PRIM_LENGTH(8), 0, 0, 0, PRIM_POLY_G4 | PRIM_TRANS, 0, 0,
        0, 0, 0, 0, 320, 0,
        255, 255, 255, 0, 0, 0,
        255, 255, 255, 0, 320, 0,
    },
};
POLY_G4 g_MagicSkyLower[2] = {
    {
        PRIM_LENGTH(8), 255, 255, 255, PRIM_POLY_G4 | PRIM_TRANS, 0, 0,
        255, 255, 255, 0, 320, 0,
        0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 320, 0,
    },
    {
        PRIM_LENGTH(8), 255, 255, 255, PRIM_POLY_G4 | PRIM_TRANS, 0, 0,
        255, 255, 255, 0, 320, 0,
        0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 320, 0,
    },
};
CVECTOR g_MagicSkyColor = {0, 32, 128, 0};
CVECTOR g_MagicHorizonColor = {255, 255, 255, 0};
s32 g_MagicSkyPage = 0;
SVECTOR g_MagicHorizonPoint = {0, 1428, 9000};
SVECTOR g_MagicSkyTopPoint = {0, -72, 9000};
SVECTOR g_MagicSkyBottomPoint = {0, 2628, 9000};
Vahamut2SkyWork* g_MagicSkyWork = (Vahamut2SkyWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicOrbDesc = {&g_Vahamut2OrbAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
CVECTOR g_MagicOrbBaseColor = {128, 128, 128, SPRITE_POLY_TRANS};
VectorWork* g_MagicOrbWork = (VectorWork*)getScratchAddr(0);
ModelRenderDesc g_MagicBallDesc = {
    g_Vahamut2BallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicTriVerts[3] = {{0, 0, 0}, {-50, 400, 0}, {50, 400, 0}};
ScreenRayWork* g_MagicRayWork = (ScreenRayWork*)getScratchAddr(0);
ModelRenderDesc g_MagicRingDesc = {g_Vahamut2RingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ScaleWork* g_MagicRingWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicBeamDesc = {
    g_Vahamut2BeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicBeamShape = {{{-0x500, 0, 0}, {0, 0x500, 0}, {0, 0, 0}}, {0, 0, 0}};
MATRIX* g_MagicBeamWork = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicDebrisDesc = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicDebrisWork = (ModelWork*)getScratchAddr(0);
Vahamut2Tumble* g_MagicTumble = g_Vahamut2Tumbles;
VECTOR* g_MagicDebrisWay = (VECTOR*)getScratchAddr(0);
ModelRenderDesc g_MagicImpactDesc = {
    g_Vahamut2ImpactModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicImpactPos = {-5000, -20000, 0};
ModelRenderDesc g_MagicFallingRockDesc = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelWork* g_MagicFallingRockWork = (ModelWork*)getScratchAddr(0);
SVECTOR* g_MagicFallWork = (SVECTOR*)getScratchAddr(0);
ScreenRayWork* g_MagicFallRayWork = (ScreenRayWork*)getScratchAddr(0);
s32 g_MagicShadowsHidden = 0;
SVECTOR g_MagicSummonPos = {0, -10000, -10000};
BattleModel* g_MagicSummonModel = &g_BattleModels[EFFECT_MODEL_SLOT];
SVECTOR* g_MagicSummonWork = (SVECTOR*)getScratchAddr(0);
