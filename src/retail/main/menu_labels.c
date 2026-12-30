//! PSYQ=3.3 G=0 COMM=true
// The labels of the main menu.
#include "../menu_layout.h"

#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define LABELS_FILE "labels/ja.inc"
#elif defined(RETAIL_PAL_DE)
#define LABELS_FILE "labels/de.inc"
#elif defined(RETAIL_PAL_FR)
#define LABELS_FILE "labels/fr.inc"
#elif defined(RETAIL_PAL_ES)
#define LABELS_FILE "labels/es.inc"
#else
#define LABELS_FILE "labels/en.inc"
#endif
#include <game.h>

u8 g_UnusedLabel[] = {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */;
u8 g_MenuLabels[][MENU_LABEL_SIZE] = {
#include LABELS_FILE
};
