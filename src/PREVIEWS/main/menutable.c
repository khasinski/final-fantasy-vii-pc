//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include "main/main_private.h"

#define SCROLL_FRAMES 4

static void PlayMenuSound(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundId;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

void SysMenuSetCursorMovement(MenuTable* table, s32 column, s32 row, s32 numColumns, s32 numRowsPerPage, s32 colOffset,
                              s32 rowOffset, s32 numTotalColumns, s32 numTotalRows, s32 scrollAnimX, s32 scrollAnimY,
                              s32 wrapModeX, s32 wrapModeY, u16 scrolling) {
    table->column = column;
    table->row = row;
    table->numColumns = numColumns;
    table->numRowsPerPage = numRowsPerPage;
    table->colOffset = colOffset;
    table->rowOffset = rowOffset;
    table->numTotalColumns = numTotalColumns;
    table->numTotalRows = numTotalRows;
    table->scrollAnimX = scrollAnimX;
    table->scrollAnimY = scrollAnimY;
    table->wrapModeX = wrapModeX;
    table->wrapModeY = wrapModeY;
    table->scrolling = scrolling;
}

void SysMenuHandleButtons(MenuTable* table) {
    if (table->scrolling == SCROLL_NONE) {
        if (g_Pad0KeysRepeat & PAD_UP) {
            table->row--;
            switch (table->wrapModeY) {
            case WRAP_NONE:
                if (table->row < 0) {
                    table->row = 0;
                    if (table->rowOffset > 0) {
                        table->rowOffset--;
                        table->scrollAnimY = -(SCROLL_FRAMES - 1);
                        table->scrolling = SCROLL_UP;
                        PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                    }
                } else {
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            case WRAP_SAME:
            case WRAP_NEXT:
                if (table->row < 0) {
                    table->row = table->numRowsPerPage - 1;
                }
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_DOWN) {
            table->row++;
            switch (table->wrapModeY) {
            case WRAP_NONE:
                if (table->row >= table->numRowsPerPage) {
                    table->row = table->numRowsPerPage - 1;
                    if (table->rowOffset < table->numTotalRows - table->numRowsPerPage) {
                        table->scrollAnimY = -1;
                        table->scrolling = SCROLL_DOWN;
                        PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                    }
                } else {
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            case WRAP_SAME:
            case WRAP_NEXT:
                if (table->row >= table->numRowsPerPage) {
                    table->row = 0;
                }
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_LEFT) {
            switch (table->wrapModeX) {
            case WRAP_NONE:
                table->column--;
                if (table->column < 0) {
                    table->column = 0;
                } else {
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            case WRAP_SAME:
                table->column--;
                if (table->column < 0) {
                    table->column = table->numColumns - 1;
                }
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                break;
            case WRAP_NEXT:
                if (table->column != 0 || table->row != 0 || table->rowOffset != 0) {
                    table->column--;
                    if (table->column < 0) {
                        table->column = table->numColumns - 1;
                        table->row--;
                        if (table->row < 0) {
                            table->row = 0;
                            if (table->rowOffset > 0) {
                                table->rowOffset--;
                                table->scrollAnimY = -(SCROLL_FRAMES - 1);
                                table->scrolling = SCROLL_UP;
                            }
                        }
                    }
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
            switch (table->wrapModeX) {
            case WRAP_NONE:
                table->column++;
                if (table->column >= table->numColumns) {
                    table->column = table->numColumns - 1;
                } else {
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            case WRAP_SAME:
                table->column++;
                if (table->column >= table->numColumns) {
                    table->column = 0;
                }
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                break;
            case WRAP_NEXT:
                if (table->column != table->numColumns - 1 || table->row != table->numRowsPerPage - 1 ||
                    table->rowOffset != table->numTotalRows - table->numRowsPerPage) {
                    table->column++;
                    if (table->column >= table->numColumns) {
                        table->column = 0;
                        if (table->row >= table->numColumns) { // does nothing, the column is 0 already
                            table->column = 0;
                        }
                        table->row++;
                        if (table->row >= table->numRowsPerPage) {
                            table->row = table->numRowsPerPage - 1;
                            if (table->rowOffset < table->numTotalRows - table->numRowsPerPage) {
                                table->scrollAnimY = -1;
                                table->scrolling = SCROLL_DOWN;
                            }
                        }
                    }
                    PlayMenuSound(SFX_MENU_CURSOR_MOVE);
                }
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_R1) {
            // Original quirk, for L1 too: a page cut short by the end of the list turns without the sound
            table->rowOffset += table->numRowsPerPage;
            if (table->rowOffset > table->numTotalRows - table->numRowsPerPage) {
                table->rowOffset = table->numTotalRows - table->numRowsPerPage;
            } else {
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
            }
        } else if (g_Pad0KeysRepeat & PAD_L1) {
            table->rowOffset -= table->numRowsPerPage;
            if (table->rowOffset < 0) {
                table->rowOffset = 0;
            } else {
                PlayMenuSound(SFX_MENU_CURSOR_MOVE);
            }
        }
    } else {
        switch (table->scrolling) {
        case SCROLL_UP:
            table->scrollAnimY++;
            if (table->scrollAnimY == 0) {
                table->scrolling = SCROLL_NONE;
                table->scrollAnimY = 0;
            }
            break;
        case SCROLL_DOWN:
            table->scrollAnimY--;
            if (table->scrollAnimY == -SCROLL_FRAMES) {
                table->scrolling = SCROLL_NONE;
                table->scrollAnimY = 0;
                table->rowOffset++;
            }
            break;
        }
    }
}
