//! PSYQ=3.3 CC1=2.6.3
// Settings of the effect escape, in which the tiles of the screen fly apart.
#include "../magic/escape.h"

s32 g_MagicEscapeBuffer = 0; // which of the two polygons of a tile is drawn
s32 g_MagicEscapeWave = 0;
VECTOR g_MagicEscapeScale = {0x4000, 0x4000, 0x4000};
