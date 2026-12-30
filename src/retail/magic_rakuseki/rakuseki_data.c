//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect rakuseki.
#include "../magic/effect_data.h"
#include "../magic/rakuseki.h"

VECTOR g_MagicBoulderScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicBoulder = {g_RakusekiBoulderModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
