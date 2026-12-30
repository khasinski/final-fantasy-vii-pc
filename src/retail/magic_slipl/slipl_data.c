//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect slipl.
#include "../magic/effect_data.h"
BattleSpriteDesc g_MagicSpark = {
    -16, -32, 0, 0, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 704, 256), getClut(112, 487),
};
MATRIX g_MagicSparkMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
