//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect s_beam.
#include "../magic/effect_data.h"
#include "../magic/effect_prims.h"
#include "../magic/s_beam.h"

extern s32 g_SBeamCornerModel[];
extern SpriteAnim g_SBeamReticleAnim;
extern s32 g_SBeamBeamModel[];
extern s32 g_SBeamRingModel[];
extern SpriteAnim g_SBeamDebrisAnim;
extern s32 g_SBeamFlashModel[];

ModelRenderDesc g_MagicCornerModel = {g_SBeamCornerModel, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicCornerMat = {{{0x200, 0, 0}, {0, 0x200, 0}, {0, 0, 0x200}}, {0, 0, 0}};
SpriteRenderDesc g_MagicReticleDesc = {&g_SBeamReticleAnim, {128, 128, 128, SPRITE_POLY}};
MATRIX g_MagicReticleMat = {{{0x800, 0, 0}, {0, 0x800, 0}, {0, 0, 0x800}}, {0, 0, 0}};
SVECTOR g_MagicSightStart = {0, 0, 5000};
TILE g_MagicDarkTiles[2] = {
    {PRIM_LENGTH(3), 0, 128, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 0, 128, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};
ModelRenderDesc g_MagicBeamModel = {
    g_SBeamBeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicCoreModel = {g_MagicCoreMesh0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicCoreRot = {0, 0, 0};
ModelRenderDesc g_MagicRingModel = {g_SBeamRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicRingMat = {0};
SpriteRenderDesc g_MagicDebrisDesc = {&g_SBeamDebrisAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicFlashModel = {g_SBeamFlashModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicFlashMat = {0};
MATRIX* g_MagicFlashWork = (MATRIX*)getScratchAddr(0);
ModelRenderDesc g_MagicSubBeamModel = {
    g_SBeamBeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
