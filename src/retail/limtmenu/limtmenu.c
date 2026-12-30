//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#define LIMIT_CONFIRM_X 8
#define LIMIT_CONFIRM_NEXT_X 8
#if defined(RETAIL_PAL_DE)
#define LIMIT_TEXT_SIZE 32
#define LIMIT_COMMAND_WIDTH 68
#define LIMIT_LEVEL_X 260
#elif defined(RETAIL_PAL_FR)
#define LIMIT_TEXT_SIZE 40
#define LIMIT_COMMAND_WIDTH 72
#define LIMIT_LEVEL_X 250
#elif defined(RETAIL_PAL_ES)
#define LIMIT_TEXT_SIZE 40
#define LIMIT_COMMAND_WIDTH 48
#define LIMIT_LEVEL_X 260
#else
#define LIMIT_TEXT_SIZE 36
#define LIMIT_COMMAND_WIDTH 48
#define LIMIT_LEVEL_X 250
#endif
#endif
#include "../../PREVIEWS/overlays/limtmenu/limtmenu.c"
