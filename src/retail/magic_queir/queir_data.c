//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect queir.
#include "../magic/effect_data.h"
s16 g_MagicSineTable[1025] = {
#include "../magic/sine_quarter.h"
};
BattleSpriteDesc g_MagicDust = {
    -16, -32, 128, 128, 31, 31, 128, 128, 128, SPRITE_POLY, PAGE(1, 832, 0), PALETTE(3),
};
MATRIX g_MagicDustMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
