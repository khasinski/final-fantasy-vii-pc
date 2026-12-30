//! PSYQ=3.3 CC1=2.6.3 COMM=true
#include <game.h>
#include "retail_files.h"
#include "ending.h"

#define RETAIL_ENDING_FILES
#define ENDING_FILE(name) DISC_FILE(name##_BIN)

// JP still has the credits of the demo
#ifndef RETAIL_JP
#define RETAIL_ENDING
#define FILE_BUFFER PSX_RAM(0x800D0000)
#define MOVIE_BUFFER PSX_RAM(0x801A0000)
#ifdef RETAIL_JP_INT
#define TIM_BUFFER PSX_RAM(0x80180000)
#define ROLL_X 32
#define ROLL_TOP -200
#else
#define TIM_BUFFER PSX_RAM(0x80120000)
#define ROLL_X 24
#define ROLL_TOP -16
#define ROLL_REMOVES_FIRST
#endif
#endif

#include "../../PREVIEWS/overlays/ending/ending.c"
