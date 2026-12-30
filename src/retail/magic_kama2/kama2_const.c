//! PSYQ=3.3 CC1=2.6.3
// A constant of the effect kama2 in front of its code.
#include "../magic/effect_data.h"

extern s32 g_Kama2SickleModel[];

const ModelRenderDesc g_MagicSickle = {g_Kama2SickleModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
