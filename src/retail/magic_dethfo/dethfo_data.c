//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect dethfo, after its pictures and models.
#include "../magic/effect_data.h"

s16 g_MagicSineTable[1025] = {
#include "../magic/sine_quarter.h"
};
BattleSpriteDesc g_MagicSpark = {
    -16, -16, 0, 32, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 481),
};
