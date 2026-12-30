//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect rakuseki.
#include "../magic/effect_data.h"
#include "../magic/rakuseki.h"

extern s32 g_RakusekiHalfModel[];
extern s32 g_RakusekiHalfModel2[];

VECTOR g_MagicHalfScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicHalf = {g_RakusekiBoulderModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicHalfModels[2] = {g_RakusekiHalfModel, g_RakusekiHalfModel2};
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedHalfWord = 0;
