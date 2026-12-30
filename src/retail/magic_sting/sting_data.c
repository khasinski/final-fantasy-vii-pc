//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect sting.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/sting.h"

#define TEXTURE_PAGE PAGE_256(1, 768, 0)

extern SVECTOR g_StingRidgeFirstShape[];
extern SVECTOR g_StingRidgeShape[];
extern SVECTOR g_StingRidgeShape2[];
extern SVECTOR g_StingRidgeShape3[];
extern SVECTOR g_StingRidgeShape4[];
extern SVECTOR g_StingRidgeShape5[];
extern SVECTOR g_StingRidgeShape6[];
extern SVECTOR g_StingRidgeShape7[];

SPRITE_ANIM(16) g_MagicDustFrames = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, TEXTURE_PAGE, PALETTE_256(0)),
        SPRITE_ROW_64(0, 1, TEXTURE_PAGE, PALETTE_256(0)),
        SPRITE_ROW_64(0, 2, TEXTURE_PAGE, PALETTE_256(0)),
        SPRITE_FRAME(0, -32, -32, 0, 192, TEXTURE_PAGE, PALETTE_256(0), 64, 64, 64, 62),
        SPRITE_FRAME(0, -32, -32, 64, 192, TEXTURE_PAGE, PALETTE_256(0), 64, 64, 64, 62),
        SPRITE_FRAME(0, -32, -32, 128, 192, TEXTURE_PAGE, PALETTE_256(0), 64, 64, 64, 62),
        SPRITE_FRAME(0, -32, -32, 192, 192, TEXTURE_PAGE, PALETTE_256(0), 64, 63, 64, 62),
    },
};

MATRIX g_MagicScene = {0};
SVECTOR g_MagicSceneAngles = {0, 0, 0};
ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
TILE g_MagicClearTile = {PRIM_LENGTH(3), 0, 0, 0, PRIM_TILE};
POLY_FT4 g_MagicMaskPoly = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 127, 224, 0,
    0, 0, 127, 224, PAGE(0, 0, 256),
    0, 0, 127, 224, 0,
    0, 0, 127, 224,
};
s16 g_MagicCameraScript[] = {
    CAM_RELEASE(CAM_TARGET, 0),
    CAM_RELEASE(CAM_EYE, 0),
    CAM_SET_POS(CAM_TARGET, 0, 0, -5000),
    CAM_SET_POS(CAM_EYE, -15000, -5000, 3000),
    CAM_HOLD(CAM_TARGET, 10),
    CAM_HOLD(CAM_EYE, 10),
    CAM_MOVE_TO(CAM_TARGET, 28, 0, 0, 2500),
    CAM_HOLD(CAM_EYE, 28),
    CAM_SET_POS(CAM_TARGET, 0, 0, 2500),
    CAM_SET_POS(CAM_EYE, -1000, -4000, -3000),
    CAM_MOVE_TO(CAM_TARGET, 45, 0, -3500, 2500),
    CAM_MOVE_TO(CAM_EYE, 45, -1000, -4000, -5000),
    CAM_END,
};
MATRIX g_MagicSpriteMatrix = {0};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&g_MagicDustFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicPictureView = {{{334, 0, 0}, {0, 0, 0x400}, {0, 0x400, 0}}, {0, 0, 3200}};
MATRIX g_MagicPicturePlace = {{{0, 0, -0x1000}, {0, 0x1000, 0}, {0x1000, 0, 0}}, {0, 0, 0}};
RECT g_MagicPictureRect = {896, 0, 128, 255};
s32 g_MagicRidgeDustRest = 0;
s32 g_MagicRidgeSide = 0;
SVECTOR g_MagicRidgeDustAngles = {0, -128, 0};
VECTOR g_MagicRidgeDustScale = {0x1000, 0x1000, 0xD00};
ModelRenderDesc g_MagicRidge = {
    g_MagicRidgeModel, MODEL_MIRROR_X | MODEL_DEPTH_CUE, 0, 0x1000, TPAGE(0, 2, 0, 0), 0,
};
// the shape that the model has at first, not read
SVECTOR* g_MagicRidgeFirstShape = g_StingRidgeFirstShape;
SVECTOR* g_MagicRidgeShapes[RIDGE_SHAPES - 1] = {
    g_StingRidgeShape, g_StingRidgeShape2, g_StingRidgeShape3, g_StingRidgeShape4, g_StingRidgeShape5,
    g_StingRidgeShape6, g_StingRidgeShape7,
};
SVECTOR g_MagicRidgeAngles = {0, 0, 0};
VECTOR g_MagicRidgeScale = {0x1000, 0x1000, 0xD00};
