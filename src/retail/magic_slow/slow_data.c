//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect slow.
#include "../magic/effect_data.h"
#include "../magic/slow.h"

extern s32 g_SlowHandModel[];

SVECTOR g_MagicSpin = {0, 0, 0};
ModelRenderDesc g_MagicShell = {g_MagicClock, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicHand = {g_SlowHandModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
