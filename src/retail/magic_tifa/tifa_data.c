//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect tifa, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/effect_prims.h"
#include "../magic/tifa_attack.h"

extern s32 g_MagicDolphinModel[];
#undef g_TifaDolphinVertices1
#define g_TifaDolphinVertices1 ((SVECTOR*)(g_MagicDolphinModel + 1)) // those in the model
extern SVECTOR g_TifaDolphinVertices2[];
extern SVECTOR g_TifaDolphinVertices3[];
extern SVECTOR g_TifaDolphinVertices4[];
extern SVECTOR g_TifaDolphinVertices5[];
extern SVECTOR g_TifaDolphinVertices6[];
extern SVECTOR g_TifaDolphinVertices7[];
extern SVECTOR g_TifaDolphinVertices8[];
extern SVECTOR g_TifaDolphinVertices9[];
extern SVECTOR g_TifaDolphinVertices10[];
extern SVECTOR g_TifaDolphinVertices11[];
extern SVECTOR g_TifaDolphinVertices12[];
extern SVECTOR g_TifaDolphinVertices13[];
extern SpriteAnim g_TifaHitBurstAAnim;
extern SpriteAnim g_TifaHitBurstBAnim;
extern SpriteAnim g_TifaRiseDropAnim;
extern s32 g_TifaDebrisModel1[];
extern s32 g_TifaDebrisModel2[];
extern s32 g_TifaDebrisModel3[];

SVECTOR* g_MagicDolphinFrames[] = {
    g_TifaDolphinVertices1,
    g_TifaDolphinVertices2,
    g_TifaDolphinVertices3,
    g_TifaDolphinVertices4,
    g_TifaDolphinVertices5,
    g_TifaDolphinVertices6,
    g_TifaDolphinVertices7,
    g_TifaDolphinVertices8,
    g_TifaDolphinVertices9,
    g_TifaDolphinVertices10,
    g_TifaDolphinVertices11,
    g_TifaDolphinVertices12,
    g_TifaDolphinVertices13,
};
// Drawn over the finished picture of the ground. Its only texel, g_MagicMaskTexel, is black with the mask bit: nothing
// gets brighter, but every pixel has the bit then, and black ones are not holes in the texture.
POLY_FT4 g_MagicStageMask = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS,
    0, 0, 255, 255, 0,
    128, 0, 255, 255, TPAGE(2, 1, 768, 0),
    0, 128, 255, 255, 0,
    128, 128, 255, 255, 0,
};
POLY_F4 g_MagicStageClear = {PRIM_LENGTH(5), 0, 0, 0, PRIM_POLY_F4, 0, 0, 128, 0, 0, 128, 128, 128};
SpriteRenderDesc g_MagicHitBurstA = {&g_TifaHitBurstAAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicHitBurstB = {&g_TifaHitBurstBAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBlast = {&g_TifaHitBurstBAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s32 g_MagicFlashScales[] = {512, 1280, 4096, 1024, 256};
s32 g_MagicGlintScales[] = {2560, 4096, 1024};
SpriteRenderDesc g_MagicRiseDrop = {&g_TifaRiseDropAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// When the flashes of Dolphin Blow appear, and how high
s32 g_MagicFlashFrames[6] = {9, 10, 12, 15, 16, 18};
s32 g_MagicFlashHeights[6] = {-200, -600, -900, -1100, -1500, -2000};
VECTOR g_MagicFallShellAxis = {0, 0x1000, 0};
s32* g_MagicDebrisModels[] = {g_TifaDebrisModel1, g_TifaDebrisModel2, g_TifaDebrisModel3};
RECT g_MagicGroundArea = {768, 0, 128, 128};
// The scale of a rock is the second number divided by the first.
s32 g_MagicRockSizes[ROCK_MODELS] = {600, 550, 750};
s32 g_MagicRockScales[ROCK_MODELS] = {400, 350, 550};
// Both unused copies name the Final Heaven texture archive.
char g_MagicTifaTifaLzsPath[] = "x:/master/battle/data/magic/read/tifatifa.lzs";
char g_MagicTifaTifaLzsPathCopy[] = "x:/master/battle/data/magic/read/tifatifa.lzs";
u32 g_MagicMaskTexel[] = {0x80008000};
RECT g_MagicMaskRect = {1022, 255, 2, 1};
