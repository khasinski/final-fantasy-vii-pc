//! PSYQ=3.3 CC1=2.6.3
// The settings and tables of the effect aeroga.
#include "../magic/effect_data.h"
#include "../magic/aeroga.h"

s16 g_MagicBrightness = 16;
s16 g_MagicFinished = 0;
MagicRgb16 g_MagicStripColors[STRIP_COLORS] = {
    {31, 3, 3},
    {31, 16, 6},
    {31, 31, 11},
    {0, 27, 9},
    {8, 31, 30},
    {4, 15, 29},
    {19, 0, 29},
};
s16 g_MagicSpiralHeights[SPIRAL_COUNT + 1] = {0, 8, 4, 2, 6, 1, 3, 5, 7};
