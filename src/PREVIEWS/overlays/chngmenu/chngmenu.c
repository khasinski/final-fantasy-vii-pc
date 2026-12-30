//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

s32 g_ChngMenuState = -1; // index of the active table
MenuRect g_ChngWindows[2] = {
    {0, 5, 364, 24},
    {0, 29, 364, 195},
};
u8 g_ChngUnderConstruction[] = {0x53, 0x69, 0x17, 0x61, 0xA1, 0x69, 0xFF} /* "こうじちゅう" */; // "under construction"
MenuTable g_ChngMenuTables[3];

void CHNGMENU_Init(void) {
    s32 unused[2]; // unused, but the original has room for it on the stack

    SysMenuSetCursorMovement(&g_ChngMenuTables[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ChngMenuTables[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    g_ChngMenuState = 0;
}

// Placeholder screen: only the cursor moves, Cross goes back to the main menu.
void CHNGMENU_Main(void) {
    s32 unused[4]; // unused, but the original has room for it on the stack
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (g_ChngMenuState == 0) {
        SysMenuDrawCursor(0, g_ChngWindows[1].y + g_ChngMenuTables[0].row * 64 + 32);
    }
    SysMenuDrawString(16, 11, g_ChngUnderConstruction, TEXT_WHITE);
    for (i = 0; i < LEN(g_ChngWindows); i++) {
        SysMenuDrawWindow(&g_ChngWindows[i]);
    }
    SysMenuHandleButtons(&g_ChngMenuTables[g_ChngMenuState]);
    if (g_Pad0KeysRepeat & PAD_CROSS) {
        SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
        SysMenuLoadMenuFileById(YAMA_NONE);
    }
}

void CHNGMENU_Exit(void) {}
