//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true
#include "../menu_layout.h"

#define RETAIL_MAIN_MENU
#if defined(RETAIL_PAL_DE)
#define LEVEL_LABEL "ＥＢ"
#define RESULT_LEVEL_X 123
#define RESULT_NEXT_X 184
#define MAIN_LIMIT_X 258
#elif defined(RETAIL_PAL_FR)
#define LEVEL_LABEL "ＮＶ"
#define RESULT_LEVEL_X 117
#define RESULT_NEXT_X 208
#define MAIN_LIMIT_X 234
#elif defined(RETAIL_PAL_ES)
#define HP_LABEL "ＰＧ"
#define MP_LABEL "ＰＭ"
#define LEVEL_LABEL "ＮＶ"
#define RESULT_LEVEL_X 127
#define RESULT_NEXT_X 208
#define MAIN_LIMIT_X 260
#endif

#if defined(MENU_LOCALIZED) && !defined(RETAIL_USA)
#define MENU_PAL_VIDEO
// English PAL leaves out RESULT_FIT_NOTICE; only DE/FR/ES fit the notice line.
#ifndef RETAIL_PAL
#define RESULT_FIT_NOTICE
#endif
#endif
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define RESULT_JAPANESE
#endif
#include "../../PREVIEWS/main/menu.c"
