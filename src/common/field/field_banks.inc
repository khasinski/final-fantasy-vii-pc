// Script operands and memory banks

// param gives the offset of a literal (bank 0) or an address within the selected bank.
// In SET2, the high nibble of byte 1 selects the destination bank for the address at byte 2.
// The low nibble selects the source bank for the operand at byte 3.
static u8 FieldEventReadMemoryU8(s16 bankNibble, s16 param) {
    u8 value;
    u8 bankId;

    READ_BANK_ID(bankId, bankNibble);

    switch (bankId) {
    case BANK_CONST:
        value = GET_PARAM_U8(param);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G cons=", value, 2);
        }
        return value;
    case BANK1_8:
    case BANK1_16: {
        s32 offset = GET_PARAM_U8(param);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 2);
        }
        return value;
    }
    case BANK2_8:
    case BANK2_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 2);
        }
        return value;
    }
    case BANK3_8:
    case BANK3_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 2);
        }
        return value;
    }
    case BANK4_8:
    case BANK4_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 2);
        }
        return value;
    }
    case BANK5_8:
    case BANK5_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 2);
        }
        return value;
    }
    case BANK_MAP_8:
    case BANK_MAP_16: {
        s32 offset = GET_PARAM_U8(param);
        value = g_FieldMapVars[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G mapv=", value, 2);
        }
        return value;
    }
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("G data err=", bankId, 2);
    }
    FieldEventDebugError("Bad Event arg!");
    return 0;
}

static void FieldEventWriteMemoryU8(s16 bankNibble, s16 param, u8 value) {
    u8 bankId;

    READ_BANK_ID(bankId, bankNibble);

    switch (bankId) {
    case BANK1_8:
    case BANK1_16: {
        s32 offset = GET_PARAM_U8(param);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK2_8:
    case BANK2_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK3_8:
    case BANK3_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK4_8:
    case BANK4_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK5_8:
    case BANK5_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK_MAP_8:
    case BANK_MAP_16: {
        s32 offset = GET_PARAM_U8(param);
        g_FieldMapVars[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S mapv=", value, 2);
        }
        return;
    }
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("S data err=", bankId, 2);
    }
    FieldEventDebugError("Bad Event arg!");
}

static s16 FieldEventReadMemoryS16(s16 bankNibble, s16 param) {
    u8 bankId;
    s16 value;

    READ_BANK_ID(bankId, bankNibble);

    switch (bankId) {
    case BANK_CONST:
        GET_PARAM_16(value, param);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G cons=", value, 4);
        }
        return value;
    case BANK1_8: {
        s32 offset = GET_PARAM_U8(param);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK1_16: {
        s32 offset = GET_PARAM_U8(param);
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK2_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK2_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK3_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK3_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK4_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK4_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK5_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        value = Savemap.memory_bank_1[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK5_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        value = Savemap.memory_bank_1[offset];
        value |= Savemap.memory_bank_1[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G glov=", value, 4);
        }
        return value;
    }
    case BANK_MAP_8: {
        s32 offset = GET_PARAM_U8(param);
        value = g_FieldMapVars[offset];
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G mapv=", value, 4);
        }
        return value;
    }
    case BANK_MAP_16: {
        s32 offset = GET_PARAM_U8(param);
        value = g_FieldMapVars[offset];
        value |= g_FieldMapVars[offset + 1] << 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("G indx=", offset, 4);
            FieldDebugPrintValue("G mapv=", value, 4);
        }
        return value;
    }
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("G data err=", bankId, 2);
    }
    FieldEventDebugError("Bad Event arg!");
    return 0;
}

static void FieldEventWriteMemoryS16(s16 bankNibble, s16 param, s16 value) {
    u8 bankId;

    READ_BANK_ID(bankId, bankNibble);

    switch (bankId) {
    case BANK1_8: {
        s32 offset = GET_PARAM_U8(param);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK1_16: {
        s32 offset = GET_PARAM_U8(param);
        Savemap.memory_bank_1[offset] = value;
        Savemap.memory_bank_1[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 4);
        }
        return;
    }
    case BANK2_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK2_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(2);
        Savemap.memory_bank_1[offset] = value;
        Savemap.memory_bank_1[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 4);
        }
        return;
    }
    case BANK3_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK3_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(3);
        Savemap.memory_bank_1[offset] = value;
        Savemap.memory_bank_1[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 4);
        }
        return;
    }
    case BANK4_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK4_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(4);
        Savemap.memory_bank_1[offset] = value;
        Savemap.memory_bank_1[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 4);
        }
        return;
    }
    case BANK5_8: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        Savemap.memory_bank_1[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 2);
        }
        return;
    }
    case BANK5_16: {
        s32 offset = GET_PARAM_U8(param) | SAVE_BANK_OFFSET(5);
        Savemap.memory_bank_1[offset] = value;
        Savemap.memory_bank_1[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S glov=", value, 4);
        }
        return;
    }
    case BANK_MAP_8: {
        s32 offset = GET_PARAM_U8(param);
        g_FieldMapVars[offset] = value;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S mapv=", value, 2);
        }
        return;
    }
    case BANK_MAP_16: {
        s32 offset = GET_PARAM_U8(param);
        g_FieldMapVars[offset] = value;
        g_FieldMapVars[offset + 1] = value >> 8;
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("S indx=", offset, 4);
            FieldDebugPrintValue("S mapv=", value, 4);
        }
        return;
    }
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("S data err=", bankId, 2);
    }
    FieldEventDebugError("Bad Event arg!");
}
