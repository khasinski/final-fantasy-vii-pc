//! PSYQ=3.3 CC1=2.6.3
// Settings of the effect siva.
#include "../magic/effect_data.h"
#include "../magic/siva.h"
#include "../magic/work_types.h"

SVECTOR g_MagicHandOffset = {0, 0, -500};
VectorWork* g_MagicHandWork = (VectorWork*)getScratchAddr(0);
SVECTOR g_MagicSummonOffset = {0, -3000, 0};
SVECTOR* g_MagicSummonWork = (SVECTOR*)getScratchAddr(0);
