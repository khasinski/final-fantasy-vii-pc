//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect h_blow, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/work_types.h"
#include "../magic/h_blow.h"

extern s32 g_HBlowBurstModel[];
extern s32 g_HBlowRingModel[];

ModelRenderDesc g_MagicBurst = {
    g_HBlowBurstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ScaleWork* g_MagicBurstWork = (ScaleWork*)getScratchAddr(0);
ModelRenderDesc g_MagicRing = {g_HBlowRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ScaleWork* g_MagicRingWork = (ScaleWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicFlame = {&g_MagicFlameFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelWork* g_MagicFlameWork = (ModelWork*)getScratchAddr(0);
ModelRenderDesc g_MagicShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicShadowMatrix = {0};
VectorWork* g_MagicThrownWork = (VectorWork*)getScratchAddr(0);
SVECTOR* g_MagicCasterPos = (SVECTOR*)getScratchAddr(0);
