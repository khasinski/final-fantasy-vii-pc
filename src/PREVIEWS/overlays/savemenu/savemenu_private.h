#ifndef SAVEMENU_PRIVATE_H
#define SAVEMENU_PRIVATE_H

// A card slot selects a physical device. A row selects one of three visible files on that card.
// Scroll up changes rowOffset at the start of the animation, scroll down at the end. In both
// directions the extra fourth row is clipped to the list window.
#define SAVE_VISIBLE_ROWS 3
#define SAVE_ROW_HEIGHT 64
#define SAVE_LIST_TOP 29
#define SAVE_EMPTY_LABEL_Y (SAVE_LIST_TOP + 26)
#define SAVE_CURSOR_Y (SAVE_LIST_TOP + 27)
#define SAVE_SCROLL_FRAMES 8
#define SAVE_SCROLL_STEP (SAVE_ROW_HEIGHT / SAVE_SCROLL_FRAMES)
#define SAVE_ROW_Y(table, row, y) ((row) * SAVE_ROW_HEIGHT + (y) + (table).scrollAnimY * SAVE_SCROLL_STEP)

// Each bank in g_MemcardEvents uses the same CardEventCode indices. TestEvent consumes the event.
#define CARD_SW_BASE 0
#define CARD_HW_BASE 4

#endif
