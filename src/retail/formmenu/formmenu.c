//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#if defined(RETAIL_PAL_ES)
#define FORM_TEXT_SIZE 40
#define FORM_STAT_SIZE 40
#else
#define FORM_TEXT_SIZE 38
#define FORM_STAT_SIZE 22
#endif
#ifdef RETAIL_PAL_DE
#define FORM_TITLE_X 286
#else
#define FORM_TITLE_X 294
#endif
// x of an experience label: the labels end at the same place
#ifdef RETAIL_PAL_DE
#define FORM_LABEL_POSITION(base, width) ((base) + 242 - (width))
#elif defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES)
#define FORM_LABEL_POSITION(base, width) ((base) - (width) + 244)
#else
#define FORM_LABEL_POSITION(base, width) ((base) + 214 - (width))
#endif
#include "../../PREVIEWS/overlays/formmenu/formmenu.c"
#endif
