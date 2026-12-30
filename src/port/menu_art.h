#ifndef PORT_MENU_ART_H
#define PORT_MENU_ART_H

#include <common.h>

// Draws with the window frames, the font and the hand of the game's menus, on a picture of the port. Coordinates are
// pixels of the game's menu screen.

#define MENU_WIDTH 368
#define MENU_HEIGHT 240
#define MENU_DIM_ROWS 3 // below the picture: one clear row, then the shade that covers the rest of the window

extern u32 g_MenuPicture[(MENU_HEIGHT + MENU_DIM_ROWS) * MENU_WIDTH]; // R, G, B, A in memory, multiplied by A

// Unpacks INIT/WINDOW.BIN. Before the game starts: it uses the game's unpacker. 0 = failed.
s32 MenuArtLoad(void);
void MenuArtClear(void);
void MenuArtWindow(s32 x, s32 y, s32 w, s32 h); // in the player's window colors
s32 MenuArtTextWidth(const char* text);
s32 MenuArtText(s32 x, s32 y, const char* text, s32 color); // ASCII and TEXT_*, returns the x after it
void MenuArtHand(s32 x, s32 y);
void MenuArtScrollbar(s32 x, s32 y, s32 h, s32 first, s32 visible, s32 total);
void MenuArtSlider(s32 x, s32 y, s32 w, s32 value, s32 max);

#endif
