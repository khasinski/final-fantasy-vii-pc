//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#if defined(RETAIL_PAL_ES)
#define MAGIC_LABEL_SIZE 40
#define MAGIC_OWN_POLYS
#elif defined(RETAIL_PAL_DE)
#define MAGIC_LABEL_SIZE 22
#elif defined(RETAIL_PAL_FR)
#define MAGIC_LABEL_SIZE 26
#else
#define MAGIC_LABEL_SIZE 20
#endif
#define DrawSupportLabel SysMenuDrawString
#define SUPPORT_HEADER_Y 10
#define SUPPORT_NAME_X 149
#define SUPPORT_NAME_Y 24
#define SUPPORT_COUNT_X 184
#define SUPPORT_TIMES_X 206
#define SUPPORT_TURBO_X 189
#include "../../PREVIEWS/overlays/mgicmenu/mgicmenu.c"
#endif
