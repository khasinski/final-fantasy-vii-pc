//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#define DrawConfigLabel SysMenuDrawString
#if defined(RETAIL_PAL_DE)
#define CONFIG_OWN_POLYS
#define CONFIG_LABEL_SIZE 54
#define CONFIG_NUMBER_X 149
#define CONFIG_FAST_X 152
#define BUTTON_WINDOW_WIDTH 150
#elif defined(RETAIL_PAL_ES)
#define CONFIG_OWN_POLYS
#define CONFIG_LABEL_SIZE 70
#define CONFIG_NUMBER_X 145
#define CONFIG_FAST_X 143
#define BUTTON_WINDOW_WIDTH 156
#elif defined(RETAIL_PAL_FR)
#define CONFIG_OWN_POLYS
#define CONFIG_LABEL_SIZE 68
#define CONFIG_NUMBER_X 149
#define CONFIG_FAST_X 157
#define BUTTON_WINDOW_WIDTH 130
#else
#define CONFIG_LABEL_SIZE 48
#define CONFIG_NUMBER_X 149
#define CONFIG_FAST_X 157
#define BUTTON_WINDOW_WIDTH 120
#endif
#include "../../PREVIEWS/overlays/cnfgmenu/cnfgmenu.c"
#endif
