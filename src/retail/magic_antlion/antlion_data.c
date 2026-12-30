//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect antlion, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/antlion.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"

AntlionPitMesh g_AntlionPitMeshData[2]; // g_MagicTimData of the code

SVECTOR g_MagicPlaceAngle = {0, 0, 0};
MATRIX g_MagicPlace = {0};
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE, 0, 0, 0, 0};
POLY_FT4 g_MagicMaskPoly = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS, 0, 0, 127, 224, 0, 0, 0, 127, 224, PAGE(0, 0, 256),
    0, 0, 127, 224, 0, 0, 0, 127, 224, 0,
};
s16 g_MagicCameraScript[] = {
    CAM_RELEASE(CAM_TARGET, 4), CAM_RELEASE(CAM_EYE, 4), CAM_SET_POS(CAM_EYE, -3000, -7000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 1000), CAM_HOLD(CAM_EYE, 30), CAM_HOLD(CAM_TARGET, 30),
    CAM_MOVE_TO(CAM_EYE, 60, -8000, -3000, -2000), CAM_MOVE_TO(CAM_TARGET, 60, 0, 1000, 0),
    CAM_MOVE_TO(CAM_EYE, 35, -10000, -5000, -2000), CAM_MOVE_TO(CAM_TARGET, 35, 0, 0, 0), CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10), CAM_END,
};
AntlionPitMesh* g_MagicPitMesh = g_AntlionPitMeshData;
MATRIX g_MagicWaveBaseMat = {{{0x400, 0, 0}, {0, 0, -0x800}, {0, 0x400, 0}}, {0, 0, 0x2000}};
MATRIX g_MagicWaveMat = {IDENTITY_ROTATION, {0, 0, 0}};
RECT g_MagicWaveRect = {896, 0, 128, 255};
s32 g_MagicPitBuffer = 0;
AntlionPitWork* g_MagicPitWork = (AntlionPitWork*)getScratchAddr(0);
// not used
void* g_MagicUnusedWork = (void*)getScratchAddr(0);
s32 g_MagicVortexBuffer = 0;
AntlionPitWork* g_MagicVortexWork = (AntlionPitWork*)getScratchAddr(0);
SVECTOR g_MagicVortexRot0 = {0, 0, 0};
SVECTOR g_MagicVortexRot1 = {0, 0, 0};
ModelRenderDesc g_MagicShadow = {g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0};
ModelWork* g_MagicShadowWork = (ModelWork*)getScratchAddr(0);
SVECTOR g_MagicSinkRot = {0, 0, 0};
AntlionSinkWork* g_MagicSinkWork = (AntlionSinkWork*)getScratchAddr(0);
CVECTOR g_MagicSandColor = {128, 128, 64, PRIM_POLY_F4};
AntlionSandWork* g_MagicSandWork = (AntlionSandWork*)getScratchAddr(0);
s32 g_MagicSandAccum = 0;
// not used
MATRIX g_MagicUnusedMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
