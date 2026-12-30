#ifndef RETAIL_SAVEMENU_LAYOUT_H
#define RETAIL_SAVEMENU_LAYOUT_H

#include "../menu_layout.h"

// Label and message sizes are byte strides in the on-disc string tables. The fit switches instead
// measure rendered text in pixels. Title and Save use separate slot windows, so French adjusts
// only the latter. Spanish Rev 1 inherits RETAIL_PAL_ES from menu_layout.h.
#ifdef MENU_LOCALIZED
#if defined(RETAIL_PAL_DE)
#define SAVE_LABEL_SIZE 40
#define SAVE_MESSAGE_SIZE 66
#define TITLE_FIT_SLOTS
#define SAVE_FIT_SLOTS
#define SAVE_FIT_CONFIRM
#elif defined(RETAIL_PAL_FR)
#define SAVE_LABEL_SIZE 50
#define SAVE_MESSAGE_SIZE 64
#define SAVE_FIT_SLOTS
#elif defined(RETAIL_PAL_ES)
#define SAVE_LABEL_SIZE 36
#define SAVE_MESSAGE_SIZE 68
#define TITLE_FIT_SLOTS
#define SAVE_FIT_SLOTS
#define SAVE_FIT_CONFIRM
#else
#define SAVE_LABEL_SIZE 36
#define SAVE_MESSAGE_SIZE 48
#endif
#elif defined(RETAIL_JP_INT)
#define SAVE_LABEL_SIZE 34
#define SAVE_MESSAGE_SIZE 30
#define SAVE_FIT_CONFIRM
#endif

#ifdef MENU_LOCALIZED
// The slot list remains visible behind the format prompt.
// A separate function would prevent GCC 2.7 from sharing the slot window address with the cursor.
#define DRAW_CARD_SLOTS(window, rect) {                                                                                \
    SysMenuDrawString((window).x + 12, (window).y + 5, g_SaveLabels[SAVE_STR_SLOT_1],                                  \
                      g_MemCardSlotStatus[CARD_SLOT_1][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);                \
    SysMenuDrawString((window).x + 12, (window).y + 17, g_SaveLabels[SAVE_STR_SLOT_2],                                 \
                      g_MemCardSlotStatus[CARD_SLOT_2][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);                \
    setRECT(&(rect), 0, 0, 256, 256);                                                                                  \
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &(rect));                                                                  \
    SysMenuDrawWindow(&(window));                                                                                      \
}
#endif

#endif
