//! PSYQ=3.3 G=0 COMM=true
#define RETAIL_GAME
#include "../world_features.h"
#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT)
#define RETAIL_LICENSE_SCREEN
#ifndef RETAIL_USA
#define RETAIL_PAL_VIDEO
#endif
#endif

#include "../../PREVIEWS/main/main.c"
