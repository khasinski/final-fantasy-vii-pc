//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect deadsef, after its models.
#include "../magic/effect_data.h"
#include "../magic/deadsef.h"
#include "../magic/camera_script.h"

typedef struct MagicSplitWork MagicSplitWork; // of deadsef_shards.c

extern s32 g_DeadsefRayModel[];
extern s32 g_DeadsefFlashModel[];

MATRIX g_MagicCameraView = {IDENTITY_ROTATION, {0, 0, 0}};
SVECTOR* g_MagicCorners = (SVECTOR*)getScratchAddr(192);
s16 g_MagicCameraScript[] = {
    CAM_SET_POS(CAM_TARGET, 0, -300, 0), CAM_SET_POS(CAM_EYE, 0, -300, 3000), CAM_HOLD(CAM_TARGET, 40),
    CAM_HOLD(CAM_EYE, 40), CAM_MOVE_TO(CAM_TARGET, 199, 0, 0, 0), CAM_MOVE_TO(CAM_EYE, 199, -1000, -1000, 5000),
    CAM_HOLD(CAM_TARGET, 510), CAM_HOLD(CAM_EYE, 510), CAM_END,
};
MagicSplitWork* g_MagicSplitWork = (MagicSplitWork*)getScratchAddr(192);
ModelWork* g_MagicFallWork = (ModelWork*)getScratchAddr(192);
MATRIX g_MagicActorMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicActorDesc = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX* g_MagicActorView = (MATRIX*)getScratchAddr(0);
s16 g_MagicFlickerFrames[] = {0, 10, 40, 100, 105, 130, 180, 200, 267, 287, 292, 327, 349, 362, 432, 482, -1, 0};
ModelRenderDesc g_MagicRayDesc = {
    g_DeadsefRayModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicRayView = {IDENTITY_ROTATION, {0, 0, 0}};
MATRIX g_MagicRayScale = {IDENTITY_ROTATION, {0, -500, 0}};
ScaleWork* g_MagicRayWork = (ScaleWork*)getScratchAddr(0);
s32 g_MagicRayTimer = 0;
ModelRenderDesc g_MagicFlashDesc = {
    g_DeadsefFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
