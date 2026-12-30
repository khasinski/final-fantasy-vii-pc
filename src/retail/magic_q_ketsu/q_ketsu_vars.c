//! PSYQ=3.3 CC1=2.6.3
// Descriptors of the effect q_ketsu.
#include "../magic/effect_data.h"

extern s32 g_QKetsuCapModel[];

ModelRenderDesc g_MagicCap = {g_QKetsuCapModel, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
