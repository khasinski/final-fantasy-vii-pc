//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#define STAT_VALUE_X 74
#define STAT_DIGITS 5

#ifdef RETAIL_JP_INT
#include "../../PREVIEWS/overlays/statmenu/statmenu.c"
#elif defined(MENU_LOCALIZED)
#define STAT_SEPARATE_PAGES
#define STAT_LABEL_Y (-2)
#define DrawStatLabel SysMenuDrawString

#if defined(RETAIL_PAL_DE)
#define STAT_LABEL_SIZE 20
#define ELEMENT_MARGIN 77
#define STATUS_MARGIN 59
#define STATUS_INDENT 0
#define STATUS_RIGHT 364
#define LIMIT_LEVEL_X 222
#elif defined(RETAIL_PAL_ES)
#define STAT_LABEL_SIZE 30
#define ELEMENT_MARGIN 67
#define STATUS_MARGIN 35
#define STATUS_INDENT 4
#define STATUS_RIGHT 350
#define LIMIT_LEVEL_X 235
#elif defined(RETAIL_PAL_FR)
#define STAT_LABEL_SIZE 26
#define ELEMENT_MARGIN 69
#define STATUS_MARGIN 35
#define STATUS_INDENT 10
#define STATUS_RIGHT 350
#define LIMIT_LEVEL_X 212
#else
#define STAT_LABEL_SIZE 15
#define ELEMENT_MARGIN 45
#define STATUS_MARGIN 35
#define STATUS_INDENT 0
#define STATUS_RIGHT 350
#define LIMIT_LEVEL_X 212
#endif

// Only the second row of statuses goes to the extra buffers; in the translated PAL menus every page does.
#if defined(RETAIL_USA) || defined(RETAIL_PAL)
#define STAT_POLYS_FOR_IMMUNITIES
#endif

#include "../../PREVIEWS/overlays/statmenu/statmenu.c"
#endif
