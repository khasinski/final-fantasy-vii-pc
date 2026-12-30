//! PSYQ=3.3 CC1=2.6.3
// The tables of the effect carel. It has no pictures and models of its own.
#include "../magic/effect_data.h"

u8 g_MagicSparkleColumns[9] = {0, 0x20, 0x40, 0x60, 0x80, 0xA0, 0xC0, 0xE0, 0};
s16 g_MagicSparkleCluts[5] = {
    getClut(112, 480), getClut(112, 481), getClut(112, 485), getClut(112, 482), getClut(112, 483),
};
