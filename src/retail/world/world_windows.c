//! PSYQ=3.3 CC1=2.6.3
// The only window of the world map.
#include "world_render.h"
#include "world_ui.h"
#include <main/sysmenu.h>
#include "world_field.h"

void WorldDialogInit(FieldScriptHeader* scripts) {
    g_WindowToEntity[0] = NO_ENTITY;
    g_CurrentEntity = NO_ENTITY;
    g_FieldScripts = scripts;
    scripts->stringOffset = 8; // the messages follow the two words of g_WorldMessages
    DialogResetAll();
    g_FieldStatePtr = &g_FieldState;
}

void WorldDialogShowMessage(s16 message) {
    if (g_WindowData[0].state == WSTATE_INIT) {
        g_WorldQuestionLast = 0;
        g_WorldQuestionFirst = 0;
        DialogUpdateMessage(0, message);
    }
}

void WorldDialogShowQuestion(s16 message, s16 first, s16 last) {
    if (g_WindowData[0].state == WSTATE_INIT) {
        g_WorldQuestionFirst = first;
        g_WorldQuestionLast = last;
        DialogUpdateAsk(0, message, g_WorldQuestionFirst, g_WorldQuestionLast, &g_WorldQuestionAnswer);
    }
}

s32 WorldDialogIsOpen(void) { return g_WindowData[0].state != WSTATE_INIT; }

s32 WorldDialogClose(void) {
    if ((g_WindowData[0].state != WSTATE_INIT) && (g_WindowData[0].state != WSTATE_CLOSING)) {
        DialogClose(0);
    }

    return g_WindowData[0].state != WSTATE_INIT;
}

void WorldDialogUpdate(void) {
    FieldState* field;
    s32 buttons;
    s32 lastRaw;
    s32 last;

    if (g_WindowData[0].state == WSTATE_INIT) {
        return;
    }
    // Unlike in the field the raw keys follow the configuration of the buttons too
    buttons = InputReadPads();
    field = g_FieldStatePtr;
    lastRaw = field->activeKeysRaw;
    field->activeKeysRaw = buttons;
    field->pressedKeysRaw = buttons & ~lastRaw;
    buttons = InputReadPads();
    field = g_FieldStatePtr;
    last = field->activeKeys;
    field->activeKeys = buttons;
    field->pressedKeys = buttons & ~last;
    if (g_WorldQuestionFirst || g_WorldQuestionLast) {
        DialogUpdateAsk(0, 0, g_WorldQuestionFirst, g_WorldQuestionLast, &g_WorldQuestionAnswer);
    } else {
        DialogUpdateMessage(0, 0);
    }
    SystemMenuDrawDialog(g_WindowData, 1, g_WorldOt, WorldGetCurrRenderBufferId() == 0);
}

s16 WorldDialogGetAnswer(void) { return g_WindowData[0].state == WSTATE_INIT ? g_WorldQuestionAnswer : -1; }

void WorldDialogSetPosAndSize(RECT* window) {
    if (window != NULL) {
        DialogSetPosAndSize(0, window->x, window->y, window->w, window->h);
    }
}

void WorldDialogSetStyle(s32 mode, s32 permanent) { DialogSetStyleAndFlags(0, mode, permanent); }
