//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect fullcare, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/fullcare.h"

extern s32 g_FullcareRingModel[];
extern s32 g_FullcarePillarModel[];

ModelRenderDesc g_MagicRing = {
    g_FullcareRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicRingMatrix = {0};
MATRIX* g_MagicRingWork = (MATRIX*)getScratchAddr(0);
BattleSpriteDesc g_MagicRisingSpark = {
    -32, -32, 0, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(2),
};
BattleSpriteDesc g_MagicCirclingSpark = {
    -32, -32, 0, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(2),
};
VectorWork* g_MagicSparkWork = (VectorWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPillar = {g_FullcarePillarModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicPillarMatrix = {{{0, 0, 0}, {0, 0x800, 0}, {0, 0, 0}}, {0, 0, 0}};
RECT g_MagicPalette = {128, 480, 16, 1};
s32 g_MagicPausedFrames = 0;
MATRIX* g_MagicPillarWork = (MATRIX*)getScratchAddr(0);
