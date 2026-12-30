//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#define RETAIL // the text codes of the Latin font
#define NAME_MENU_LATIN
#if defined(RETAIL_PAL_DE)
#define KEYBOARD_COLUMNS 11
#define KEYBOARD_LINES 9
#define LATIN_X 40
#define COMMAND_X 294
#define COMMAND_LABEL_SIZE 10
#elif defined(RETAIL_PAL_ES)
#define KEYBOARD_COLUMNS 12
#define KEYBOARD_LINES 7
#define LATIN_X 38
#define COMMAND_X 294
#define COMMAND_LABEL_SIZE 12
#else
#define KEYBOARD_COLUMNS 10
#define KEYBOARD_LINES 9
#define LATIN_X 48
#define COMMAND_X 304
#ifdef RETAIL_PAL_FR
#define COMMAND_LABEL_SIZE 12
#else
#define COMMAND_LABEL_SIZE 8
#endif
#endif
#endif
#define NAME_MENU_RETAIL
#include "../../PREVIEWS/overlays/namemenu/namemenu.c"
