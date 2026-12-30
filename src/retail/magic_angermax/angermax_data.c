//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect angermax, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/effect_prims.h"
#include "../magic/angermax.h"

extern s32 g_AngermaxHitModel[];
extern s32 g_AngermaxMuzzleModel[];
extern s32 g_AngermaxMuzzleTipModel[];

ModelRenderDesc g_MagicHit = {
    g_AngermaxHitModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicExplosion = {&g_MagicExplosionFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
// not used
CVECTOR g_MagicUnusedColor = {255, 128, 64, PRIM_TILE | PRIM_TRANS};
ProjectWork* g_MagicProjectWork = (ProjectWork*)getScratchAddr(0);
MagicHitWork* g_MagicHitWork = (MagicHitWork*)getScratchAddr(0);
SVECTOR g_MagicFloorCorner0 = {-1000, 0, -1000};
SVECTOR g_MagicFloorCorner1 = {1000, 0, -1000};
SVECTOR g_MagicFloorCorner2 = {-1000, 0, 1000};
SVECTOR g_MagicFloorCorner3 = {1000, 0, 1000};
MATRIX g_MagicFloorMatrix = {{{0x2000, 0, 0}, {0, 0x2000, 0}, {0, 0, 0x2000}}, {0, 0, 0}};
SVECTOR g_MagicFloorRotation = {0, 0, 0};
SVECTOR g_MagicTipOffset = {0, 0, -150};
VectorWork* g_MagicFloorWork = (VectorWork*)getScratchAddr(0);
MATRIX g_MagicMuzzleMatrix = {{{0x3000, 0, 0}, {0, 0, 0x3000}, {0, -0x3000, 0}}, {0, 0, -150}};
MATRIX g_MagicMuzzleTipMatrix = {{{0, 0, 0x400}, {0, 0x400, 0}, {-0x400, 0, 0}}, {0, 0, -650}};
ModelRenderDesc g_MagicMuzzle = {g_AngermaxMuzzleModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicMuzzleTip = {
    g_AngermaxMuzzleTipModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX* g_MagicMuzzleWork = (MATRIX*)getScratchAddr(0);
s32 g_MagicTarget = 0;
// not used
s32 g_MagicUnusedTarget = 0;
s16 g_MagicHitFrames[] = {8, 10, 12, 14, 16, 18, 22, 24, 26, 28, 30, 32, 35, 37, 39, 41, 43, 45, 46};
