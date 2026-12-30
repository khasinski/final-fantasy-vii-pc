//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect queig.
#include "../magic/effect_data.h"
#include "../magic/queig.h"

extern s32 g_QueigRayModel[];
extern s32 g_QueigRayModel2[];
extern s32 g_QueigRayModel3[];
extern s32 g_QueigRayModel4[];

s16 g_MagicSineTable[1025] = {
#include "../magic/sine_quarter.h"
};
BattleSpriteDesc g_MagicDust = {
    -16, -32, 128, 128, 31, 31, 128, 128, 128, SPRITE_POLY, PAGE(1, 832, 0), PALETTE(11),
};
MATRIX g_MagicDustMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
s32* g_MagicRayModels[4] = {g_QueigRayModel, g_QueigRayModel2, g_QueigRayModel3, g_QueigRayModel4};
s16 g_MagicRayFramesAll[12] = {1, 2, 4, 5, 7, 8, 9, 11, 12, 15, 17, 19};
s16 g_MagicRayAnglesAll[12] = {256, 2600, 1024, 1800, 3980, 1600, 3100, 500, 1100, 2400, 3800, 1900};
s16 g_MagicRaySizesAll[12] = {4096, 3072, 2400, 2900, 3600, 4096, 2200, 3800, 3000, 4096, 2800, 4096};
s16 g_MagicFlashFrames[7] = {5, 6, 7, 8, 9, 13, 15};
s16 g_MagicFlashX[7] = {-1400, -400, 900, -850, -550, 450, 1200};
s16 g_MagicFlashZ[7] = {1000, -1400, 800, -700, 600, 900, -950};
s16 g_MagicRayFrames[8] = {1, 3, 5, 8, 11, 13, 16, 18};
s16 g_MagicRayAngles[8] = {256, 3200, 1024, 2200, 3980, 1600, 2680, 768};
s16 g_MagicRaySizes[8] = {4096, 3072, 4096, 2600, 3600, 4096, 2200, 3800};
