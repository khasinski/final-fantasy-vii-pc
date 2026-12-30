// Battle AI interpreter

static u16 BattleScriptReadU16(void) {
    s32 value;

    value = g_BattleScript[g_BattleScriptVm->pc++];
    value |= g_BattleScript[g_BattleScriptVm->pc++] << 8;

    return value;
}

// Finds the memory of a script address and returns the bit offset in it.
// For example, 0x2008 reads g_BattleState.lastActionRelIndex at byte 1,
// and 0x4160 reads the unit's curHP at byte 0x2C (0x4000 + 0x2C * 8).
static s32 BattleScriptResolveAddr(s32 unitSlot, s32 bitAddress, void** base) {
    if (bitAddress < SCRIPT_ADDR_BATTLE) {
        *base = &g_BattleState.scriptUnitVars[unitSlot];
    } else if (bitAddress < SCRIPT_ADDR_UNIT) {
        *base = &g_BattleState;
        bitAddress -= SCRIPT_ADDR_BATTLE;
    } else {
        *base = &g_BattleState.combatant[unitSlot];
        bitAddress -= SCRIPT_ADDR_UNIT;
    }
    return bitAddress;
}

// Only WIDTH_BIT uses the low three address bits. Wider accesses select the containing byte, halfword or word.
void BattleOpcodeWriteVal(s32 unitSlot, s32 width, s32 bitAddress, s32 value) {
    void* base;
    s32 bitOffset;
    u8 bitMask;
    u8* bytes;
    u16* halfwords;

    bitOffset = BattleScriptResolveAddr(unitSlot, bitAddress, &base);
    switch (width) {
    case WIDTH_BIT:
        bytes = (u8*)base;
        bytes += bitOffset >> 3;
        bitMask = 1 << (bitOffset & 7);

        // Clear the bit before setting it
        *bytes = *bytes & ~bitMask;
        if (value != 0) {
            *bytes |= bitMask;
        }
        break;
    case WIDTH_BYTE:
        bytes = (u8*)base;
        bytes += bitOffset / 8;
        *bytes = value;
        break;
    case WIDTH_HALF:
        halfwords = (u16*)base;
        halfwords += bitOffset / 16;
        *halfwords = value;
        break;
    case WIDTH_WORD:
        base = (u32*)base + (bitOffset / 32);
        *((u32*)base) = value;
        break;
    }
}

// WIDTH_WORD reads all 32 bits here. The top byte is lost if the result goes onto the operand stack.
s32 BattleOpcodeReadVal(s32 unitSlot, s32 width, s32 bitAddress) {
    s32 result;
    void* base;
    s32 bitOffset;
    u8* bytes;
    u16* halfwords;
    u32* words;

    bitOffset = BattleScriptResolveAddr(unitSlot, bitAddress, &base);
    switch (width) {
    case WIDTH_BIT:
        bytes = (u8*)base;
        result = (bytes[bitOffset >> 3] >> (bitOffset & 7)) & 1;
        break;
    case WIDTH_BYTE:
        bytes = (u8*)base;
        result = bytes[bitOffset >> 3];
        break;
    case WIDTH_HALF:
        halfwords = (u16*)base;
        result = halfwords[bitOffset >> 4];
        break;
    case WIDTH_WORD:
        words = (u32*)base;
        result = words[bitOffset >> 5];
        break;
    }
    return result;
}

// Push `value` onto the operand stack, least significant byte
// first, so that it lies there big-endian. The cases deliberately fall through so that each one
// pushes one fewer byte than the last.
// 3 bytes for WIDTH_WORD, 2 for WIDTH_HALF, otherwise 1.
static void BattleOpcodePushToStack(s32 widthType, u32 value) {
    switch (widthType) {
    case WIDTH_WORD:
        g_BattleScriptVm->stack[--g_BattleScriptVm->sp] = value;
        value >>= 8;
    case WIDTH_HALF:
        g_BattleScriptVm->stack[--g_BattleScriptVm->sp] = value;
        value >>= 8;
    case WIDTH_BYTE:
    case WIDTH_BIT:
        g_BattleScriptVm->stack[--g_BattleScriptVm->sp] = value;
    }
}

// The stack grows downward. Pushing a set in reverse leaves the header at sp, then a 16-bit mask,
// then one value per set bit in ascending unit order. A scalar has one value and no stored mask.
void BattleOpcodeStoreVal(s32 header) {
    s32 kind = header >> 4;
    s32 width = header & 0xF;
    s32 i;

    switch (kind) {
    case OPERAND_VALUE:
        BattleOpcodePushToStack(width, g_BattleScriptVm->operandValues[0][0]);
        break;
    case OPERAND_ADDRESS:
        BattleOpcodePushToStack(WIDTH_HALF, g_BattleScriptVm->operandValues[0][0]);
        break;
    case OPERAND_SET:
        for (i = LEN(g_BattleScriptVm->operandValues[0]); i > 0; --i) {
            if ((g_BattleScriptVm->operandMask[0] >> (i - 1)) & 1) {
                BattleOpcodePushToStack(width, g_BattleScriptVm->operandValues[0][i - 1]);
            }
        }
        BattleOpcodePushToStack(WIDTH_HALF, g_BattleScriptVm->operandMask[0]);
        break;
    }

    g_BattleScriptVm->sp--;
    g_BattleScriptVm->stack[g_BattleScriptVm->sp] = header;
}

// Pop a big-endian value off the operand stack. The inverse of
// BattleOpcodePushToStack, and likewise falls through so each case consumes one byte;
// 3 bytes for WIDTH_WORD, 2 for WIDTH_HALF, otherwise 1.
static s32 BattleOpcodePopFromStack(s32 widthType) {
    s32 value = 0;
    u8 byte;

    switch (widthType) {
    case WIDTH_WORD:
        value = g_BattleScriptVm->stack[g_BattleScriptVm->sp++];
    case WIDTH_HALF:
        byte = g_BattleScriptVm->stack[g_BattleScriptVm->sp++];
        value <<= 8;
        value |= byte;
    case WIDTH_BYTE:
    case WIDTH_BIT:
        byte = g_BattleScriptVm->stack[g_BattleScriptVm->sp++];
        value <<= 8;
        value |= byte;
    }
    return value;
}

// Pop into one operand row and return its header. Scalars fill every slot so a scalar and a set
// can be compared slot by slot. Reading a set leaves all slots outside its mask untouched.
s32 BattleOpcodeLoadVal(s32 row) {
    s32 header = g_BattleScriptVm->stack[g_BattleScriptVm->sp++];
    s32 scalar;
    s32 kind;
    s32 width;
    s32 i;

    kind = header >> 4;
    width = header & 0xF;

    g_BattleScriptVm->operandKind[row] = kind;
    g_BattleScriptVm->operandWidth[row] = width;

    switch (kind) {
    case OPERAND_VALUE:
        g_BattleScriptVm->operandMask[row] = ALL_UNITS_MASK;
        scalar = BattleOpcodePopFromStack(width);
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleScriptVm->operandValues[row][i] = scalar;
        }
        break;
    case OPERAND_ADDRESS:
        g_BattleScriptVm->operandValues[row][0] = BattleOpcodePopFromStack(WIDTH_HALF);
        break;
    case OPERAND_SET:
        g_BattleScriptVm->operandMask[row] = BattleOpcodePopFromStack(WIDTH_HALF);
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_BattleScriptVm->operandMask[row] >> i) & 1) {
                g_BattleScriptVm->operandValues[row][i] = BattleOpcodePopFromStack(width);
            }
        }
        break;
    }
    return header;
}

// Evaluate the operand on top of the operand stack without consuming it: run the
// normal operand fetch, then rewind the stack pointer to where it started so
// the operand bytes it popped stay available to the next read.
static s32 BattleOpcodeLoadValWithoutPop(s32 row) {
    s32 sp = g_BattleScriptVm->sp;
    s32 result = BattleOpcodeLoadVal(row);

    g_BattleScriptVm->sp = sp;
    return result;
}

u32 BattleOpcodeMakeMath(s32 leftSlot, s32 rightSlot) {
    s32 a = g_BattleScriptVm->operandValues[0][leftSlot];
    s32 b = g_BattleScriptVm->operandValues[1][rightSlot];
    u32 result = 0;

    switch (g_BattleScriptVm->opcode) {
    case SCRIPT_OP_ADD:
        result = a + b;
        break;
    case SCRIPT_OP_SUB:
        result = a - b;
        break;
    case SCRIPT_OP_MUL:
        result = a * b;
        break;
    case SCRIPT_OP_DIV:
        result = (u32)a / (u32)b;
        break;
    case SCRIPT_OP_MOD:
        result = (u32)a % (u32)b;
        break;
    case SCRIPT_OP_AND:
        result = a & b;
        break;
    case SCRIPT_OP_OR:
        result = a | b;
        break;
    case SCRIPT_OP_NOT:
        result = ~a;
        break;
    }
    return result;
}

static s32 BattleScriptCompare(s32 leftSlot, s32 rightSlot) {
    u32 a = g_BattleScriptVm->operandValues[0][leftSlot];
    u32 b = g_BattleScriptVm->operandValues[1][rightSlot];
    s32 result = 0;

    switch (g_BattleScriptVm->opcode) {
    case SCRIPT_OP_EQ:
        if (a == b) {
            result = 1;
        }
        break;
    case SCRIPT_OP_NE:
        if (a != b) {
            result = 1;
        }
        break;
    case SCRIPT_OP_GE:
        if (a >= b) {
            result = 1;
        }
        break;
    case SCRIPT_OP_LE:
        if (a <= b) {
            result = 1;
        }
        break;
    case SCRIPT_OP_GT:
        if (a > b) {
            result = 1;
        }
        break;
    case SCRIPT_OP_LT:
        if (a < b) {
            result = 1;
        }
        break;
    }

    return result;
}

static s32 BattleOpcodeValueConvertToBool(s32 row) {
    u16 mask = g_BattleScriptVm->operandMask[row];
    u16 nonzeroMask = 0;
    s32 unitSlot;

    for (unitSlot = 0; unitSlot < LEN(g_BattleScriptVm->operandValues[row]); unitSlot++) {
        if (((mask >> unitSlot) & 1) && (g_BattleScriptVm->operandValues[row][unitSlot] != 0)) {
            nonzeroMask |= 1 << unitSlot;
        }
    }

    return nonzeroMask != 0;
}

// Jumps and stores take the first selected unit's value, or zero for an empty set. Boolean operators
// instead test whether any selected unit has a nonzero value. Opcode 83 also needs to know which form it popped.
static s32 BattleScriptCollapseSet(s32 row) {
    s32 unitSlot;
    s32 firstValue;
    s32 mask;
    s32 wasSet = 0;

    if (g_BattleScriptVm->operandKind[row] == OPERAND_SET) {
        firstValue = 0;
        mask = g_BattleScriptVm->operandMask[row];
        for (unitSlot = 0; unitSlot < NUM_BATTLE_ACTOR; unitSlot++) {
            if ((mask >> unitSlot) & 1) {
                firstValue = g_BattleScriptVm->operandValues[row][unitSlot];
                break;
            }
        }
        g_BattleScriptVm->operandMask[row] = ALL_UNITS_MASK;
        for (unitSlot = 0; unitSlot < NUM_BATTLE_ACTOR; unitSlot++) {
            g_BattleScriptVm->operandValues[row][unitSlot] = firstValue;
        }
        wasSet = 1;
    }
    return wasSet;
}


static s32 BattleGetAttackMpCost(s32 attackId);
static void BattleScriptCopySavemapByte(s32 isWrite, s32 index);
static s32 BattleOpcodeCountActiveBits(u16 mask);
static AttackData* BattleGetAttackData(s32 id);

// Run a script until opcode 0x73. The high nibble selects an instruction
// group. A scalar applies to every unit. A set carries one value per
// selected unit. Comparing sets produces a mask of matches.
void BattleOpcodeCycle(s32 unitSlot, u8* script, s32 presetIdx) {
    struct {
        u8* format;
        s32 args[17];
    } debug;

    u8 buffer[0x100]; // unused stack space for opcode A0. The game reads the format and arguments but never prints.
    s32 storeWidth;
    s32 fieldAddress;
    s32 unitMask;
    s32 done;
    u8 messageByte;
    s32 extraBytes;
    s32 bitAddress;
    s32 header;
    s32 matchingUnits;
    s32 i;
    s32 j;

    done = 0;
    g_BattleScript = script;

    // the VM state reuses the scratchpad that g_CurrentAction points to
    g_BattleScriptVm = &((BattleScratch*)g_CurrentAction)->script;

    g_BattleScriptVm->unitSlot = unitSlot;
    g_BattleScriptVm->pc = 0;
    g_BattleScriptVm->sp = LEN(g_BattleScriptVm->stack);

    while (!done) {
        g_BattleScriptVm->opcode = g_BattleScript[g_BattleScriptVm->pc++];
        g_BattleScriptVm->opcodeParam = g_BattleScriptVm->opcode & 0xF; // width, op filter, subop selector
        g_BattleScriptVm->opcodeGroup = g_BattleScriptVm->opcode >> 4;

        switch (g_BattleScriptVm->opcodeGroup) {
        case 0: // 0W aaaa: Pushes value at address aaaa with a width of W
            bitAddress = BattleScriptReadU16();
            if (bitAddress >= SCRIPT_ADDR_UNIT) {
                // BattleUnit field: push it for every unit as a set
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleScriptVm->operandValues[0][i] =
                        BattleOpcodeReadVal(i, g_BattleScriptVm->opcode, bitAddress);
                }
                g_BattleScriptVm->operandMask[0] = ALL_UNITS_MASK;
                BattleOpcodeStoreVal(g_BattleScriptVm->opcodeParam + (OPERAND_SET << 4));
            } else {
                s32 value = BattleOpcodeReadVal(g_BattleScriptVm->unitSlot, g_BattleScriptVm->opcode, bitAddress);
                g_BattleScriptVm->operandValues[0][0] = value;
                BattleOpcodeStoreVal(g_BattleScriptVm->opcode);
            }
            break;

        case 1: // 1W aaaa: Pushes address aaaa with a width of W
            g_BattleScriptVm->operandValues[0][0] = BattleScriptReadU16();
            BattleOpcodeStoreVal(g_BattleScriptVm->opcode);
            break;

        case 2: // Invalid opcode; does nothing
            break;

        case 3: // 3X: math on the top two values (X = 7 is unary)
            g_BattleScriptVm->operandWidth[1] = WIDTH_BIT;
            g_BattleScriptVm->operandKind[1] = OPERAND_VALUE;
            g_BattleScriptVm->operandMask[1] = ALL_UNITS_MASK;

            if (g_BattleScriptVm->opcodeParam != 7) {
                BattleOpcodeLoadVal(1);
            }

            BattleOpcodeLoadVal(0);

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if (((g_BattleScriptVm->operandMask[0] & g_BattleScriptVm->operandMask[1]) >> i) & 1) {
                    g_BattleScriptVm->operandValues[0][i] = BattleOpcodeMakeMath(i, i);
                }
            }

            header = g_BattleScriptVm->operandWidth[0];
            if (header < g_BattleScriptVm->operandWidth[1]) {
                header = g_BattleScriptVm->operandWidth[1];
            }

            if (g_BattleScriptVm->operandKind[0] != OPERAND_VALUE ||
                g_BattleScriptVm->operandKind[1] != OPERAND_VALUE) {
                header |= OPERAND_SET << 4;
                g_BattleScriptVm->operandMask[0] &= g_BattleScriptVm->operandMask[1];
            }
            BattleOpcodeStoreVal(header);
            break;

        case 4: // 4X: Two scalars give a truth value. A comparison involving a set gives a mask of matching units.
            matchingUnits = 0;
            BattleOpcodeLoadVal(1);
            BattleOpcodeLoadVal(0);

            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                s32 mask = g_BattleScriptVm->operandMask[0] & g_BattleScriptVm->operandMask[1];
                if (((mask >> i) & 1) && BattleScriptCompare(i, i)) {
                    matchingUnits |= 1 << i;
                }
            }

            if (g_BattleScriptVm->operandKind[0] == OPERAND_VALUE &&
                g_BattleScriptVm->operandKind[1] == OPERAND_VALUE) {
                g_BattleScriptVm->operandValues[0][0] = matchingUnits != 0;
                BattleOpcodeStoreVal(WIDTH_BIT);
            } else {
                g_BattleScriptVm->operandValues[0][0] = matchingUnits;
                BattleOpcodeStoreVal(WIDTH_HALF);
            }
            break;

        case 5: // 5X: boolean logic on top one or two values (depending on operation)
            switch (g_BattleScriptVm->opcodeParam) {
            case 0: // logical AND
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);

                g_BattleScriptVm->operandValues[0][0] =
                    BattleOpcodeValueConvertToBool(1) & BattleOpcodeValueConvertToBool(0);
                BattleOpcodeStoreVal(WIDTH_BIT);
                break;
            case 1: // logical OR
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);

                g_BattleScriptVm->operandValues[0][0] =
                    BattleOpcodeValueConvertToBool(1) | BattleOpcodeValueConvertToBool(0);
                BattleOpcodeStoreVal(WIDTH_BIT);
                break;
            case 2: // logical NOT
                BattleOpcodeLoadVal(0);

                g_BattleScriptVm->operandValues[0][0] = BattleOpcodeValueConvertToBool(0) == 0;
                BattleOpcodeStoreVal(WIDTH_BIT);
                break;
            }
            break;

        case 6: // 60 b, 61 bb, 62 bbb: push a 1, 2, or 3 byte constant
            extraBytes = 0;
            g_BattleScriptVm->operandValues[0][0] = 0;
            switch (g_BattleScriptVm->opcodeParam) {
            case 2:
                extraBytes = 1;
                g_BattleScriptVm->operandValues[0][0] = g_BattleScript[g_BattleScriptVm->pc + 2] << 16;
            case 1:
                extraBytes++;
                g_BattleScriptVm->operandValues[0][0] |= g_BattleScript[g_BattleScriptVm->pc + 1] << 8;
            case 0:
                g_BattleScriptVm->operandValues[0][0] |= g_BattleScript[g_BattleScriptVm->pc];
                g_BattleScriptVm->pc += 1 + extraBytes;
                BattleOpcodeStoreVal(g_BattleOpcodeConstHeaders[extraBytes]);
                break;
            }
            break;

        case 7: // 7x: logic flow subops
            switch (g_BattleScriptVm->opcodeParam) {
            case 0: { // 70 aaaa: pop a value, jump if it is 0
                s32 jumpOffset = BattleScriptReadU16();
                BattleOpcodeLoadVal(0);
                BattleScriptCollapseSet(0);
                if (g_BattleScriptVm->operandValues[0][0] == 0) {
                    g_BattleScriptVm->pc = jumpOffset;
                }
                break;
            }
            case 1: { // 71 aaaa: pop a value, jump if it differs from the next one, which stays
                s32 jumpOffset = BattleScriptReadU16();
                BattleOpcodeLoadVal(1);
                BattleScriptCollapseSet(1);
                BattleOpcodeLoadValWithoutPop(0);
                BattleScriptCollapseSet(0);
                if (g_BattleScriptVm->operandValues[0][0] != g_BattleScriptVm->operandValues[1][0]) {
                    g_BattleScriptVm->pc = jumpOffset;
                }
                break;
            }
            case 2: // 72 aaaa: unconditional jump
                g_BattleScriptVm->pc = BattleScriptReadU16();
                break;
            case 3: // 73: break/end script
                done = 1;
                break;
            case 4: // 74: pop value
                BattleOpcodeLoadVal(0);
                break;
            case 5: // 75: the party member runs the AI script of another character from now on
                BattleOpcodeLoadVal(0);
                if (presetIdx >= 0) {
                    BattleSetPartyScriptOverride(presetIdx, g_BattleScriptVm->operandValues[0][0]);
                }
                break;
            }
            break;

        case 8: // 8X: unit selection, random numbers and MP cost
            // Example of targeting the living opponents with the least HP, including ties
            // 12 70 20   push the address of scriptTargetMask (0x2070)
            // 02 A0 20   read scriptOpponentAliveMask (0x20A0)
            // 03 60 41   read curHP (0x4160) for every slot
            // 80 85 90   filter by the mask, select the minimum HP, store the resulting mask
            switch (g_BattleScriptVm->opcodeParam) {
            case 0: // 80: Restrict a set to the units in a mask (does nothing when the top value is an address)
                BattleOpcodeLoadValWithoutPop(0);
                if (g_BattleScriptVm->operandKind[0] != OPERAND_ADDRESS) {
                    s32 header = BattleOpcodeLoadVal(0);
                    BattleOpcodeLoadVal(1);
                    g_BattleScriptVm->operandMask[0] &= g_BattleScriptVm->operandValues[1][0];
                    BattleOpcodeStoreVal(header);
                }
                break;
            case 2: // 82: Push one random set bit from a mask
                BattleOpcodeLoadVal(0);
                g_BattleScriptVm->operandValues[0][0] =
                    (u16)BattleOpcodeGetRndBit(g_BattleScriptVm->operandValues[0][0]);
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            case 1: // 81: Push a random u16
                g_BattleScriptVm->operandValues[0][0] = BattleGetRndU16();
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            case 3: { // 83: Count the units in a mask; if the operand is a set, take the first unit's value instead
                s32 header = WIDTH_BYTE;
                BattleOpcodeLoadVal(0);
                if (BattleScriptCollapseSet(0)) {
                    header = g_BattleScriptVm->operandWidth[0];
                } else {
                    s32 count = BattleOpcodeCountActiveBits(g_BattleScriptVm->operandValues[0][0] & ALL_UNITS_MASK);
                    g_BattleScriptVm->operandValues[0][0] = count;
                }
                BattleOpcodeStoreVal(header);
                break;
            }
            case 4: { // 84: Mask of the units holding the maximum value (ties included)
                u32 max = 0;
                s32 maxMask = 0;
                s32 candidateSlot;

                BattleOpcodeLoadVal(0);

                for (candidateSlot = 0; candidateSlot < NUM_BATTLE_ACTOR; candidateSlot++) {
                    if ((g_BattleScriptVm->operandMask[0] >> candidateSlot) & 1) {
                        if (g_BattleScriptVm->operandValues[0][candidateSlot] == max) {
                            maxMask |= 1 << candidateSlot;
                        } else if (max < g_BattleScriptVm->operandValues[0][candidateSlot]) {
                            max = g_BattleScriptVm->operandValues[0][candidateSlot];
                            maxMask = 1 << candidateSlot;
                        }
                    }
                }

                g_BattleScriptVm->operandValues[0][0] = (u16)maxMask;
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            }
            case 5: {               // 85: Mask of the units holding the minimum value (ties included)
                u32 min = 0xFFFFFF; // the largest value in the stack
                s32 minMask = 0;
                s32 candidateSlot;

                BattleOpcodeLoadVal(0);

                for (candidateSlot = 0; candidateSlot < NUM_BATTLE_ACTOR; candidateSlot++) {
                    if ((g_BattleScriptVm->operandMask[0] >> candidateSlot) & 1) {
                        if (g_BattleScriptVm->operandValues[0][candidateSlot] == min) {
                            minMask |= 1 << candidateSlot;
                        } else if (g_BattleScriptVm->operandValues[0][candidateSlot] < min) {
                            min = g_BattleScriptVm->operandValues[0][candidateSlot];
                            minMask = 1 << candidateSlot;
                        }
                    }
                }

                g_BattleScriptVm->operandValues[0][0] = (u16)minMask;
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            }
            case 6: // 86: MP cost of attack ID n
                BattleOpcodeLoadVal(0);
                g_BattleScriptVm->operandValues[0][0] = BattleGetAttackMpCost(g_BattleScriptVm->operandValues[0][0]);
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            case 7: // 87: 1 << n
                BattleOpcodeLoadVal(0);
                g_BattleScriptVm->operandValues[0][0] = 1 << g_BattleScriptVm->operandValues[0][0];
                BattleOpcodeStoreVal(WIDTH_HALF);
                break;
            }
            break;

        case 9: // 9x: stores, actions and messages
            switch (g_BattleScriptVm->opcodeParam) {
            case 0: // 90: Pop the value, then the destination address and its access width.
                BattleOpcodeLoadVal(0);
                BattleScriptCollapseSet(0);
                BattleOpcodeLoadVal(1);

                storeWidth = g_BattleScriptVm->operandWidth[1];

                if (g_BattleScriptVm->operandValues[1][0] >= SCRIPT_ADDR_UNIT) {
                    // A unit field needs a third operand, the address of the mask of units to update.
                    // Preserve the destination before popping that address into the same row.
                    fieldAddress = g_BattleScriptVm->operandValues[1][0];
                    BattleOpcodeLoadVal(1);

                    unitMask = BattleOpcodeReadVal(g_BattleScriptVm->unitSlot, g_BattleScriptVm->operandWidth[1],
                                                   g_BattleScriptVm->operandValues[1][0]);

                    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                        if ((1 << i) & unitMask) {
                            BattleOpcodeWriteVal(i, storeWidth, fieldAddress, g_BattleScriptVm->operandValues[0][0]);
                        }
                    }
                } else {
                    s32 value = g_BattleScriptVm->operandValues[0][0];
                    BattleOpcodeWriteVal(g_BattleScriptVm->unitSlot, storeWidth, g_BattleScriptVm->operandValues[1][0],
                                         value);
                }
                break;
            case 1: // 91: Pop a value
                BattleOpcodeLoadVal(0);
                break;
            case 2: { // 92: Queue an action (command and attack from the two operands) for the script's own unit
                s32 actorSlot;

                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);

                actorSlot = SysGetHighestBitNumber(g_BattleState.scriptSelfMask);
                BattleQueueOpcodeAction(actorSlot, g_BattleScriptVm->operandValues[0][0],
                                        g_BattleScriptVm->operandValues[1][0]);
                break;
            }
            case 3: { // 93: Queue a command to show the inline message, then skip past the string
                s32 msgId =
                    BattleAddMessageToStringBuffer(&g_BattleScript[g_BattleScriptVm->pc], g_BattleState.messageArgs);

                BattleQueueOpcodeAction(g_BattleScriptVm->unitSlot, CMD_SHOW_MESSAGE, BATTLE_STRING(msgId));
                while ((messageByte = g_BattleScript[g_BattleScriptVm->pc++]) != TEXT_END) {
                    // these control codes are followed by 2 operand bytes
                    if (messageByte >= BATTLE_MSG_ARG_START && messageByte <= BATTLE_MSG_ARG_END) {
                        g_BattleScriptVm->pc += 2;
                    }
                }
                break;
            }
            case 4: // 94: Copy HP, MP, status and turn state from the first unit in one mask to the units in another
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);

                for (j = 0; j < NUM_BATTLE_ACTOR; j++) {
                    if (g_BattleScriptVm->operandValues[1][0] & (1 << j)) {
                        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                            if (g_BattleScriptVm->operandValues[0][0] & (1 << i)) {
                                BattleTransferUnitState(i, j);
                            }
                        }
                        break;
                    }
                }
                break;
            case 5: // 95: Copy a byte between a battle-wide variable and save memory bank 1
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                BattleScriptCopySavemapByte(g_BattleScriptVm->operandValues[0][0],
                                            g_BattleScriptVm->operandValues[1][0]);
                break;
            case 6: // 96: Elemental check for the units in a mask
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                BattleScriptCheckAffinity(g_BattleScriptVm->operandValues[0][0], g_BattleScriptVm->operandValues[1][0],
                                          0);
                break;
            }
            break;

        case 10: // Ax: debug
            switch (g_BattleScriptVm->opcodeParam) {
            case 0: { // A0 n "format": debug print; pops its n arguments and prints nothing
                s32 argCount = g_BattleScript[g_BattleScriptVm->pc++];
                debug.format = &g_BattleScript[g_BattleScriptVm->pc];

                while (g_BattleScript[g_BattleScriptVm->pc++] != 0) {
                }

                for (i = 0; i < argCount; i++) {
                    BattleOpcodeLoadVal(0);
                    BattleScriptCollapseSet(0);
                    debug.args[i] = g_BattleScriptVm->operandValues[0][0];
                }
                break;
            }
            case 1: // A1: Pop two values
                BattleOpcodeLoadVal(1);
                BattleOpcodeLoadVal(0);
                break;
            }
            break;
        }
    }
}

void BattleInitScriptContext(s32 unitSlot, s32 priority, s32 scriptArg) {
    s32 opponentAliveMask;
    s32 opponentDeadMask;
    s32 allyAliveMask;
    s32 allyDeadMask;
    s32 activeOpponents;
    s32 activeAllies;
    s32 swapTmp;

    g_BattleScriptActionPriority = priority;
    g_BattleScriptArg = scriptArg;

    if (unitSlot < 0) {
        return;
    }

    // Masks default to the enemy's perspective (opponents = party, allies = enemies)
    activeOpponents = g_BattleState.playerUnitMask & g_BattleData.longRangeTargetMask;
    activeAllies = g_BattleState.enemyUnitMask & g_BattleData.longRangeTargetMask;

    opponentAliveMask = activeOpponents & ~g_BattleData.downedActors;
    opponentDeadMask = activeOpponents & g_BattleData.downedActors;
    allyAliveMask = activeAllies & ~g_BattleData.downedActors;
    allyDeadMask = activeAllies & g_BattleData.downedActors;

    // Swap to the party's perspective when the actor is on the party team
    if (BattleUnitIsOnPartyTeam(unitSlot)) {
        swapTmp = opponentAliveMask;
        opponentAliveMask = allyAliveMask;
        allyAliveMask = swapTmp;

        swapTmp = opponentDeadMask;
        opponentDeadMask = allyDeadMask;
        allyDeadMask = swapTmp;
    }

    opponentAliveMask &= ~g_BattleWork.petrifiedMask;

    g_BattleState.scriptSelfMask = 1 << unitSlot;
    g_BattleState.scriptAllyAliveMask = allyAliveMask;
    g_BattleState.scriptAllyDeadMask = allyDeadMask;
    g_BattleState.scriptOpponentDeadMask = opponentDeadMask;
    g_BattleState.scriptOpponentAliveMask = opponentAliveMask;
    g_BattleState.scriptTargetMask = opponentAliveMask;

    g_BattleState.allUnitsMask = g_BattleData.unitPresentMask & g_BattleState.presentMask;
    g_BattleState.partyGil = Savemap.gil;
}

static void BattleQueueOpcodeAction(s16 unitSlot, s16 cmdIndex, s16 attackIndex) {
    BattleActionEntry action;
    u8 categories[] = {CMD_SUMMON, CMD_ENEMY_SKILL};
    u8 categoryBases[] = {SUMMON_START, ENEMY_SKILL_START};
    u32 i;
    u16 mask;

    for (i = 0; i < LEN(categories); i++) {
        if (cmdIndex == categories[i]) {
            attackIndex -= categoryBases[i];
        }
    }
    if (cmdIndex == CMD_ENEMY_ATTACK) {
        attackIndex = BattleGetSceneAttackIndex(attackIndex);
    }

    // The script may have replaced the initial living-opponent mask. Capture its choice when queuing the action.
    mask = g_BattleState.scriptTargetMask;
    g_BattleState.combatant[unitSlot].attackMask = mask;
    action.priority = g_BattleScriptActionPriority;
    action.unitSlot = unitSlot;
    action.cmdIndex = cmdIndex;
    action.attackIndex = attackIndex;
    action.targetMask = mask;
    BattleScheduleAction(&action);
}

static s32 BattleGetAttackMpCost(s32 attackId) {
    s32 mp = 0;

    if (attackId < 0xFFFF) {
        AttackData* data = BattleGetAttackData(attackId);
        if (data) {
            mp = data->mpCost;
        }
    }
    return mp;
}

static void BattleScriptCopySavemapByte(s32 isWrite, s32 index) {
    switch (isWrite) {
    case 0:
        g_BattleState.memoryBankValue = Savemap.memory_bank_1[index];
        return;
    case 1:
        Savemap.memory_bank_1[index] = g_BattleState.memoryBankValue;
        return;
    }
}
