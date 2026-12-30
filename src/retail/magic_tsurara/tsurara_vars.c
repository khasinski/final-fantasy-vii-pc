//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect tsurara.
#include "../magic/effect_data.h"

extern s32 g_TsuraraIcicleModel[];
extern s32 g_TsuraraIcicleModel2[];
extern s32 g_TsuraraIcicleModel3[];

VECTOR g_MagicIcicleScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicIcicle = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicIcicleModels[3] = {g_TsuraraIcicleModel, g_TsuraraIcicleModel2, g_TsuraraIcicleModel3};
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedIcicleWord = 0;
