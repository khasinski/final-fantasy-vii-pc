//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect konoha, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_KonohaLeafModel1[];
extern s32 g_KonohaLeafModel2[];
extern s32 g_KonohaLeafModel3[];

s16 g_MagicLeafLevel = 0;
VECTOR g_MagicLeafScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicLeaf = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicLeafModels[3] = {g_KonohaLeafModel1, g_KonohaLeafModel2, g_KonohaLeafModel3};
