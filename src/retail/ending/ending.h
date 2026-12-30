#ifndef RETAIL_ENDING_H
#define RETAIL_ENDING_H

#include <common.h>

// What the logo at the start of the game (ending_logo.c) shares with the ending itself (ending.c)
#if !defined(RETAIL_USA) && !defined(RETAIL_JP) && !defined(RETAIL_JP_INT)
#define ENDING_SCREEN_Y 24 // of the European releases: the first line of the picture on the screen
#endif

void SetGameResolution(s32 w, s32 h, s32 dist, u8 r, u8 g, u8 b);
s32 StartFrame(s32 sync);

#endif
