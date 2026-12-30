//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect shinra.
#include "../magic/effect_data.h"
#include "../magic/shinra.h"

extern s32 g_ShinraRingModel[];
extern s32 g_ShinraBeamModel[];

SVECTOR g_MagicRingRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicRing = {
    g_ShinraRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicBeamFade = 0;
VECTOR g_MagicBeamScale = {0, 0, 0};
SVECTOR g_MagicBeamRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBeam = {g_ShinraBeamModel, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicFlashRed = 240;
s16 g_MagicFlashLevel = 240;
