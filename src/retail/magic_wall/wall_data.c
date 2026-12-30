//! PSYQ=3.3 CC1=2.6.3
// Descriptors of the effect wall.
#include "../magic/effect_data.h"

extern s32 g_WallBarrierModel[];

ModelRenderDesc g_MagicBarrier = {g_WallBarrierModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicEcho = {g_WallBarrierModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
