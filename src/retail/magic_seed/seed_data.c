//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect seed.
#include "../magic/effect_data.h"

extern s32 g_SeedSeedModel[];
extern s32 g_SeedSmallSeedModel[];

VECTOR g_MagicSeedScale = {0x200, 0x200, 0x200};
ModelRenderDesc g_MagicSeed = {g_SeedSeedModel, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicSmallSeed = {g_SeedSmallSeedModel, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
