//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect titan.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/titan.h"
#include "../magic/titan_shards.h"

typedef struct TitanShakeEffect TitanShakeEffect;

extern s32 g_TitanPitModel[];
extern s32 g_TitanRockModel[];

SVECTOR g_MagicPlaceAngle = {0, 0, 0};
VECTOR g_MagicShardScale = {0x1000, 0x1000, 0x1000};
s16 g_MagicCameraScriptA[] = {
    CAM_SET_POS(CAM_EYE, 0, -1000, -10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 13),
    CAM_HOLD(CAM_TARGET, 13),
    CAM_DOLLY_TO(CAM_EYE, 20, -2500, -200, 4000),
    CAM_MOVE_TO(CAM_TARGET, 20, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 5000, -3000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 10, 2000, -1000, 4000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 5),
    CAM_HOLD(CAM_TARGET, 5),
    CAM_SET_POS(CAM_EYE, 0, -1000, -2000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 0, -1000, 2000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, -6000, 0, 4000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 35),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_SET_POS(CAM_EYE, 0, 0, 13000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 5000),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_SET_POS(CAM_EYE, -5000, 0, 4000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 5000),
    CAM_HOLD(CAM_EYE, 10),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 0, -1000, 13000),
    CAM_SET_POS(CAM_TARGET, 0, -800, 5000),
    CAM_HOLD(CAM_EYE, 5),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 15, 0, -4000, 20000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_END,
};
s16 g_MagicCameraScriptB[] = {
    CAM_SET_POS(CAM_EYE, 0, -1000, -10000),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 13),
    CAM_HOLD(CAM_TARGET, 13),
    CAM_SET_POS(CAM_EYE, -3000, -6000, 3000),
    CAM_SET_POS(CAM_TARGET, 0, -500, 0),
    CAM_MOVE_TO(CAM_EYE, 30, -3500, -4000, 4500),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_SET_POS(CAM_EYE, -4000, -3000, 10000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 20),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 10, 2000, -1000, 4000),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, 0, 0),
    CAM_HOLD(CAM_EYE, 5),
    CAM_HOLD(CAM_TARGET, 5),
    CAM_SET_POS(CAM_EYE, 0, -1000, -3000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_MOVE_TO(CAM_EYE, 10, 0, -1000, -2000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 0, -1000, 2500),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_MOVE_TO(CAM_EYE, 10, 0, -1000, 2000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, -6000, 0, 4000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 0),
    CAM_HOLD(CAM_EYE, 35),
    CAM_HOLD(CAM_TARGET, 35),
    CAM_SET_POS(CAM_EYE, 0, 0, 13000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 5000),
    CAM_MOVE_TO(CAM_EYE, 15, 1000, 0, 10000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_SET_POS(CAM_EYE, 1000, 0, 10000),
    CAM_SET_POS(CAM_TARGET, 0, -1000, 5000),
    CAM_MOVE_TO(CAM_EYE, 10, 2000, -2000, 16000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_SET_POS(CAM_EYE, 2000, -2000, 16000),
    CAM_SET_POS(CAM_TARGET, 0, -800, 5000),
    CAM_HOLD(CAM_EYE, 5),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_MOVE_TO(CAM_EYE, 15, 3000, -3000, 20000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_END,
};
TitanShakeEffect* g_MagicShakeEffect = 0;
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicTopView = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
MATRIX g_MagicTurnedTopView = {{{-0x1000, 0, 0}, {0, 0, 0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
POLY_FT4 g_MagicMaskPoly = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 255, 255, 0,
    196, 0, 255, 255, TPAGE(2, 1, 768, 0),
    0, 256, 255, 255, 0,
    196, 256, 255, 255,
};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE};
// not used
RECT g_MagicUnusedArea = {768, 0, 128, 128};
SpriteRenderDesc g_MagicPuff = {&g_MagicPuffFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicGround = {g_MagicGroundModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicPit = {g_TitanPitModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0};
MATRIX g_MagicGroundMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SpriteRenderDesc g_MagicDust = {&g_MagicDustFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicDustRotation = {-0x200, 0, 0};
SVECTOR g_MagicDustTilt = {0x800, 0, 0};
VECTOR g_MagicDustScale = {0xC00, 0xC00, 0xC00};
ModelRenderDesc g_MagicRock = {g_TitanRockModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicBurstMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicPlate = {g_MagicPlateModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicHole = {
    g_MagicHoleModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
SVECTOR g_MagicPlateAngles = {0, 0, 0};
MATRIX g_MagicHoleMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
RECT g_MagicGroundRect = {768, 0, 192, 256};
SVECTOR g_MagicFirstGround = {0, 10000, 0};
SVECTOR g_MagicSecondGround = {500, 9000, 4000};
u32 g_MagicMaskTexel[1] = {0x80008000};
RECT g_MagicMaskRect = {1022, 255, 2, 1};
