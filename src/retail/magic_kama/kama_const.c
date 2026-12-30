//! PSYQ=3.3 CC1=2.6.3
// A constant of the effect kama in front of its code.
#include "../magic/effect_data.h"

extern s32 g_KamaSickleModel[];

const ModelRenderDesc g_MagicSickle = {g_KamaSickleModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
