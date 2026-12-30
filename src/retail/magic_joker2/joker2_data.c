//! PSYQ=3.3 CC1=2.6.3
// The settings of the effect joker2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/clock.h"

VECTOR g_MagicCardForward = {0, 0, -0x1000};
VECTOR g_MagicCardAxis = {0x1000, 0, 0};
s16 g_MagicClockTrailAngles[HAND_IMAGES] = {0x700, 0x600, 0x500, 0x400};
s16 g_MagicClockTrailFades[HAND_IMAGES] = {0x800, 0xC00, 0xD00, 0xE00};
