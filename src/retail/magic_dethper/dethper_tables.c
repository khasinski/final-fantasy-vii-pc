//! PSYQ=3.3 CC1=2.6.3
// A table of the effect dethper between its models and its settings.
#include "../magic/effect_data.h"

// not used: the effect asks rsin()
s16 g_MagicSineTable[1025] = {
#include "../magic/sine_quarter.h"
};
