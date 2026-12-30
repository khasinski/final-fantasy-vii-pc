// Arithmetic and bitwise operations

// Binary operations take the destination bank in the high nibble and the source bank in the low one.
// The next bytes hold the destination address and the source operand. Unary operations use only
// the low nibble for the destination bank. An 8-bit write to a 16-bit bank leaves the high byte intact.

// 0x8F  AND  Dest &= Oper, 8 bits
s32 OpcodeFuncAnd(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("and", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) & FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x90  AND2  Dest &= Oper, 16 bits
s32 OpcodeFuncAnd2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("and2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) & FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x91  OR  Dest |= Oper, 8 bits
s32 OpcodeFuncOr(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("or", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) | FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x92  OR2  Dest |= Oper, 16 bits
s32 OpcodeFuncOr2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("or2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) | FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x93  XOR  Dest ^= Oper, 8 bits
s32 OpcodeFuncXor(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("xor", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) ^ FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x94  XOR2  Dest ^= Oper, 16 bits
s32 OpcodeFuncXor2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("xor2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) ^ FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x85  PLUS  Dest += Oper, 8 bits, wraps around
s32 OpcodeFuncPlus(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("plus", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) + FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x76  PLUS!  Dest += Oper, 8 bits, stops at 255
s32 OpcodeFuncPlusEx(void) {
    s16 sum;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("plus!", 3);
    }
    sum = FieldEventReadMemoryU8(1, 2) + FieldEventReadMemoryU8(2, 3);
    if (sum > 255) {
        sum = 255;
    }
    FieldEventWriteMemoryU8(1, 2, sum);
    PC_INC(4);
    return 0;
}

// 0x86  PLUS2  Dest += Oper, 16 bits, wraps around
s32 OpcodeFuncPlus2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("plus2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) + FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x77  PLS2!  Dest += Oper, 16 bits, stops at 32767
// Negative overflow still wraps.
s32 OpcodeFuncPls2Ex(void) {
    s32 sum;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pls2!", 3);
    }
    sum = FieldEventReadMemoryS16(1, 2) + FieldEventReadMemoryS16(2, 3);
    if (sum > 32767) {
        sum = 32767;
    }
    FieldEventWriteMemoryS16(1, 2, sum);
    PC_INC(5);
    return 0;
}

// 0x87  MINUS  Dest -= Oper, 8 bits, wraps around
s32 OpcodeFuncMinus(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("minus", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) - FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x78  MINS!  Dest -= Oper, 8 bits, stops at 0
s32 OpcodeFuncMinsEx(void) {
    s16 differ;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mins!", 3);
    }
    differ = FieldEventReadMemoryU8(1, 2) - FieldEventReadMemoryU8(2, 3);
    if (differ < 0) {
        differ = 0;
    }
    FieldEventWriteMemoryU8(1, 2, differ);
    PC_INC(4);
    return 0;
}

// 0x88  MINS2  Dest -= Oper, 16 bits, wraps around
s32 OpcodeFuncMins2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mins2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) - FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x79  MNS2!  Dest -= Oper, 16 bits
// Original bug: every difference at or below 32767 becomes 0x8000, even positive values.
s32 OpcodeFuncMns2Ex(void) {
    s32 differ;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mns2!", 3);
    }
    differ = FieldEventReadMemoryS16(1, 2) - FieldEventReadMemoryS16(2, 3);
    if (differ <= 0x7FFF) {
        differ = 0x8000;
    }
    FieldEventWriteMemoryS16(1, 2, differ);
    PC_INC(5);
    return 0;
}

// 0x89  MUL  Dest *= Oper, 8 bits, wraps around
s32 OpcodeFuncMul(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mul", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) * FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x8A  MUL2  Dest *= Oper, 16 bits, wraps around
s32 OpcodeFuncMul2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mul2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) * FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x8B  DIV  Dest /= Oper, 8 bits, rounded towards 0
s32 OpcodeFuncDiv(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("div", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) / FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x8C  DIV2  Dest /= Oper, 16 bits, rounded towards 0
s32 OpcodeFuncDiv2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("div2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) / FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x8D  REMAI  Dest %= Oper, 8 bits
s32 OpcodeFuncRemai(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("remai", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) % FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

// 0x8E  REMA2  Dest %= Oper, 16 bits
s32 OpcodeFuncRema2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("rema2", 3);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(1, 2) % FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

// 0x95  INC  Dest++, 8 bits, wraps around
s32 OpcodeFuncInc(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("inc", 2);
    }
    FieldEventWriteMemoryU8(2, 2, FieldEventReadMemoryU8(2, 2) + 1);
    PC_INC(3);
    return 0;
}

// 0x7A  INC!  Dest++, 8 bits, stops at 255
s32 OpcodeFuncIncEx(void) {
    s16 result;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("inc!", 2);
    }
    result = FieldEventReadMemoryU8(2, 2) + 1;
    if (result >= 256) {
        result = 255;
    }
    FieldEventWriteMemoryU8(2, 2, result);
    PC_INC(3);
    return 0;
}

// 0x96  INC2  Dest++, 16 bits, wraps around
s32 OpcodeFuncInc2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("inc2", 3);
    }
    FieldEventWriteMemoryS16(2, 2, FieldEventReadMemoryS16(2, 2) + 1);
    PC_INC(3);
    return 0;
}

// 0x7B  INC2!  Dest++, 16 bits, stops at 32767
s32 OpcodeFuncInc2Ex(void) {
    s32 sum;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("inc2!", 3);
    }
    sum = FieldEventReadMemoryS16(2, 2) + 1;
    if (sum > 32767) {
        sum = 32767;
    }
    FieldEventWriteMemoryS16(2, 2, sum);
    PC_INC(3);
    return 0;
}

// 0x97  DEC  Dest--, 8 bits, wraps around
s32 OpcodeFuncDec(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dec", 2);
    }
    FieldEventWriteMemoryU8(2, 2, FieldEventReadMemoryU8(2, 2) - 1);
    PC_INC(3);
    return 0;
}

// 0x7C  DEC!  Dest--, 8 bits, stops at 0
s32 OpcodeFuncDecEx(void) {
    s16 differ;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dec!", 2);
    }
    differ = FieldEventReadMemoryU8(2, 2) - 1;
    if (differ < 0) {
        differ = 0;
    }
    FieldEventWriteMemoryU8(2, 2, differ);
    PC_INC(3);
    return 0;
}

// 0x98  DEC2  Dest--, 16 bits, wraps around
s32 OpcodeFuncDec2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dec2", 3);
    }
    FieldEventWriteMemoryS16(2, 2, FieldEventReadMemoryS16(2, 2) - 1);
    PC_INC(3);
    return 0;
}

// 0x7D  DEC2!  Dest--, 16 bits
// Original bug: the result always fits below 32768, so this always writes 0x8000.
s32 OpcodeFuncDec2Ex(void) {
    s32 result;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dec2!", 3);
    }
    result = FieldEventReadMemoryS16(2, 2) - 1;
    if (result <= 0x7FFF) {
        result = 0x8000;
    }
    FieldEventWriteMemoryS16(2, 2, result);
    PC_INC(3);
    return 0;
}

// 0x99  RANDM  a random byte into Dest
s32 OpcodeFuncRandm(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("randm", 2);
    }
    g_RandomTableIndex += g_RandomTableStep;
    FieldEventWriteMemoryU8(2, 2, g_RandomTable[g_RandomTableIndex]);
    PC_INC(3);
    return 0;
}

// 0x7F  RDMSD  seed the random numbers of RANDM
// The low four bits of the seed set the step through the random table.
s32 OpcodeFuncRdmsd(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("rdmsd", 2);
    }
    g_RandomTableStep = (FieldEventReadMemoryU8(2, 2) << 4) + 1;
    PC_INC(3);
    return 0;
}
