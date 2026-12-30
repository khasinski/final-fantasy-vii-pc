//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect altema, after its pictures and models.
#include "../magic/effect_data.h"

BattleSpriteDesc g_MagicStarSprite = {
    -16, -32, 0, 32, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 481),
};
MATRIX g_MagicStarMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
s16 g_MagicStageFade = 0;
s16 g_MagicPatternX[] = {
    40, -40, -38, 12, -8, 48, -8, -28, 36, 12, 14, -26, -44, 40, 20, -32, 16, -16, -24, -44, 32, 4, -28, 32
};
s16 g_MagicPatternY[] = {
    -32, -24, 26, 32, -20, 8, 20, 10, 24, -8, -24, -32, 24, -18, -24, -28, 32, -12, 38, -4, 20, 12, -24, -16
};
s16 g_MagicPatternZ[] = {
    -16, -16, -14, -14, -12, -16, -12, -10, -12, -8, -14, -16, -16, -14, -10, -18, -12, -12, -10, -16, -10, -18, -14,
    -12
};
