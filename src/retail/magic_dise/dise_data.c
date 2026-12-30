//! PSYQ=3.3 CC1=2.6.3
// The settings of the effect dise, after its pictures and models.
#include "../magic/effect_data.h"

// Where each side of the die faces, by the number rolled. The numbers have four bits, so the six sides repeat.
VECTOR g_MagicDieFaces[] = {
    {0, -0x1000, 0},
    {0, 0, -0x1000},
    {0x1000, 0, 0},
    {-0x1000, 0, 0},
    {0, 0, 0x1000},
    {0, 0x1000, 0},
    {0, -0x1000, 0},
    {0, 0, -0x1000},
    {0x1000, 0, 0},
    {-0x1000, 0, 0},
    {0, 0, 0x1000},
    {0, 0x1000, 0},
    {0, -0x1000, 0},
    {0, 0, -0x1000},
    {0x1000, 0, 0},
    {-0x1000, 0, 0},
};
VECTOR g_MagicUp = {0, -0x1000, 0};
VECTOR g_MagicForward = {0, 0, -0x1000};
