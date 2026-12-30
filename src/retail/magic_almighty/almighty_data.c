//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect almighty, after its pictures and models.
#include "../magic/effect_data.h"

BattleSpriteDesc g_MagicSparkle = {
    -16, -16, 0, 64, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 485),
};
// of each frame; the last three are never read
u8 g_MagicSparkleColumns[] = {
    0, 0x20, 0x40, 0x60, 0x80, 0xA0, 0x80, 0x60, 0x80, 0xA0, 0x80, 0x60, 0x80, 0xA0, 0xC0, 0xE0, 0, 0, 0, 0
};
SVECTOR g_MagicDirection = {0, 0, 0};
// not used
s32 g_MagicUnusedCount = 100;
