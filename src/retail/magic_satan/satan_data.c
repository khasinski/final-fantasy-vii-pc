//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect satan.
#include "../magic/effect_data.h"
#include "../magic/camera_script.h"
#include "../magic/effect_prims.h"
#include "../magic/satan.h"

extern SpriteAnim g_SatanTrailAnim;

// Only five spirits fly.
SatanPath g_MagicPaths[SATAN_SPIRITS] = {
    {0, {0, -200, -2200}, {-400, -2000, 1800}, {100, 0, 1100}, {-800, -200, -2300}, 174, 500, 98},
    {1, {400, -220, -2200}, {1000, -2300, 2400}, {-120, 0, 1400}, {800, -220, -2400}, 184, 520, 104},
    {5, {-300, -210, -2400}, {-600, -1100, 3500}, {-300, 0, 1700}, {-1200, -180, -2600}, 160, 540, 92},
    {7, {100, -230, -2260}, {-1600, -2610, 2420}, {1800, 0, -3000}, {860, -350, -3200}, 228, 595, 138},
    {9, {0, -234, -2400}, {2000, -1750, 2100}, {800, 0, 1300}, {1500, -340, -4300}, 204, 550, 114},
    {-1, {0, -200, -2200}, {-400, -2200, 3600}, {0, 0, 1000}, {-800, -200, -2000}, 128, 280, 68},
    {-1, {0, -200, -2200}, {-400, -2200, 3600}, {0, 0, 1000}, {-800, -200, -2000}, 128, 280, 68},
    {-1, {0, -200, -2200}, {-400, -2200, 3600}, {0, 0, 1000}, {-800, -200, -2000}, 128, 280, 68},
};
VECTOR g_MagicSpiritFront = {0, 0, -0x1000};
s16 g_MagicCameraScript[] = {
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, 3000, -500, -7000),
    CAM_MOVE_TO(CAM_TARGET, 50, 0, 0, -1000),
    CAM_DOLLY_TO(CAM_EYE, 45, -6000, -12000, -6000),
    CAM_MOVE_TO(CAM_TARGET, 30, 0, 0, -1000),
    CAM_DOLLY_TO(CAM_EYE, 30, 10000, -4000, -3000),
    CAM_MOVE_TO(CAM_TARGET, 50, 0, 0, 0),
    CAM_MOVE_TO(CAM_EYE, 70, 8000, -3000, -8000),
    CAM_MOVE_TO(CAM_TARGET, 70, 0, -3000, 0),
    CAM_MOVE_TO(CAM_EYE, 70, 6000, -2000, -8000),
    CAM_HOLD(CAM_TARGET, 1300),
    CAM_HOLD(CAM_EYE, 1300),
    CAM_END,
};
SpriteRenderDesc g_MagicTrailSprite = {&g_SatanTrailAnim, {128, 128, 128, SPRITE_POLY}};
// Drawn over the finished picture of the ground. Its only texel, g_MagicMaskTexel, is black with the mask bit: nothing
// gets brighter, but every pixel has the bit then, and black ones are not holes in the texture.
POLY_FT4 g_MagicGroundMask = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 255, 255, 0,
    192, 0, 255, 255, TPAGE(2, 1, 768, 0),
    0, 256, 255, 255, 0,
    192, 256, 255, 255,
};
POLY_F4 g_MagicGroundClear = {PRIM_LENGTH(5), 0, 0, 0, PRIM_POLY_F4, 0, 0, 192, 0, 0, 256, 192, 256};
RECT g_MagicGroundRect = {768, 0, 192, 256};
u32 g_MagicMaskTexel[1] = {0x80008000};
RECT g_MagicMaskRect = {1022, 255, 2, 1};
