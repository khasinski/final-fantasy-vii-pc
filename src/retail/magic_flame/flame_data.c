//! PSYQ=3.3 CC1=2.6.3
// The settings of the effect flame, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/flame.h"

s32 g_MagicMixedClut = 0; // changes between 0 and BLUE_CLUT with each group of flames, for the mixed style
MagicStreamWork* g_MagicStreamWork = (MagicStreamWork*)getScratchAddr(0);
SVECTOR g_MagicRightMuzzle = {-300, -400, -1061};
SVECTOR g_MagicLeftMuzzle = {300, -400, -1061};
MagicMuzzleWork* g_MagicMuzzleWork = (MagicMuzzleWork*)getScratchAddr(0);
