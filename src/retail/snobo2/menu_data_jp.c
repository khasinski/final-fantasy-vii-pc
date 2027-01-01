//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "menu.h"
#include "../snobo/region.h"

// Where the pictures and characters of the menus are in the textures and on the screen in the first release.

#ifdef RETAIL_JP
#define UV(u, v) (((v) << 8) | (u))
#define UV_CLUT(u, v, clut) (((clut) << 16) | UV(u, v))
#define PLACE(x, y, u, v, w, h) SNOW_PAIR(x, y), UV_CLUT(u, v, SNOW_MENU_CLUT), SNOW_PAIR(w, h)

// The digits of a time from the last one, and the label with the two separators.
s16 g_SnowDigitX[SNOW_TIME_DIGITS] = {94, 86, 78, 64, 56, 42, 34};
u16 g_SnowRunTimeUv[3] = {UV(96, 0), UV(80, 0), UV(84, 0)};
u32 g_SnowRunTimeWh[3] = {SNOW_PAIR(30, 11), SNOW_PAIR(4, 11), SNOW_PAIR(6, 11)};
u16 g_SnowTimeX[3] = {0, 51, 72};
u16 g_SnowBestTimeUv[3] = {UV(90, 118), UV(80, 118), UV(84, 118)};
u32 g_SnowBestTimeWh[3] = {SNOW_PAIR(30, 9), SNOW_PAIR(4, 9), SNOW_PAIR(6, 9)};

SnowMenuItem g_SnowFinishItems[2] = {
    {PLACE(-22, 48, 0, 48, 44, 12)},
    {PLACE(-22, 64, 0, 72, 34, 12)},
};
SnowMenuItem g_SnowRunItems[3] = {
    {PLACE(-27, -24, 0, 48, 44, 12)},
    {PLACE(-27, -8, 0, 60, 56, 12)},
    {PLACE(-27, 8, 0, 72, 34, 12)},
};
SnowMenuItem g_SnowTrialItems[4] = {
    {PLACE(-32, -32, 0, 84, 72, 12)},
    {PLACE(-32, -16, 0, 48, 44, 12)},
    {PLACE(-32, 0, 0, 60, 56, 12)},
    {PLACE(-32, 16, 0, 72, 34, 12)},
};
SnowMenuItem g_SnowGhostItems[3] = {
    {PLACE(-27, -24, 0, 96, 58, 12)},
    {PLACE(-27, -8, 60, 96, 56, 12)},
    {PLACE(-27, 8, 46, 84, 50, 12)},
};

#include "rank_pictures.inc"

// The name of every line, and the most points that it can have, which stand after its points.
u32 g_SnowScoreLabels[SNOW_SCORE_LINES][6] = {
    {PLACE(-73, -56, 0, 24, 56, 12), PLACE(22, -56, 104, 12, 24, 11)},
    {PLACE(-73, -42, 56, 24, 34, 11), PLACE(22, -42, 104, 12, 24, 11)},
    {PLACE(-73, -28, 0, 36, 46, 11), PLACE(22, -28, 104, 24, 24, 11)},
    {PLACE(-73, -10, 46, 36, 44, 11), PLACE(22, -10, 104, 48, 24, 11)},
    {PLACE(-73, 8, 56, 72, 66, 11), PLACE(22, 8, 104, 48, 24, 11)},
};
u8 g_SnowRecordDigitX[SNOW_TIME_DIGITS] = {60, 52, 44, 30, 22, 8, 0};
#endif
