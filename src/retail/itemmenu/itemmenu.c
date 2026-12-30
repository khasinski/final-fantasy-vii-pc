//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
// The translated names are long: the list has one column, beside the party.
#define ITEM_ONE_COLUMN

#if defined(RETAIL_PAL_DE)
#define TAB_LABEL_SIZE 18
#define TAB_WIDTH 72
#define LIMIT_MANUAL_TEXT_SIZE 40
#elif defined(RETAIL_PAL_ES)
#define TAB_LABEL_SIZE 20
#define TAB_WIDTH 64
#define LIMIT_MANUAL_TEXT_SIZE 40
#elif defined(RETAIL_PAL_FR)
#define TAB_LABEL_SIZE 14
#define TAB_WIDTH 56
#define LIMIT_MANUAL_TEXT_SIZE 60
#else
#define TAB_LABEL_SIZE 12
#define TAB_WIDTH 56
#define LIMIT_MANUAL_TEXT_SIZE 34
#endif
#endif // MENU_LOCALIZED

#include "../../PREVIEWS/overlays/itemmenu/itemmenu.c"
