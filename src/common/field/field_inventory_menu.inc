// Inventory and special commands

s32 OpcodeFuncStitm(void) {
    u16 item;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("stitm", 4);
    }
    item = INV_STACK(FieldEventReadMemoryU8(2, 4));
    item |= FieldEventReadMemoryS16(1, 2);
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("S item=", item, 4);
    }
    SysMenuAddItem(item);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncDlitm(void) {
    u16 item;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dlitm", 4);
    }
    item = INV_STACK(FieldEventReadMemoryU8(2, 4));
    item |= FieldEventReadMemoryS16(1, 2);
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("G item=", item, 4);
    }
    SysMenuRemoveItem(item);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncCkitm(void) {
    u16 item;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ckitm", 4);
    }
    item = SysMenuSearchItem((u16)FieldEventReadMemoryS16(1, 2));
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("C item=", item, 4);
    }
    if (item == INV_EMPTY) {
        item = 0;
    }
    FieldEventWriteMemoryU8(2, 4, INV_COUNT(item));
    PC_INC(5);
    return 0;
}

// In JP International the debug-only operations still consume their operands but do no work.
s32 OpcodeFuncSpcal(void) {
    s32 i;
    u16 bankOffset;
    u16 nameLength;
    u8* name;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("spcal", 8);
    }

    switch (GET_PARAM_U8(1)) {
    case SPECIAL_CLEAR_ITEMS:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("clitm", 8);
        }
#ifndef NO_EVENT_DEBUGGER
        for (i = 0; i < DEBUG_ITEM_ID_COUNT; i++) {
            SysMenuRemoveItem(INV_ENTRY(MAX_INVENTORY_STACK, (u16)i));
        }
#endif
        PC_INC(2);
        return 0;
    case SPECIAL_RESET_GLOBALS:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("rsglb", 8);
        }
#ifndef NO_EVENT_DEBUGGER
        SysSavemapReset();
#endif
        PC_INC(2);
        return 0;
    case SPECIAL_SET_CHAR_NAME:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("spcnm", 8);
        }
        CopyDialogToCharName(GET_PARAM_U8(2), GET_PARAM_U8(3));
        PC_INC(4);
        return 0;
    case SPECIAL_MOVIE_LOCK:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("mvlck", 2);
        }
        g_MovieLock = GET_PARAM_U8(2);
        PC_INC(3);
        return 0;
    case SPECIAL_BATTLE_LOCK:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("btlck", 2);
        }
        g_BattleLock = GET_PARAM_U8(2);
        PC_INC(3);
        return 0;
    case SPECIAL_FILL_ITEMS:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("flitm", 8);
        }
#ifndef NO_EVENT_DEBUGGER
        for (i = 0; i < DEBUG_ITEM_ID_COUNT; i++) {
            SysMenuAddItem(INV_ENTRY(MAX_INVENTORY_STACK, (u16)i));
        }
#endif
        PC_INC(2);
        return 0;
    case SPECIAL_FILL_MATERIA:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("flmat", 8);
        }
#ifndef NO_EVENT_DEBUGGER
        for (i = 0; i < 80; i++) {
            SysMenuAddMateria(i);
        }
#endif
        PC_INC(2);
        return 0;
    case SPECIAL_SET_MSG_SPEED:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("smspd", 3);
        }
        Savemap.field_msg_speed = 255 - FieldEventReadMemoryU8(4, 3);
        PC_INC(4);
        return 0;
    case SPECIAL_GET_MSG_SPEED:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("gmspd", 3);
        }
        FieldEventWriteMemoryU8(4, 3, 255 - Savemap.field_msg_speed);
        PC_INC(4);
        return 0;
    case SPECIAL_GET_CHAR_NAME:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("pname", 8);
        }
        // Bug: byte 4, the address in the bank, is not read; the name goes to the start of the bank.
        name = GetCharacterName(FieldEventReadMemoryU8(3, 3));
        nameLength = GET_PARAM_U8(5);
        bankOffset = 0;
        switch (GET_PARAM_U8(2) & 0xF) {
        case BANK5_8:
            bankOffset += SAVE_BANK_SIZE;
        case BANK4_8:
            bankOffset += SAVE_BANK_SIZE;
        case BANK3_8:
            bankOffset += SAVE_BANK_SIZE;
        case BANK2_8:
            bankOffset += SAVE_BANK_SIZE;
        }
        for (i = 0; i < nameLength; i++) {
            Savemap.memory_bank_1[bankOffset + i] = *name++;
        }
        Savemap.memory_bank_1[bankOffset + i] = TEXT_END;
        PC_INC(6);
        return 0;
    case SPECIAL_ARROW:
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("arrow", 8);
        }
        g_PosCursorDisabled = GET_PARAM_U8(2);
        PC_INC(3);
        return 0;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("?????", 8);
    }
    PC_INC(2);
    return 0;
}

// Background scrolling and depth

s32 OpcodeFuncBgscr(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgscr", 8);
    }
    switch (GET_PARAM_U8(2)) {
    case 2:
        g_FieldStatePtr->layer2ScrollXSpeed = FieldEventReadMemoryS16(1, 3);
        g_FieldStatePtr->layer2ScrollYSpeed = FieldEventReadMemoryS16(2, 5);
        break;
    case 3:
        g_FieldStatePtr->layer3ScrollXSpeed = FieldEventReadMemoryS16(1, 3);
        g_FieldStatePtr->layer3ScrollYSpeed = FieldEventReadMemoryS16(2, 5);
        break;
    default:
        break;
    }

    PC_INC(7);
    return 0;
}

s32 OpcodeFuncBgdph(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgdph", 8);
    }
    switch (GET_PARAM_U8(2)) {
    case 2:
        g_FieldStatePtr->layer2Depth = FieldEventReadMemoryS16(1, 3);
        break;
    case 3:
        g_FieldStatePtr->layer3Depth = FieldEventReadMemoryS16(1, 3);
        break;
    default:
        break;
    }

    PC_INC(5);
    return 0;
}

// Materia and menus

s32 OpcodeFuncSmtra(void) {
    s32 materia;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("smtra", 6);
    }
    materia = FieldEventReadMemoryU8(1, 3);
    materia |= FieldEventReadMemoryU8(2, 4) << 8;
    materia |= FieldEventReadMemoryU8(3, 5) << 16;
    materia |= FieldEventReadMemoryU8(4, 6) << 24;
    if (SysMenuAddMateria(materia) == -1) {
        Savemap.memory_bank_4[MATERIA_NO_ROOM] = 0;
    } else {
        Savemap.memory_bank_4[MATERIA_NO_ROOM] = 1;
    }
    PC_INC(7);
    return 0;
}

s32 OpcodeFuncDmtra(void) {
    s32 materia;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dmtra", 7);
    }
    materia = FieldEventReadMemoryU8(1, 3);
    materia |= FieldEventReadMemoryU8(2, 4) << 8;
    materia |= FieldEventReadMemoryU8(3, 5) << 16;
    materia |= FieldEventReadMemoryU8(4, 6) << 24;
    SysMenuRemoveMateria(materia, GET_PARAM_U8(7));
    PC_INC(8);
    return 0;
}

s32 OpcodeFuncCmtra(void) {
    s32 materia;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cmtra", 8);
    }
    materia = FieldEventReadMemoryU8(1, 4);
    materia |= FieldEventReadMemoryU8(2, 5) << 8;
    materia |= FieldEventReadMemoryU8(3, 6) << 16;
    materia |= FieldEventReadMemoryU8(4, 7) << 24;
    // SysMenuSearchMateria is empty, so the result is undefined.
    FieldEventWriteMemoryU8(6, 9, SysMenuSearchMateria(materia, GET_PARAM_U8(8)));
    PC_INC(10);
    return 0;
}

s32 OpcodeFuncMenu(void) {
    s32 wait;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("menu", 3);
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("evt cmd=", g_FieldStatePtr->eventCmd, 2);
    }

    wait = 1; // the script stays here until the menu is closed. The code of JP_INT needs the variable.
    if (g_FieldStatePtr->eventCmd == EVTCMD_NONE) {
        g_FieldStatePtr->eventCmd = GET_PARAM_U8(2);
        g_FieldStatePtr->eventCmdParam = FieldEventReadMemoryU8(2, 3);
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        g_FieldEventReinit = 1;
        if (g_FieldStatePtr->eventCmd == EVTCMD_PARTY_MENU && g_FieldStatePtr->eventCmdParam == 0) {
            PC_INC(4);
        }
        return wait;
    }

    if (g_FieldStatePtr->eventCmd == GET_PARAM_U8(2)) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("evt result=", g_FieldStatePtr->eventCmdState, 1);
        }
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            PC_INC(4);
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
            PartyFromSaveToBank2();
            return 0;
        }
    } else if (GET_PARAM_U8(2) == EVTCMD_ABORT_MOVIE && g_FieldStatePtr->eventCmd == EVTCMD_PLAY_MOVIE) {
        g_FieldStatePtr->eventCmd = GET_PARAM_U8(2);
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
    }
    return wait;
}

s32 OpcodeFuncMenu2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("menu", 1);
    }
    g_FieldStatePtr->menuDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncGetpc(void) {
    s32 partyId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("getpc", 3);
    }
    partyId = GET_PARAM_U8(2);
    if (partyId < NUM_PARTY) {
        FieldEventWriteMemoryU8(2, 3, Savemap.partyID[partyId]);
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncMpara(void) {
    s32 window;
    s32 id;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mpara", 4);
    }
    window = GET_PARAM_U8(2);
    id = FieldEventReadMemoryU8(1, 3);
    g_WindowReplaceBank[window][id] = GET_PARAM_U8(1) & 0xF;
    g_WindowReplaceBankAddr[window][id] = GET_PARAM_U8(4);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncMpra2(void) {
    s32 window;
    s32 id;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mpra2", 5);
    }
    window = GET_PARAM_U8(2);
    id = FieldEventReadMemoryU8(1, 3);
    g_WindowReplaceBank[window][id] = GET_PARAM_U8(1) & 0xF;
    GET_PARAM_16(g_WindowReplaceBankAddr[window][id], 4);
    PC_INC(6);
    return 0;
}

// Fixed-point trigonometry

// Two bytes select the four banks. Then come three 16-bit operands and the destination address.

// 0xD4  SIN stores (rsin(angle) * factor + addend) >> 12. One full turn is 4096 angle units.
s32 OpcodeFuncSin(void) {
    s32 result;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("sin", 8);
    }

    result = rsin(FieldEventReadMemoryS16(1, 3));
    result *= FieldEventReadMemoryS16(2, 5);
    result += FieldEventReadMemoryS16(3, 7);

    FieldEventWriteMemoryS16(4, 9, result >> 12);

    PC_INC(10);
    return 0;
}

// 0xD5  COS uses the same fixed-point formula with rcos.
s32 OpcodeFuncCos(void) {
    s32 result;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cos", 8);
    }

    result = rcos(FieldEventReadMemoryS16(1, 3));
    result *= FieldEventReadMemoryS16(2, 5);
    result += FieldEventReadMemoryS16(3, 7);

    FieldEventWriteMemoryS16(4, 9, result >> 12);

    PC_INC(10);
    return 0;
}

// Party recovery, HP, MP and gil

static void SystemRefreshParty(void) {
    s16 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria(i);
        }
    }
    SysCalcTotalLureGilPreempVal();
}

static void SystemRestoreParty(void) {
    s32 i;

    SystemRefreshParty();
    for (i = 0; i < NUM_PARTY; i++) {
        SystemMenuAddHpByPartyId(i, FULL_HEAL);
        SystemMenuAddMpByPartyId(i, FULL_HEAL);
        if (Savemap.partyID[i] != CHAR_EMPTY && g_BattleCharIdToCharId[Savemap.partyID[i]] < NUM_CHARACTERS) {
            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].status_flags = 0;
        }
    }
}

s32 OpcodeFuncMhmmx(void) {
    u8 party[NUM_PARTY];
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mhmmx", 0);
    }
    for (i = 0; i < NUM_PARTY; i++) {
        party[i] = Savemap.partyID[i];
    }
    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = i;
    }
    SystemRestoreParty();
    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = i + 3;
    }
    SystemRestoreParty();
    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = i + 6;
    }
    SystemRestoreParty();
    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = party[i];
    }
    SystemRestoreParty();
    PC_INC(1);
    return 0;
}

s32 OpcodeFuncHmpmx(void) {
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("hmpmx", 0);
    }
    SystemRefreshParty();
    for (i = 0; i < NUM_PARTY; i++) {
        SystemMenuAddHpByPartyId(i, FULL_HEAL);
        SystemMenuAddMpByPartyId(i, FULL_HEAL);
    }
    PC_INC(1);
    return 0;
}

// Changes the HP or MP of a member of the party of the field, if it is in the party of the savemap too.
// After the second assignment "partyId" is the character: a second variable gives other registers.
#define CHANGE_POINTS(function)                                                                                        \
    SystemRefreshParty();                                                                                              \
    partyId = GET_PARAM_U8(2);                                                                                         \
    if (FIELD_PARTY(partyId) != CHAR_EMPTY) {                                                                          \
        partyId = FIELD_PARTY(partyId);                                                                                \
        for (i = 0; i < NUM_PARTY; i++) {                                                                              \
            if (Savemap.partyID[i] == partyId) {                                                                       \
                function(i, FieldEventReadMemoryS16(2, 3));                                                            \
            }                                                                                                          \
        }                                                                                                              \
    }

s32 OpcodeFuncMpPlus(void) {
    s32 partyId;
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mp+", 4);
    }
    CHANGE_POINTS(SystemMenuAddMpByPartyId);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncMpMinus(void) {
    s32 partyId;
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mp-", 4);
    }
    CHANGE_POINTS(SystemMenuRemoveMpByPartyId);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncHpPlus(void) {
    s32 partyId;
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("hp+", 4);
    }
    CHANGE_POINTS(SystemMenuAddHpByPartyId);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncHpMinus(void) {
    s32 partyId;
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("hp-", 4);
    }
    CHANGE_POINTS(SystemMenuRemoveHpByPartyId);
    PC_INC(5);
    return 0;
}

// 0x39  GOLD+ adds gil up to 0xFFFFFFFF. The high and low bank selectors address the low and high halves.
s32 OpcodeFuncGoldPlus(void) {
    u32 gold;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("gold+", 5);
    }
    gold = (u16)FieldEventReadMemoryS16(1, 2);
    gold |= (u16)FieldEventReadMemoryS16(2, 4) << 16;
    SystemMenuAddPartyGold(gold);
    PC_INC(6);
    return 0;
}

// 0x3A  GOLD- subtracts gil down to zero, with the same operands as GOLD+.
s32 OpcodeFuncGoldMinus(void) {
    u32 gold;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("gold-", 5);
    }
    gold = (u16)FieldEventReadMemoryS16(1, 2);
    gold |= (u16)FieldEventReadMemoryS16(2, 4) << 16;
    SystemMenuRemovePartyGold(gold);
    PC_INC(6);
    return 0;
}

// 0x3B  CHGLD stores gil at two addresses, low half first.
s32 OpcodeFuncChgld(void) {
    u32 partyGold;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("chgld", 3);
    }
    partyGold = SystemMenuGetPartyGold();
    FieldEventWriteMemoryS16(1, 2, partyGold);
    FieldEventWriteMemoryS16(2, 3, partyGold >> 16);
    PC_INC(4);
    return 0;
}

// Audio status, countdown and window values

s32 OpcodeFuncChmph(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("chmph", 3);
    }
    FieldEventWriteMemoryS16(1, 2, g_AkaoBgmLanes->measureNumber);
    FieldEventWriteMemoryU8(2, 3, g_AkaoBgmLanes->beatCur);
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncChmst(void) {
    u8 mask;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("chmst", 2);
    }
    mask = g_AkaoBgmLanes->activeMask != 0; // CHMST_MUSIC
    if (g_AkaoSfxLanes->activeMask) {
        mask |= CHMST_SOUND;
    }
    FieldEventWriteMemoryU8(2, 2, mask);
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncSttim(void) {
    s32 time;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("sttim", 5);
    }

    time = FieldEventReadMemoryU8(1, 3) * 60 * 60;
    time += FieldEventReadMemoryU8(2, 4) * 60;
    time += FieldEventReadMemoryU8(4, 5);
    Savemap.countdown_timer_seconds = time;

    PC_INC(6);
    return 0;
}

s32 OpcodeFuncWspcl(void) {
    u8 window;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wspcl", 5);
    }

    window = GET_PARAM_U8(1);
    g_WindowData[window].numDisplayType = GET_PARAM_U8(2);
    g_WindowData[window].numDisplayX = GET_PARAM_U8(3);
    g_WindowData[window].numDisplayY = GET_PARAM_U8(4);

    PC_INC(5);
    return 0;
}

s32 OpcodeFuncWnumb(void) {
    u8 window;
    s32 value;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wnumb", 7);
    }

    window = GET_PARAM_U8(2);
    // Bug: without a cast to u16 a low half from 0x8000 on sets all bits of the high half.
    value = FieldEventReadMemoryS16(1, 3);
    value |= FieldEventReadMemoryS16(2, 5) << 16;
    g_WindowData[window].numDisplayValue = value;
    g_WindowData[window].numDisplayLength = GET_PARAM_U8(7);

    PC_INC(8);
    return 0;
}

// Battle parameters and results

s32 OpcodeFuncBtlmd(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("btlmd", 2);
    }

    g_FieldStatePtr->battleParamsMode = GET_PARAM_U8(1);
    g_FieldStatePtr->defeatAllowed = GET_PARAM_U8(2);

    PC_INC(3);
    return 0;
}

s32 OpcodeFuncBtmd2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("btmd2", 2);
    }

    GET_PARAM_16(g_FieldStatePtr->battleParamsMode, 1);
    GET_PARAM_16(g_FieldStatePtr->defeatAllowed, 3); // the high byte is lost: the field has only 8 bits

    PC_INC(5);
    return 0;
}

s32 OpcodeFuncBtrlt(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("btrlt", 2);
    }

    FieldEventWriteMemoryS16(2, 2, g_BattleParams.mode);

    PC_INC(3);
    return 0;
}

s32 OpcodeFuncBtltb(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("btltb", 1);
    }

    g_FieldStatePtr->encounterTableId = GET_PARAM_U8(1);

    PC_INC(2);
    return 0;
}

// Model effects

s32 OpcodeFuncBlink(void) {
    u8 modelId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("blink", 8);
    }

    modelId = THIS_MODEL_ID;
    if (modelId != NO_MODEL) {
        g_FieldEntityPtr[modelId].blinkOff = GET_PARAM_U8(1);
    }

    PC_INC(2);
    return 0;
}

s32 OpcodeFuncKawai(void) {
    u16 size;
    u8 modelId;
    u8 kawaiType;
    u8 type;
    u8* params;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("kawai", 8);
    }

    size = GET_PARAM_U8(1);
    modelId = THIS_MODEL_ID;
    if (modelId != NO_MODEL) {
        kawaiType = GET_PARAM_U8(2);
        // Not loaded yet when the first script of the entity asks for it, or not used at all
        if (g_FieldModelLoaderData[modelId].modelEntryIndex < g_FieldModelData->modelCount) {
            MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[modelId].modelEntryIndex].kawaiType = kawaiType;
        }
        THIS_MODEL.kawaiState = KAWAI_REQUESTED;
        type = kawaiType;
        THIS_MODEL.kawaiOp0 = 0;
        THIS_MODEL.kawaiParams = &GET_PARAM_U8(3);
    }

    // The original does not look for a model here.
    if (modelId != NO_MODEL && type == KAWAI_EYES_MOUTH) {
        params = THIS_MODEL.kawaiParams;
        if (params[0] == 1 && params[1] == params[0] && params[2] == 0) {
            THIS_MODEL.blinkOff = 0;
            THIS_MODEL.blinkTimer = 0;
        } else {
            THIS_MODEL.blinkOff = 1;
        }
    }

    PC_INC(size);
    return 0;
}

s32 OpcodeFuncKawiw(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("kawiw", 0);
    }

    if (THIS_MODEL_ID != NO_MODEL) {
        if (THIS_MODEL.kawaiState != KAWAI_REQUESTED) {
            THIS_MODEL.kawaiState = KAWAI_IDLE;
            PC_INC(1);
            return 0;
        }
        return 1;
    }

    PC_INC(1);
    return 0;
}
