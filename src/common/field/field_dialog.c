//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>

// The world map shares the window code but supplies its own name limit and text buffer.
#if defined(RETAIL_AFTER_JP) && !defined(RETAIL_JP_INT) && !defined(WORLD_DIALOG)
#define FIELD_LATIN_TEXT
#define NAME_LENGTH 9
#endif

#include <libetc.h>
#include "field/field_private.h"

#define PRINT_WINDOW_BUSY()                                                                                            \
    if (g_DebugLevel & DEBUG_ANY) {                                                                                    \
        FieldDebugPrintValue("mes busy=", window, 1);                                                                  \
    }
// The text starts with the number of strings, then the offsets of all of them.
#define FIND_STRING(str, id)                                                                                           \
    str = g_FieldText;                                                                                                 \
    str += g_FieldText[(id) * 2 + 2];                                                                                  \
    str += g_FieldText[(id) * 2 + 3] << 8

#ifndef NAME_LENGTH
#define NAME_LENGTH 6
#endif
// Of a number or a string that is put into the text, with its end mark
#ifndef WINDOW_BUFFER_LENGTH
#define WINDOW_BUFFER_LENGTH 16
#endif

// 0 to 9 and A to F in the font
#ifdef FIELD_LATIN_TEXT
u8 g_DialogDigitCharacters[16] = {16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 33, 34, 35, 36, 37, 38};
#else
u8 g_DialogDigitCharacters[16] = {51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 180, 181, 182, 183, 184, 185};
#endif

u8* g_WindowStringPtr[NUM_WINDOWS];
s16 g_WindowTotalRowsHeight[NUM_WINDOWS];
s16 g_WindowNameCopyCount[NUM_WINDOWS];
s16 g_WindowReplaceParam[NUM_WINDOWS];
u8 g_WindowString[NUM_WINDOWS][256];
u16 g_WindowReplaceBankAddr[NUM_WINDOWS][NUM_WINDOW_PARAMS];
s16 g_WindowExtraRows[NUM_WINDOWS];
s16 g_WindowWaitTime[NUM_WINDOWS];
s16 g_WindowTextBudget[NUM_WINDOWS];
s16 g_WindowFastForwardLevel[NUM_WINDOWS];
u8 g_WindowBuffer[NUM_WINDOWS][WINDOW_BUFFER_LENGTH];
s16 g_WindowBufferPos[NUM_WINDOWS];

#ifndef NO_EVENT_DEBUGGER
#ifdef WORLD_DIALOG
void FieldDebugPrintValue(const char* str, s32 value, s32 digits) {}
#else
void FieldDialogStub(void) {}

void DebugPrintToFieldWindow(const char* str) {}
#endif

void FieldEventDebugError(const char* errmsg) {
#ifndef WORLD_DIALOG
    FieldDebugPageInit(DEBUG_PAGE_ERROR, 100, 100, 150, 12);
    FieldDebugPageSetColor(DEBUG_PAGE_ERROR, 127, 0, 0);
    AddStrNextDebugRow(DEBUG_PAGE_ERROR, errmsg);
    g_FieldDebugErrorShown = 1;
    g_FieldDebugRunMode = DEBUG_RUN_STOP;
#endif
}
#endif

void DialogResetAll(void) {
    s32 i;

    g_WindowCount = 0;
    for (i = 0; i < NUM_WINDOWS; i++) {
        DialogReset(i);
    }
    if (g_FieldScripts->stringOffset != 0) {
        g_FieldText = FIELD_SCRIPT_BYTES + g_FieldScripts->stringOffset;
    } else {
        g_FieldText = NULL;
    }
}

void DialogReset(s16 window) {
    s32 i;

    if (window == 1) {
        g_WindowData[window].y = WINDOW_MIN_POS;
    } else {
        g_WindowData[window].y = 149;
    }

    g_WindowData[window].x = WINDOW_MIN_POS;
    g_WindowData[window].width = 304;
    g_WindowData[window].height = 73;
    g_WindowData[window].currentWidth = 1;
    g_WindowData[window].currentHeight = 1;
    g_WindowData[window].state = WSTATE_INIT;
    g_WindowData[window].style = WSTYLE_NORMAL;
    g_WindowData[window].numDisplayType = WNDT_OFF;
    g_WindowData[window].numDisplayMode = 0;
    g_WindowData[window].numDisplayLength = 6;
    g_WindowData[window].numDisplayX = 0;
    g_WindowData[window].numDisplayY = 0;
    g_WindowData[window].flags = 0;
    g_WindowToEntity[window] = NO_ENTITY;

    for (i = 0; i < NUM_WINDOW_PARAMS; i++) {
        g_WindowReplaceBank[window][i] = 0;
        g_WindowReplaceBankAddr[window][i] = 0;
    }

    g_WindowWaitTime[window] = 0;
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("mes reset=", window, 1);
    }
}

s32 DialogClose(s16 window) {
    switch (g_WindowData[window].state) {
    case WSTATE_SHOW:
        return 0;
    case WSTATE_TXT:
    case WSTATE_WAIT_ROW:
    case WSTATE_TXT_DONE:
    case WSTATE_SCROLL_ROW:
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        g_WindowData[window].state = WSTATE_CLOSING;
    }
    return 1;
}

void DialogSetStyleAndFlags(s16 window, s16 style, s16 flags) {
    g_WindowData[window].style = style;
    g_WindowData[window].flags = flags;
}

void DialogResetTextAll(void) {
    s32 i;

    for (i = 0; i < NUM_WINDOWS; i++) {
        g_WindowData[i].state = WSTATE_INIT;
        g_WindowData[i].stringLength = 0;
        g_WindowToEntity[i] = NO_ENTITY;
        g_WindowWaitTime[i] = 0;
    }
    g_WindowCount = 0;
}

void DialogSetPosAndSize(s16 window, s16 x, s16 y, s16 width, s16 height) {
    if (x < WINDOW_MIN_POS) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("win limit x=", x, 2);
        }
        x = WINDOW_MIN_POS;
    }
    if (x + width > WINDOW_MAX_X) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("win limit x=", x + width, 3); // only the text: there is no form for 3 digits
        }
        x = WINDOW_MAX_X - width;
    }
    if (y < WINDOW_MIN_POS) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("win limit y=", y, 2);
        }
        y = WINDOW_MIN_POS;
    }
    if (y + height > WINDOW_MAX_Y) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("win limit y=", y + height, 3);
        }
        y = WINDOW_MAX_Y - height;
    }

    g_WindowData[window].x = x;
    g_WindowData[window].y = y;
    g_WindowData[window].width = width;
    g_WindowData[window].height = height;
}

void DialogMove(s16 window, s16 dx, s16 dy) {
    g_WindowData[window].x += dx;
    g_WindowData[window].y += dy;
}

void DialogSetHeight(s16 window, s16 height) { g_WindowData[window].height = height; }

static s32 DialogInitWindow(s16 window, s16 stringId);
static void DialogGrowWindow(s16 window);
static void DialogCopyText(s16 window);
static void DialogScrollText(s16 window);
static void DialogScrollTextDuringOk(s16 window);
static void DialogStartNextPage(s16 window);
static s32 DialogShrinkWindow(s16 window);

// A window takes several updates to open, print and close. FIELD retries MES or ASK at the same PC.
// WORLD drives these same states from WorldDialogUpdate, passing 0 for the message after the first call.
enum { DIALOG_PENDING, DIALOG_FINISHED };

s32 DialogUpdateMessage(u8 window, u8 messageId) {
    switch (g_WindowData[window].state) {
    case WSTATE_INIT:
        if (DialogInitWindow(window, messageId)) {
            return DIALOG_FINISHED;
        }
        break;
    case WSTATE_SHOW:
        DialogGrowWindow(window);
        break;
    case WSTATE_TXT:
        DialogCopyText(window);
        break;
    case WSTATE_SCROLL_ROW:
        DialogScrollText(window);
        break;
    case WSTATE_SCROLL_TXT_WHILE_OK:
        DialogScrollTextDuringOk(window);
        break;
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_TXT;
        }
        break;
    case WSTATE_PAUSE_TXT:
        if (g_WindowWaitTime[window] == 0) {
            g_WindowData[window].state = WSTATE_TXT;
        } else {
            g_WindowWaitTime[window]--;
        }
        break;
    case WSTATE_WAIT_ROW:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            if (g_WindowData[window].currentRow ==
                (g_WindowData[window].height - WINDOW_BORDER) / DIALOG_LINE_HEIGHT - 1 + g_WindowExtraRows[window]) {
                g_WindowData[window].state = WSTATE_SCROLL_ROW;
                g_WindowData[window].textScrollY -= 2;
                g_WindowExtraRows[window]++;
            }
        }
        break;
    case WSTATE_TXT_DONE:
        if (!(g_WindowData[window].flags & WINDOW_KEEP_OPEN) && (g_FieldStatePtr->pressedKeys & PAD_CIRCLE)) {
            g_WindowData[window].state = WSTATE_CLOSING;
            DialogShrinkWindow(window);
        }
        break;
    case WSTATE_WAIT_NEXT_WINDOW:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            DialogStartNextPage(window);
        }
        break;
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_SCROLL_TXT_WHILE_OK;
            g_WindowTotalRowsHeight[window] = g_WindowData[window].currentRow * DIALOG_LINE_HEIGHT + 17;
            g_WindowData[window].textScrollY -= 2;
        }
        break;
    case WSTATE_INIT_NEXT:
        DialogStartNextPage(window);
        break;
    case WSTATE_CLOSE:
    case WSTATE_CLOSING:
        if (DialogShrinkWindow(window)) {
            return DIALOG_FINISHED;
        }
        break;
    }

    return DIALOG_PENDING;
}

static void DialogPlayPointerSound(void);

// The answer is a line number in the window, including any lines above the first choice.
s32 DialogUpdateAsk(u8 window, u8 messageId, u8 firstLine, u8 lastLine, s16* selectedLine) {
    switch (g_WindowData[window].state) {
    case WSTATE_INIT:
        if (DialogInitWindow(window, messageId)) {
            return DIALOG_FINISHED;
        }
        break;
    case WSTATE_SHOW:
        DialogGrowWindow(window);
        break;
    case WSTATE_TXT:
        DialogCopyText(window);
        break;
    case WSTATE_SCROLL_ROW:
        DialogScrollText(window);
        break;
    case WSTATE_SCROLL_TXT_WHILE_OK:
        DialogScrollTextDuringOk(window);
        break;
    case WSTATE_PAUSE_TXT_UNTIL_OK:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_TXT;
        }
        break;
    case WSTATE_PAUSE_TXT:
        if (g_WindowWaitTime[window] == 0) {
            g_WindowData[window].state = WSTATE_TXT;
        } else {
            g_WindowWaitTime[window]--;
        }
        break;
    case WSTATE_WAIT_ROW:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            if (g_WindowData[window].currentRow ==
                (g_WindowData[window].height - WINDOW_BORDER) / DIALOG_LINE_HEIGHT - 1 + g_WindowExtraRows[window]) {
                g_WindowData[window].state = WSTATE_SCROLL_ROW;
                g_WindowData[window].textScrollY -= 2;
                g_WindowExtraRows[window]++;
            }
        }
        break;

    case WSTATE_TXT_DONE:
        if (!(g_WindowData[window].flags & WINDOW_KEEP_OPEN)) {
            g_WindowData[window].pointerEnabled = 1;

            // FIELD moves the pointer with the raw pad and confirms with the mapped button.
            // Both directions are processed before clamping. Only moves within the choices play a sound.
            if (g_FieldStatePtr->pressedKeysRaw & PAD_UP) {
                if (firstLine < *selectedLine) {
                    DialogPlayPointerSound();
                }
                (*selectedLine)--;
            }
            if (g_FieldStatePtr->pressedKeysRaw & PAD_DOWN) {
                if (*selectedLine < lastLine) {
                    DialogPlayPointerSound();
                }
                (*selectedLine)++;
            }
            if (*selectedLine < firstLine) {
                *selectedLine = firstLine;
            }
            if (lastLine < *selectedLine) {
                *selectedLine = lastLine;
            }

            g_WindowData[window].pointerX = 5;
            g_WindowData[window].pointerY = *selectedLine * DIALOG_LINE_HEIGHT + 6;

            // Confirmation starts closing. The script waits for the pointer to stop blinking.
            if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
                DialogPlayPointerSound();
                g_WindowData[window].state = WSTATE_CLOSING;
                DialogShrinkWindow(window);
            }
        }
        break;
    case WSTATE_WAIT_NEXT_WINDOW:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            DialogStartNextPage(window);
        }
        break;
    case WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK:
        if (g_FieldStatePtr->pressedKeys & PAD_CIRCLE) {
            g_WindowData[window].state = WSTATE_SCROLL_TXT_WHILE_OK;
            g_WindowTotalRowsHeight[window] = g_WindowData[window].currentRow * DIALOG_LINE_HEIGHT + 17;
            g_WindowData[window].textScrollY -= 2;
        }
        break;
    case WSTATE_INIT_NEXT:
        DialogStartNextPage(window);
        break;
    case WSTATE_CLOSE:
    case WSTATE_CLOSING:
        if (DialogShrinkWindow(window)) {
            g_WindowData[window].pointerEnabled = 0;
            return DIALOG_FINISHED;
        }
        // Make pointer blink while window is closing.
        g_WindowData[window].pointerEnabled ^= 1;
        break;
    }

    return DIALOG_PENDING;
}

static void DialogPlayPointerSound(void) {
#ifndef WORLD_DIALOG
    FieldEventClearAkaoStruct();
#endif
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = SFX_MENU_CURSOR_MOVE;
    g_AkaoCmd.params[1] = AKAO_PAN_CENTER; // this command does not read it
    AkaoExec();
}

// A missing text block ends this instruction immediately. A busy window leaves it pending for a retry.
static s32 DialogInitWindow(s16 window, s16 stringId) {
    if (g_FieldText == NULL) {
        FieldEventDebugError("No mes data!");
        return DIALOG_FINISHED;
    }

    if (g_WindowToEntity[window] != NO_ENTITY) {
        PRINT_WINDOW_BUSY();
        return DIALOG_PENDING;
    }

    g_WindowToEntity[window] = g_CurrentEntity;
    g_WindowData[window].currentWidth = g_WindowData[window].width / 4;
    g_WindowData[window].currentHeight = g_WindowData[window].height / 4;
    if (g_WindowData[window].currentHeight < WINDOW_MIN_SIZE) {
        g_WindowData[window].currentHeight = WINDOW_MIN_SIZE;
    }
    if (g_WindowData[window].currentWidth < WINDOW_MIN_SIZE) {
        g_WindowData[window].currentWidth = WINDOW_MIN_SIZE;
    }

    g_WindowData[window].text = g_WindowString[window];
    g_WindowData[window].textScrollY = 0;
    g_WindowData[window].stringLength = 0;
    g_WindowData[window].stringByteLength = 0;
    g_WindowData[window].currentRow = 0;
    g_WindowData[window].pointerEnabled = 0;
    g_WindowString[window][0] = TEXT_END;

    FIND_STRING(g_WindowStringPtr[window], stringId);

    g_WindowCount++;
    g_WindowFastForwardLevel[window] = 1;
    g_WindowTextBudget[window] = 0;
    g_WindowExtraRows[window] = 0;
    g_WindowNameCopyCount[window] = 0;
    g_WindowReplaceParam[window] = 0;
    g_WindowBufferPos[window] = -1;
    g_WindowData[window].state = WSTATE_SHOW;
    return DIALOG_PENDING;
}

static void DialogGrowWindow(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
        return;
    }

    g_WindowData[window].currentWidth += g_WindowData[window].width / 4;
    if (g_WindowData[window].currentWidth < WINDOW_MIN_SIZE) {
        g_WindowData[window].currentWidth = WINDOW_MIN_SIZE;
    }
    if (g_WindowData[window].width < g_WindowData[window].currentWidth) {
        g_WindowData[window].currentWidth = g_WindowData[window].width;
    }

    g_WindowData[window].currentHeight += g_WindowData[window].height / 4;
    if (g_WindowData[window].currentHeight < WINDOW_MIN_SIZE) {
        g_WindowData[window].currentHeight = WINDOW_MIN_SIZE;
    }
    if (g_WindowData[window].height < g_WindowData[window].currentHeight) {
        g_WindowData[window].currentHeight = g_WindowData[window].height;
    }

    if (g_WindowData[window].currentWidth == g_WindowData[window].width &&
        g_WindowData[window].currentHeight == g_WindowData[window].height) {
        g_WindowData[window].state = WSTATE_TXT;
    }
}

static u16 DialogGetVariableFromBank(s16 window);
static void ConvertNumToString(u16 value, u8* dst);
static void ConvertNumToStrWithSpace(u16 value, u8* dst);
static void ConvertHexToString(u16 value, u8* dst);

static void DialogCopyText(s16 window) {
    u8 opcode;
    u16 len;
    s16 i;
    s16 baseCredit;
    s16 characterCost;
    u8* name;
    u16 value;

    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
        return;
    }

    /*
     * To render text gradually, the game implements a text-writing credit
     * system. The > comparison in the while-loop means it can emit one
     * fewer character on the first update.
     * g_WindowFastForwardLevel can add 0-8 characters per update and increase
     * scrolling speed. It's ramped up or down based on the state of OK.
     * field_msg_speed  baseCredit  characterCost   chars/update
     * 0                6           1               6
     * 1-32             5           1               5
     * 33-64            4           1               4
     * 65-96            3           1               3
     * 97-159           2           1               2
     * 160-191          2           2               1
     * 192-223          2           3               2/3
     * 224-255          2           4               1/2
     */

    if (g_WindowData[window].flags & WINDOW_TEXT_AT_ONCE) {
        baseCredit = 256;
        characterCost = 1;
    } else {
        SaveWork* save;

        // Holding OK down increases text and scrolling speed.
        if (g_FieldStatePtr->activeKeys & PAD_CIRCLE) {
            g_WindowFastForwardLevel[window]++;
            if (g_WindowFastForwardLevel[window] > 128) {
                g_WindowFastForwardLevel[window] = 128;
            }
        } else {
            g_WindowFastForwardLevel[window]--;
            if (g_WindowFastForwardLevel[window] < 2) {
                g_WindowFastForwardLevel[window] = 1;
            }
        }

        save = &Savemap;
        if (save->field_msg_speed < 128) {
            baseCredit = ((128 - save->field_msg_speed) >> 5) + 2;
            characterCost = 1;
        } else {
            baseCredit = 2;
            characterCost = ((save->field_msg_speed - 128) >> 5) + 1;
        }
    }

    g_WindowTextBudget[window] += characterCost * (g_WindowFastForwardLevel[window] >> 4) + baseCredit;

    while (g_WindowTextBudget[window] > characterCost) {
        switch (*g_WindowStringPtr[window]) {
        // End of string.
        case TEXT_END:
            g_WindowData[window].state = WSTATE_TXT_DONE;
            g_WindowTextBudget[window] = 0;
            break;

        // Next row.
        // If we haven't reached max rows, add new row character and continue.
        // If we have, set state to WSTATE_WAIT_ROW.
        case TEXT_NEWLINE:
            if (g_WindowData[window].currentRow ==
                (g_WindowData[window].height - WINDOW_BORDER) / DIALOG_LINE_HEIGHT - 1 + g_WindowExtraRows[window]) {
                g_WindowData[window].state = WSTATE_WAIT_ROW;
                g_WindowFastForwardLevel[window] = 1;
                g_WindowTextBudget[window] = 0;
                break;
            }
            g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
            g_WindowStringPtr[window]++;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].currentRow++;
            continue;

        // Wait for next window. Stop string copying and return.
        case TEXT_PAGE_END:
        case TEXT_PAGE_END2:
            g_WindowStringPtr[window]++;
            g_WindowData[window].state = WSTATE_WAIT_NEXT_WINDOW;
            g_WindowFastForwardLevel[window] = 1;
            g_WindowTextBudget[window] = 0;
            break;

#ifdef FIELD_LATIN_TEXT
        case TEXT_INDENT:
            g_WindowStringPtr[window]++;
            for (i = 0; i < 4; i++) {
                g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_SPACE;
                g_WindowData[window].stringByteLength++;
                g_WindowData[window].stringLength++;
            }
            continue;

        case TEXT_CHOICE_INDENT:
            g_WindowStringPtr[window]++;
            for (i = 0; i < 10; i++) {
                g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_SPACE;
                g_WindowData[window].stringByteLength++;
                g_WindowData[window].stringLength++;
            }
            continue;

        case TEXT_COMMA_SPACE:
            g_WindowStringPtr[window]++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_COMMA;
            g_WindowData[window].stringByteLength++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_SPACE;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].stringLength += 2;
            continue;

        case TEXT_PERIOD_QUOTE:
            g_WindowStringPtr[window]++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_PERIOD;
            g_WindowData[window].stringByteLength++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_QUOTE;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].stringLength += 2;
            continue;

        case TEXT_ELLIPSIS_QUOTE:
            g_WindowStringPtr[window]++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_ELLIPSIS;
            g_WindowData[window].stringByteLength++;
            g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_QUOTE;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].stringLength += 2;
            continue;

#endif
        // Write player-chosen character name from savemap.
        case TEXT_CLOUD:
        case TEXT_BARRET:
        case TEXT_TIFA:
        case TEXT_AERITH:
        case TEXT_REDXIII: // Red XIII
        case TEXT_YUFFIE:
        case TEXT_CAITSITH: // Cait Sith
        case TEXT_VINCENT:
        case TEXT_CID:
            value = *g_WindowStringPtr[window] - TEXT_CLOUD;
            name = GetCharacterName(value);
            if (name[g_WindowNameCopyCount[window]] == TEXT_END || g_WindowNameCopyCount[window] >= NAME_LENGTH) {
                g_WindowStringPtr[window]++;
                g_WindowNameCopyCount[window] = 0;
            } else {
                g_WindowString[window][g_WindowData[window].stringByteLength] = name[g_WindowNameCopyCount[window]];
                g_WindowData[window].stringByteLength++;
                g_WindowNameCopyCount[window]++;
                g_WindowData[window].stringLength++;
                g_WindowTextBudget[window] -= characterCost;
            }
            continue;

        // Write name of party member.
        case TEXT_PARTY1:
        case TEXT_PARTY2:
        case TEXT_PARTY3:
            value = FIELD_PARTY(*g_WindowStringPtr[window] - TEXT_PARTY1);
            // Empty party slot. Write NAME_LENGTH ellipsis characters in place of name.
            if (value == CHAR_EMPTY) {
                if (g_WindowNameCopyCount[window] >= NAME_LENGTH) {
                    g_WindowStringPtr[window]++;
                    g_WindowNameCopyCount[window] = 0;
                } else {
                    g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_ELLIPSIS;
                    g_WindowData[window].stringByteLength++;
                    g_WindowNameCopyCount[window]++;
                    g_WindowData[window].stringLength++;
                    g_WindowTextBudget[window] -= characterCost;
                }
            } else {
                // Party member exists. Get player-chosen name from savemap.
                name = GetCharacterName(value);
                if (name[g_WindowNameCopyCount[window]] == TEXT_END || g_WindowNameCopyCount[window] >= NAME_LENGTH) {
                    g_WindowStringPtr[window]++;
                    g_WindowNameCopyCount[window] = 0;
                } else {
                    g_WindowString[window][g_WindowData[window].stringByteLength] = name[g_WindowNameCopyCount[window]];
                    g_WindowData[window].stringByteLength++;
                    g_WindowNameCopyCount[window]++;
                    g_WindowData[window].stringLength++;
                    g_WindowTextBudget[window] -= characterCost;
                }
            }
            continue;

        // Prefix of the commands and of the characters of the fifth font page.
        case TEXT_FONT_PAGE5:
            g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
            g_WindowStringPtr[window]++;
            g_WindowData[window].stringByteLength++;
            switch (*g_WindowStringPtr[window]) {
            // Pause writing text until the player presses OK.
            case TEXT_CMD_WAIT_OK:
                g_WindowData[window].stringByteLength--;
                g_WindowStringPtr[window]++;
                g_WindowData[window].state = WSTATE_PAUSE_TXT_UNTIL_OK;
                g_WindowFastForwardLevel[window] = 1;
                g_WindowTextBudget[window] = 0;
                break;

            // Pause writing and wait for OK before scrolling the text.
            case TEXT_CMD_SCROLL_OK:
                g_WindowData[window].stringByteLength--;
                g_WindowStringPtr[window]++;
                g_WindowData[window].state = WSTATE_PAUSE_TXT_SCROLL_UNTIL_OK;
                g_WindowFastForwardLevel[window] = 1;
                g_WindowTextBudget[window] = 0;
                break;

            // Copy a variable of the window, see MPARA and MPRA2.
            case TEXT_CMD_DECIMAL:
            case TEXT_CMD_HEX:
            case TEXT_CMD_DECIMAL_PAD:
                g_WindowData[window].stringByteLength--;
                g_WindowStringPtr[window]--;
                if (g_WindowBufferPos[window] == -1) {
                    // First iteration. Fetch and convert the value.
                    value = DialogGetVariableFromBank(window);
                    if (g_DebugLevel & DEBUG_ANY) {
                        FieldDebugPrintValue("mpara=", value, 4);
                    }
                    opcode = g_WindowStringPtr[window][1];
                    switch (opcode) {
                    // Integer to decimal string.
                    case TEXT_CMD_DECIMAL:
                        ConvertNumToString(value, g_WindowBuffer[window]);
                        break;
                    // Integer to decimal string with space fill.
                    case TEXT_CMD_DECIMAL_PAD:
                        ConvertNumToStrWithSpace(value, g_WindowBuffer[window]);
                        break;
                    // Integer to hexadecimal string.
                    case TEXT_CMD_HEX:
                        ConvertHexToString(value, g_WindowBuffer[window]);
                        break;
                    }
                    g_WindowBufferPos[window]++;
                } else if (g_WindowBuffer[window][g_WindowBufferPos[window]] == TEXT_END ||
                           g_WindowBufferPos[window] >= WINDOW_BUFFER_LENGTH) {
                    // Last converted character has been copied.
                    g_WindowStringPtr[window] += 2;
                    g_WindowBufferPos[window] = -1;
                    g_WindowReplaceParam[window]++;
                } else {
                    // Copy the next character of the converted integer.
                    g_WindowString[window][g_WindowData[window].stringByteLength] =
                        g_WindowBuffer[window][g_WindowBufferPos[window]];
                    g_WindowData[window].stringByteLength++;
                    g_WindowBufferPos[window]++;
                    g_WindowData[window].stringLength++;
                    g_WindowTextBudget[window] -= characterCost;
                }
                continue;

            // Copy a string from a memory bank.
            case TEXT_CMD_STRING:
                g_WindowData[window].stringByteLength--;
                g_WindowStringPtr[window]--;
                if (g_WindowBufferPos[window] == -1) {
                    value = g_WindowStringPtr[window][2];
                    value |= g_WindowStringPtr[window][3] << 8;
                    len = g_WindowStringPtr[window][4];
                    len |= g_WindowStringPtr[window][5] << 8;
                    if (g_DebugLevel & DEBUG_ANY) {
                        FieldDebugPrintValue("gstr=", value, 4);
                        if (g_DebugLevel & DEBUG_ANY) {
                            FieldDebugPrintValue("glen=", len, 4);
                        }
                    }
                    // Bug: nothing keeps a longer string from running past the buffer
                    for (i = 0; i < len; i++) {
                        g_WindowBuffer[window][i] = Savemap.memory_bank_1[value + i];
                    }
                    g_WindowBuffer[window][i] = TEXT_END;
                    g_WindowBufferPos[window]++;
                } else if (g_WindowBuffer[window][g_WindowBufferPos[window]] == TEXT_END) {
                    g_WindowStringPtr[window] += 6;
                    g_WindowBufferPos[window] = -1;
                } else {
                    g_WindowString[window][g_WindowData[window].stringByteLength] =
                        g_WindowBuffer[window][g_WindowBufferPos[window]];
                    g_WindowData[window].stringByteLength++;
                    g_WindowBufferPos[window]++;
                    g_WindowData[window].stringLength++;
                    g_WindowTextBudget[window] -= characterCost;
                }
                continue;

            // Font colors.
            case TEXT_CMD_GRAY:
            case TEXT_CMD_BLUE:
            case TEXT_CMD_RED:
            case TEXT_CMD_PURPLE:
            case TEXT_CMD_GREEN:
            case TEXT_CMD_CYAN:
            case TEXT_CMD_YELLOW:
            case TEXT_CMD_WHITE:
            // Special global colors.
            case TEXT_CMD_FLASH:   // Flash colors
            case TEXT_CMD_RAINBOW: // Rainbow colors, changes color for each character
            // Turns the fixed width of the characters on and off.
            case TEXT_CMD_FIXED_PITCH:
                g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
                g_WindowStringPtr[window]++;
                g_WindowData[window].stringByteLength++;
                continue;

            // Wait until g_WindowWaitTime reaches 0 before resuming. These bytes are counted but not written:
            // SystemMenuDrawDialog sets the count back to what it has drawn.
            case TEXT_CMD_WAIT:
                g_WindowData[window].state = WSTATE_PAUSE_TXT;
                g_WindowStringPtr[window]++;
                g_WindowData[window].stringByteLength++;
                g_WindowWaitTime[window] = *g_WindowStringPtr[window];
                g_WindowStringPtr[window]++;
                g_WindowData[window].stringByteLength++;
                g_WindowWaitTime[window] |= *g_WindowStringPtr[window] << 8;
                g_WindowStringPtr[window]++;
                g_WindowData[window].stringByteLength++;
                break;

            default:
                g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
                g_WindowStringPtr[window]++;
                g_WindowData[window].stringByteLength++;
                g_WindowData[window].stringLength++;
                g_WindowTextBudget[window] -= characterCost;
                continue;
            }
            break;

        // Two byte characters used in Japanese extended font.
        case TEXT_FONT_PAGE1:
        case TEXT_FONT_PAGE2:
        case TEXT_FONT_PAGE3:
        case TEXT_FONT_PAGE4:
            g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
            g_WindowStringPtr[window]++;
            g_WindowData[window].stringByteLength++;

        // Fall through to copy the second byte of the character.
        // Also used to copy all other characters directly.
        default:
            g_WindowString[window][g_WindowData[window].stringByteLength] = *g_WindowStringPtr[window];
            g_WindowStringPtr[window]++;
            g_WindowData[window].stringByteLength++;
            g_WindowData[window].stringLength++;
            g_WindowTextBudget[window] -= characterCost;
            continue;
        }
        break;
    }

    g_WindowString[window][g_WindowData[window].stringByteLength] = TEXT_END;
}

static void DialogScrollText(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
        return;
    }

    if (g_WindowData[window].textScrollY & (DIALOG_LINE_HEIGHT - 1)) {
        g_WindowData[window].textScrollY -= 2;
    } else {
        g_WindowData[window].state = WSTATE_TXT;
    }
}

static void DialogScrollTextDuringOk(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
        return;
    }

    if (g_WindowData[window].textScrollY + g_WindowTotalRowsHeight[window] > 0) {
        g_WindowData[window].textScrollY -= g_WindowFastForwardLevel[window] >> 2;
        if (g_FieldStatePtr->activeKeys & PAD_CIRCLE) {
            g_WindowFastForwardLevel[window]++;
            if (g_WindowFastForwardLevel[window] > 128) {
                g_WindowFastForwardLevel[window] = 128;
            }
        } else {
            g_WindowFastForwardLevel[window]--;
            if (g_WindowFastForwardLevel[window] < 2) {
                g_WindowFastForwardLevel[window] = 1;
            }
        }
    } else {
        g_WindowData[window].state = WSTATE_INIT_NEXT;
    }
}

static void DialogStartNextPage(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
        return;
    }

    g_WindowData[window].state = WSTATE_TXT;
    g_WindowData[window].stringByteLength = 0;
    g_WindowData[window].stringLength = 0;
    g_WindowData[window].textScrollY = 0;
    g_WindowData[window].currentRow = 0;
    g_WindowString[window][0] = TEXT_END;
    g_WindowExtraRows[window] = 0;
    g_WindowFastForwardLevel[window] = 1;
}

static s32 DialogShrinkWindow(s16 window) {
    if (g_WindowToEntity[window] != g_CurrentEntity) {
        PRINT_WINDOW_BUSY();
#ifdef WORLD_DIALOG
        return DIALOG_FINISHED;
#else
        return DIALOG_PENDING; // what the check for the debug mode leaves in the register
#endif
    }

    if (g_WindowData[window].currentWidth >= WINDOW_MIN_SIZE) {
        g_WindowData[window].currentWidth -= g_WindowData[window].width / 4;
    } else {
        g_WindowData[window].currentWidth = WINDOW_MIN_SIZE;
    }

    if (g_WindowData[window].currentHeight >= WINDOW_MIN_SIZE) {
        g_WindowData[window].currentHeight -= g_WindowData[window].height / 4;
    } else {
        g_WindowData[window].currentHeight = WINDOW_MIN_SIZE;
    }

    if (g_WindowData[window].currentWidth <= WINDOW_MIN_SIZE && g_WindowData[window].currentHeight <= WINDOW_MIN_SIZE) {
        g_WindowData[window].stringLength = 0;
        g_WindowData[window].state = WSTATE_INIT;
        g_WindowToEntity[window] = NO_ENTITY;
        g_WindowCount--;
        return DIALOG_FINISHED;
    }
    return DIALOG_PENDING;
}

// The banks of the savemap follow each other, 0x100 bytes each: all are reached from the first.
static u16 DialogGetVariableFromBank(s16 window) {
    u16 value;
    u16 offset;

    switch (g_WindowReplaceBank[window][g_WindowReplaceParam[window]]) {
    case BANK_CONST:
        value = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]];
        break;
    case BANK1_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]];
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK1_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]];
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case BANK2_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x100;
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK2_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x100;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case BANK3_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x200;
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK3_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x200;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case BANK4_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x300;
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK5_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x400;
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK4_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x300;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case BANK5_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]] + 0x400;
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        break;
    case BANK_MAP_8:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]];
        value = g_FieldMapVars[offset];
        break;
    case BANK_MAP_16:
        offset = g_WindowReplaceBankAddr[window][g_WindowReplaceParam[window]];
        value = g_FieldMapVars[offset];
        value |= g_FieldMapVars[offset + 1] << 8;
        break;
    default:
        value = 0;
        break;
    }

    return value;
}

static void ConvertNumToString(u16 value, u8* dst) {
    u32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 10000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = g_DialogDigitCharacters[digit];
            i++;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    dst[i] = g_DialogDigitCharacters[value];
    dst[i + 1] = TEXT_END;
}

static void ConvertNumToStrWithSpace(u16 value, u8* dst) {
    s32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 10000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = g_DialogDigitCharacters[digit];
            i++;
        } else {
            dst[i] = TEXT_SPACE;
            i++;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    dst[i] = g_DialogDigitCharacters[value];
    dst[i + 1] = TEXT_END;
}

static void ConvertHexToString(u16 value, u8* dst) {
    u32 foundDigit;
    s16 i;
    s16 divisor;
    s16 digit;

    foundDigit = 0;
    divisor = 0x1000;
    i = 0;
    while (divisor > 1) {
        digit = value / divisor;
        if (foundDigit || digit) {
            foundDigit = 1;
            dst[i] = g_DialogDigitCharacters[digit];
            i++;
        }
        value -= digit * divisor;
        divisor /= 16;
    }
    dst[i] = g_DialogDigitCharacters[value];
    dst[i + 1] = TEXT_END;
}

// Copies a field string into the map name that the menu shows. Returns 0 if the map has no text.
s32 CopyDialogToMapName(s16 stringId) {
    s16 i;
    s16 j;
    u8* str;
    u8* charName;
    u8 value;

    if (g_FieldText == NULL) {
        FieldEventDebugError("No mes data!");
        return 0;
    }

    // FIND_STRING, with the counters set in between
    str = g_FieldText;
    j = 0;
    i = 0;
    str += g_FieldText[stringId * 2 + 2];
    str += g_FieldText[stringId * 2 + 3] << 8;

    do {
        switch (*str) {
        case TEXT_END:
            break;

#ifdef FIELD_LATIN_TEXT
        case TEXT_COMMA_SPACE:
            str++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_COMMA;
            i++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_SPACE;
            i++;
            continue;

        case TEXT_PERIOD_QUOTE:
            str++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_PERIOD;
            i++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_QUOTE;
            i++;
            continue;

        case TEXT_ELLIPSIS_QUOTE:
            str++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_ELLIPSIS;
            i++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_QUOTE;
            i++;
            continue;

#endif
        case TEXT_CLOUD:
        case TEXT_BARRET:
        case TEXT_TIFA:
        case TEXT_AERITH:
        case TEXT_REDXIII:
        case TEXT_YUFFIE:
        case TEXT_CAITSITH:
        case TEXT_VINCENT:
        case TEXT_CID:
            // the cast is needed for the same code
            charName = GetCharacterName((s16)(*str - TEXT_CLOUD)) + j;
            if (*charName == TEXT_END || j >= NAME_LENGTH) {
                str++;
                j = 0;
            } else {
                j++;
                Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = *charName;
                i++;
            }
            continue;

        case TEXT_FONT_PAGE1:
        case TEXT_FONT_PAGE2:
        case TEXT_FONT_PAGE3:
        case TEXT_FONT_PAGE4:
        case TEXT_FONT_PAGE5:
            value = *str;
            str++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = value;
            i++;

        default:
            value = *str;
            str++;
            Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = value;
            i++;
            continue;
        }
        break;
    } while (i < PLACE_NAME_LENGTH - 1); // Bug: with a pair in the last two bytes the end mark goes behind the name

    Savemap.memory_bank_4[BANK4_PLACE_NAME + i] = TEXT_END;
    return 1;
}

void CopyDialogToCharName(s16 battleCharId, s16 stringId) {
    u8* newName;
    s16 len;
    u8* charName;

    if (g_FieldText == NULL) {
        FieldEventDebugError("No mes data!");
        return;
    }

    FIND_STRING(newName, stringId);
    len = 0;
    charName = GetCharacterName(battleCharId);

    while (*newName != TEXT_END) {
        *charName++ = *newName++;
        len++;
    }

    if (len < NAME_LENGTH) {
        *charName = TEXT_END;
    }
}

// The version without the event debugger has these at the end of the file. Nothing calls the first.
#ifdef NO_EVENT_DEBUGGER
void FieldDialogStub(void) {}

void DebugPrintToFieldWindow(const char* str) {}

void FieldEventDebugError(const char* errmsg) {}
#endif
