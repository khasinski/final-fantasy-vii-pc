// Dialogue and windows

// 0x40 MES and 0x48 ASK both yield while the window is open. The final update advances the PC
// and lets FieldEventOpcodeCycle run the next instruction in the same frame if it has time left.
s32 OpcodeFuncMes(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mes", 2);
    }
    if (DialogUpdateMessage(GET_PARAM_U8(1), GET_PARAM_U8(2))) {
        PC_INC(3);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncMpnam(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mpnam", 1);
    }
    CopyDialogToMapName(GET_PARAM_U8(1));
    PC_INC(2);
    return 0;
}

// The low nibble of byte 1 selects the bank. Byte 6 addresses the live cursor position in that bank.
// The script can set the initial line and observe changes before confirmation.
s32 OpcodeFuncAsk(void) {
    enum { ASK_BANK_NIBBLE = 2, ASK_LINE_PARAM = 6 };
    s16 selectedLine;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ask", 6);
    }
    selectedLine = FieldEventReadMemoryU8(ASK_BANK_NIBBLE, ASK_LINE_PARAM);
    if (DialogUpdateAsk(GET_PARAM_U8(2), GET_PARAM_U8(3), GET_PARAM_U8(4), GET_PARAM_U8(5), &selectedLine)) {
        FieldEventWriteMemoryU8(ASK_BANK_NIBBLE, ASK_LINE_PARAM, selectedLine);
        // Restore the lock set by UC, which can keep player control disabled after the window closes.
        g_FieldStatePtr->characterLock = g_CharacterLock;
        PC_INC(7);
        return 0;
    }
    FieldEventWriteMemoryU8(ASK_BANK_NIBBLE, ASK_LINE_PARAM, selectedLine);
    g_FieldStatePtr->characterLock = 1;
    return 1;
}

s32 OpcodeFuncWclsEx(void) {
    s16 window;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wcls!", 0);
    }
    window = GET_PARAM_U8(1);
    if (g_WindowToEntity[window] == NO_ENTITY) {
        PC_INC(2);
        return 0;
    }
    DialogClose(window);
    DialogUpdateMessage(window, 0);
    return 1;
}

s32 OpcodeFuncWsizw(void) {
    s16 window;
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wsizw", 8);
    }
    window = GET_PARAM_U8(1);
    entityId = g_WindowToEntity[window];
    if (entityId == NO_ENTITY) {
        return OpcodeFuncWsize();
    }
    if (entityId == g_CurrentEntity) {
        DialogClose(window);
        DialogUpdateMessage(window, 0);
    }
    return 1;
}

s32 OpcodeFuncWsize(void) {
    s16 x;
    s16 y;
    s16 width;
    s16 height;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wsize", 8);
    }
    x = PARAM_16(2);
    y = PARAM_16(4);
    width = PARAM_16(6);
    height = PARAM_16(8);
    DialogSetPosAndSize(GET_PARAM_U8(1), x, y, width, height);
    PC_INC(10);
    return 0;
}

s32 OpcodeFuncWrow(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wrow", 2);
    }
    DialogSetHeight(GET_PARAM_U8(1), (GET_PARAM_U8(2) * DIALOG_LINE_HEIGHT) | WINDOW_BORDER);
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncWmove(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wmove", 8);
    }
    DialogMove(GET_PARAM_U8(1), PARAM_16(2), PARAM_16(4));
    PC_INC(6);
    return 0;
}

s32 OpcodeFuncWrest(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wrest", 1);
    }
    DialogReset(GET_PARAM_U8(1));
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncWclse(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wclse", 1);
    }
    if (DialogClose(GET_PARAM_U8(1)) != 0) {
        PC_INC(2);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncWmode(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wmode", 3);
    }
    DialogSetStyleAndFlags(GET_PARAM_U8(1), GET_PARAM_U8(2), GET_PARAM_U8(3));
    PC_INC(4);
    return 0;
}
