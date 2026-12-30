//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect tsurara.
#include "../magic/effect_data.h"

extern s32 g_TsuraraBurstModel[];

MATRIX g_MagicBurstMatrix = {0};
ModelRenderDesc g_MagicBurst = {
    g_TsuraraBurstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
