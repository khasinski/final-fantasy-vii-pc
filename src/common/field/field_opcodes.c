//! PSYQ=3.3 CC1=2.6.3 COMM=true

// Field script handlers, dispatched through g_FieldOpcodes in field_event.c.
// Each handler owns its PC. Offset 0 is the opcode, followed by its operands in little-endian order.
// During play, return 0 to keep running this entity and 1 to yield for the frame. Yielding without
// moving the PC retries the same opcode. FieldEventRunInit ignores the return value and stops at RET.

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"
#include <field/field_opcodes.h>
#include "field_script.h"

// The model of the entity whose script runs
#define THIS_MODEL_ID g_EntityToModel[g_CurrentEntity]
#define THIS_MODEL ENTITY_MODEL(g_CurrentEntity)

// The bit goes through two 16 bit variables; "mask |= 1 << charId" only matches in one of the three places.
#define ADD_PARTY_MEMBER(slot, charId)                                                                                 \
    FIELD_PARTY(slot) = charId;                                                                                        \
    if (charId != CHAR_EMPTY) {                                                                                        \
        u16 mask;                                                                                                      \
        u16 bit;                                                                                                       \
        bit = charId;                                                                                                  \
        mask = Savemap.phs_visibility_mask;                                                                            \
        bit = 1 << bit;                                                                                                \
        mask |= bit;                                                                                                   \
        Savemap.phs_visibility_mask = mask;                                                                            \
    }

#ifdef NO_EVENT_DEBUGGER
#define FieldEventDebugError(message)
#endif

// clang-format off
typedef enum {
    IF_EQ,
    IF_NOT_EQ,
    IF_GT,
    IF_LT,
    IF_GTE,
    IF_LTE,
    IF_AND,
    IF_XOR,
    IF_OR,
    IF_BIT,
    IF_NOT_BIT
} IfOps;
// clang-format on

// REQ skips a busy priority. REQSW waits for a free slot, even if a higher-priority script
// delays execution. REQEW waits for completion. An unclaimed REQEW result blocks immediate
// dispatch in all three modes.
enum { REQUEST_NO_WAIT = 1, REQUEST_WAIT_START, REQUEST_WAIT_END };

// Direction parameter of the turn opcodes, named as the debugger prints it. TURN_RIGHT makes the angle larger.
enum { TURN_RIGHT, TURN_LEFT, TURN_SHORTEST };

// These do not wait for the end of the animation. Each shares its function with one that does: ANIME1 (0xA3),
// ANIM!2 (0xBA), CANIM2 (0xBB) and CANM!2 (0xBC).
#define OPCODE_ANIME2 0xAE
#define OPCODE_ANIM_EX1 0xAF
#define OPCODE_CANIM1 0xB0
#define OPCODE_CANM_EX1 0xB1

// In the high byte of the keys of KEY!, KEYON and KEYOF: the keys as the player has set them, not the buttons
#define KEY_MAPPED 2

// All five save banks are indexed from memory_bank_1. The bank number here runs from 1 to 5,
// separate from the FieldBank selectors that encode the access width.
#define SAVE_BANK_SIZE LEN(Savemap.memory_bank_1)
#define SAVE_BANK_OFFSET(number) (((number) - 1) * SAVE_BANK_SIZE)
#define SAVE_BANKS_SIZE (5 * SAVE_BANK_SIZE)

#define COLOR_STP 0x8000

// Axes of SHAKE and channels of CHMST
enum { SHAKE_X = 1, SHAKE_Y = 2 };
enum { CHMST_MUSIC = 1, CHMST_SOUND = 2 };

// Kinds of LADER. On the flipped ones the keys are exchanged.
enum { LADDER_VERTICAL, LADDER_VERTICAL_FLIPPED, LADDER_HORIZONTAL, LADDER_HORIZONTAL_FLIPPED };

#define GET_CHAR_ENTITY(entityId, charId)                                                                              \
    if (charId == CHAR_EMPTY) {                                                                                        \
        entityId = NO_ENTITY;                                                                                          \
    } else {                                                                                                           \
        entityId = g_CharIdToEntity[charId];                                                                           \
    }

// SPCAL (0x0F) dispatches on byte 1. Its debug inventory commands walk the full 9-bit item ID space.
#define DEBUG_ITEM_ID_COUNT 512
enum {
    SPECIAL_ARROW = 0xF5,
    SPECIAL_GET_CHAR_NAME,
    SPECIAL_GET_MSG_SPEED,
    SPECIAL_SET_MSG_SPEED,
    SPECIAL_FILL_MATERIA,
    SPECIAL_FILL_ITEMS,
    SPECIAL_BATTLE_LOCK,
    SPECIAL_MOVIE_LOCK,
    SPECIAL_SET_CHAR_NAME,
    SPECIAL_RESET_GLOBALS,
    SPECIAL_CLEAR_ITEMS
};

#ifndef NO_EVENT_DEBUGGER
char g_FieldDebugWordLabel[8] = "Word:";
#endif
u8 g_RandomTable[256] = {
    177, 202, 238, 108, 90,  113, 46,  85,  214, 0,   204, 153, 144, 107, 125, 235, 79,  160, 7,   172, 223, 138,
    86,  158, 241, 154, 99,  117, 17,  145, 163, 184, 148, 115, 247, 84,  217, 110, 114, 192, 244, 128, 222, 185,
    187, 141, 102, 38,  208, 54,  225, 233, 112, 220, 205, 47,  74,  103, 93,  210, 96,  181, 157, 127, 69,  55,
    80,  68,  120, 4,   25,  44,  239, 253, 100, 129, 3,   218, 149, 76,  122, 11,  173, 31,  186, 221, 62,  249,
    215, 26,  41,  248, 24,  179, 32,  246, 209, 94,  52,  146, 123, 36,  67,  136, 151, 212, 15,  53,  170, 131,
    104, 39,  168, 213, 190, 250, 20,  49,  175, 16,  13,  216, 106, 206, 35,  97,  243, 61,  164, 8,   51,  227,
    169, 56,  230, 147, 29,  28,  240, 14,  135, 89,  101, 130, 188, 255, 254, 126, 143, 193, 30,  245, 203, 73,
    2,   50,  9,   196, 142, 198, 43,  64,  167, 23,  118, 59,  22,  42,  200, 251, 178, 88,  165, 21,  174, 37,
    207, 70,  199, 72,  180, 10,  63,  201, 6,   133, 81,  137, 98,  77,  18,  140, 234, 162, 152, 75,  121, 111,
    92,  71,  48,  27,  231, 197, 34,  156, 232, 150, 58,  228, 124, 224, 105, 161, 183, 5,   57,  116, 1,   159,
    189, 195, 132, 252, 119, 134, 19,  78,  191, 242, 83,  91,  237, 33,  139, 109, 194, 65,  182, 219, 60,  211,
    40,  236, 45,  226, 155, 166, 66,  82,  87,  95,  229, 171, 176, 12,
};

u8 g_WindowReplaceBank[NUM_WINDOWS][NUM_WINDOW_PARAMS];
#ifndef NO_EVENT_DEBUGGER
char g_DebugText[32];
char g_DebugMessageBuffer[288];
#endif
u16 g_SplitJoinOrigMoveSpeed[24]; // by model
u8 g_EntityForSplitJoin;
u8 g_FieldSavedScriptIds[MAX_ENTITIES][NUM_SCRIPT_PRIORITIES];
#ifndef NO_EVENT_DEBUGGER
u8 g_DebugActorTraced[MAX_ENTITIES];
#endif
s16 g_LockedMovieFrame;

// Keep these sections in one translation unit. PsyQ shares static helpers and emits functions in this order.
#include "field_event_debug.inc"
#include "field_banks.inc"

// Invalid instructions and frame delays

// A bad opcode yields without advancing the PC. See g_FieldOpcodes for the unused entries.
s32 OpcodeFuncBad(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugStringHex2(g_FieldCurrentOpcode, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugMessageBuffer, "???");
        DebugPrintOpcode(g_DebugMessageBuffer, 8);
        FieldDebugPageSetColor(DEBUG_PAGE_WORD, 0x7F, 0, 0);
    } else {
        FieldEventDebugError("Bad Event code!");
    }
    return 1;
}

// 0x5F  WAIT1 advances immediately and yields once.
s32 OpcodeFuncWait1(void) {
    PC_INC(1);
    return 1;
}

// 0x24  WAIT counts down on subsequent frames. A zero delay still yields once.
s32 OpcodeFuncWait(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("wait", 2);
    }

    if (g_FieldWaitCounter[g_CurrentEntity] == 0) {
        GET_PARAM_16(g_FieldWaitCounter[g_CurrentEntity], 1);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("wait_st=", g_FieldWaitCounter[g_CurrentEntity], 4);
        }
        if (g_FieldWaitCounter[g_CurrentEntity] == 0) {
            PC_INC(3);
            return 1;
        }
        return 1;
    }

    if (g_FieldWaitCounter[g_CurrentEntity] == 1) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("wait_end=", 1, 4);
        }
        g_FieldWaitCounter[g_CurrentEntity] = 0;
        PC_INC(3);
        return 0;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("wait=", g_FieldWaitCounter[g_CurrentEntity], 4);
    }

    g_FieldWaitCounter[g_CurrentEntity]--;
    return 1;
}

// Assignments and bit operations

s32 OpcodeFuncSet(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("set", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncSet2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("set2", 4);
    }
    FieldEventWriteMemoryS16(1, 2, FieldEventReadMemoryS16(2, 3));
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncLbyte(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lbyte", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncHbyte(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("hbyte", 4);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryS16(2, 3) >> 8);
    PC_INC(5);
    return 0;
}

s32 OpcodeFunc2byte(void) {
    s16 lhs;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("2byte", 5);
    }
    lhs = FieldEventReadMemoryU8(2, 4);
    FieldEventWriteMemoryS16(1, 3, lhs | (FieldEventReadMemoryU8(4, 5) << 8));
    PC_INC(6);
    return 0;
}

// Indexed bank access

// 0x9D SETX and 0x9E GETX fall through one case per bank to build a linear address.
// Original bug: both read the offset at byte 3 and the final operand at byte 5, one byte early.
// The base address doubles as the low byte of the offset and byte 6 goes unused.
s32 OpcodeFuncSetx(void) {
    s16 offset;
    u8 bank;
    u8 value;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("setx", 6);
    }
    bank = GET_PARAM_U8(1) >> 4;
    offset = GET_PARAM_U8(3) + FieldEventReadMemoryS16(2, 3);
    value = FieldEventReadMemoryU8(4, 5);
    switch (bank) {
    case BANK5_8:
        offset += SAVE_BANK_SIZE;
    case BANK4_8:
        offset += SAVE_BANK_SIZE;
    case BANK3_8:
        offset += SAVE_BANK_SIZE;
    case BANK2_8:
        offset += SAVE_BANK_SIZE;
    case BANK1_8:
        if (offset >= SAVE_BANKS_SIZE) {
            offset = SAVE_BANKS_SIZE - 1;
        }
        Savemap.memory_bank_1[offset] = value;
        break;
    case BANK_MAP_8:
        if (offset >= LEN(g_FieldMapVars)) {
            offset = LEN(g_FieldMapVars) - 1;
        }
        g_FieldMapVars[offset] = value;
        break;
    }
    PC_INC(7);
    return 0;
}

s32 OpcodeFuncGetx(void) {
    s16 offset;
    u8 bank;
    u8 value;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("getx", 6);
    }
    bank = GET_PARAM_U8(1) >> 4;
    offset = GET_PARAM_U8(3) + FieldEventReadMemoryS16(2, 3);
    // Any other bank leaves the value unset
    switch (bank) {
    case BANK5_8:
        offset += SAVE_BANK_SIZE;
    case BANK4_8:
        offset += SAVE_BANK_SIZE;
    case BANK3_8:
        offset += SAVE_BANK_SIZE;
    case BANK2_8:
        offset += SAVE_BANK_SIZE;
    case BANK1_8:
        if (offset >= SAVE_BANKS_SIZE) {
            offset = SAVE_BANKS_SIZE - 1;
        }
        value = Savemap.memory_bank_1[offset];
        break;
    case BANK_MAP_8:
        if (offset >= LEN(g_FieldMapVars)) {
            offset = LEN(g_FieldMapVars) - 1;
        }
        value = g_FieldMapVars[offset];
        break;
    }

    FieldEventWriteMemoryU8(4, 5, value);
    PC_INC(7);
    return 0;
}

// 0x9F SRCHX searches an inclusive range. It returns -1 or an index from the start of
// the entire save area for script variables (or from the map bank for BANK_MAP_8).
s32 OpcodeFuncSrchx(void) {
    s16 end;
    s16 start;
    u8 bank;
    u8 value;
    s16 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("srchx", 8);
    }
    bank = GET_PARAM_U8(1) >> 4;
    start = GET_PARAM_U8(4) + FieldEventReadMemoryS16(2, 5);
    end = GET_PARAM_U8(4) + FieldEventReadMemoryS16(3, 7);
    value = FieldEventReadMemoryU8(4, 9);
    switch (bank) {
    case BANK5_8:
        start += SAVE_BANK_SIZE;
        end += SAVE_BANK_SIZE;
    case BANK4_8:
        start += SAVE_BANK_SIZE;
        end += SAVE_BANK_SIZE;
    case BANK3_8:
        start += SAVE_BANK_SIZE;
        end += SAVE_BANK_SIZE;
    case BANK2_8:
        start += SAVE_BANK_SIZE;
        end += SAVE_BANK_SIZE;
    case BANK1_8:
        if (start >= SAVE_BANKS_SIZE) {
            start = SAVE_BANKS_SIZE - 1;
        }
        if (end >= SAVE_BANKS_SIZE) {
            end = SAVE_BANKS_SIZE - 1;
        }
        for (i = start; i <= end; i++) {
            if (Savemap.memory_bank_1[i] == value) {
                FieldEventWriteMemoryS16(6, 10, i);
                PC_INC(11);
                return 0;
            }
        }
        break;
    case BANK_MAP_8:
        if (start >= LEN(g_FieldMapVars)) {
            start = LEN(g_FieldMapVars) - 1;
        }
        if (end >= LEN(g_FieldMapVars)) {
            end = LEN(g_FieldMapVars) - 1;
        }
        for (i = start; i <= end; i++) {
            if (g_FieldMapVars[i] == value) {
                FieldEventWriteMemoryS16(6, 10, i);
                PC_INC(11);
                return 0;
            }
        }
        break;
    }
    FieldEventWriteMemoryS16(6, 10, -1);
    PC_INC(11);
    return 0;
}

s32 OpcodeFuncBiton(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("biton", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) | (1 << FieldEventReadMemoryU8(2, 3)));
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncBitof(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bitof", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) & ~(1 << FieldEventReadMemoryU8(2, 3)));
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncBitxr(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bitxr", 3);
    }
    FieldEventWriteMemoryU8(1, 2, FieldEventReadMemoryU8(1, 2) ^ (1 << FieldEventReadMemoryU8(2, 3)));
    PC_INC(4);
    return 0;
}

// Line triggers and collision

s32 OpcodeFuncLine(void) {
    s16 value;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("line", 8);
    }

    if (g_FieldLineCount >= LEN(g_FieldLines)) {
        FieldEventDebugError("many lineobj!");
        PC_INC(13);
        return 0;
    }

    g_EntityToLine[g_CurrentEntity] = g_FieldLineCount;
    GET_PARAM_16(value, 1);
    g_FieldLines[g_FieldLineCount].pos.x1 = value;
    GET_PARAM_16(value, 3);
    g_FieldLines[g_FieldLineCount].pos.y1 = value;
    GET_PARAM_16(value, 5);
    g_FieldLines[g_FieldLineCount].pos.z1 = value;
    GET_PARAM_16(value, 7);
    g_FieldLines[g_FieldLineCount].pos.x2 = value;
    GET_PARAM_16(value, 9);
    g_FieldLines[g_FieldLineCount].pos.y2 = value;
    GET_PARAM_16(value, 11);
    g_FieldLines[g_FieldLineCount].pos.z2 = value;
    g_FieldLines[g_FieldLineCount].isActive = 1;
    g_FieldLines[g_FieldLineCount].entityId = g_CurrentEntity;
    g_FieldLineCount++;
    PC_INC(13);
    return 0;
}

s32 OpcodeFuncSline(void) {
    u8 lineId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("sline", 8);
    }
    lineId = g_EntityToLine[g_CurrentEntity];
    g_FieldLines[lineId].pos.x1 = FieldEventReadMemoryS16(1, 4);
    g_FieldLines[lineId].pos.y1 = FieldEventReadMemoryS16(2, 6);
    g_FieldLines[lineId].pos.z1 = FieldEventReadMemoryS16(3, 8);
    g_FieldLines[lineId].pos.x2 = FieldEventReadMemoryS16(4, 10);
    g_FieldLines[lineId].pos.y2 = FieldEventReadMemoryS16(5, 12);
    g_FieldLines[lineId].pos.z2 = FieldEventReadMemoryS16(6, 14);
    PC_INC(16);
    return 0;
}

s32 OpcodeFuncLinon(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("linon", 1);
    }
    g_FieldLines[g_EntityToLine[g_CurrentEntity]].isActive = GET_PARAM_U8(1);
    if (GET_PARAM_U8(1) == 0) {
        g_FieldLines[g_EntityToLine[g_CurrentEntity]].touch = 0;
    }
    PC_INC(2);
    return 0;
}

// 0x2B  SLIP allows the player to slide along the wall defined by LINE when the operand is zero.
s32 OpcodeFuncSlip(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("slip", 1);
    }
    g_FieldLines[g_EntityToLine[g_CurrentEntity]].slipDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

// Conditional branches

static u32 IfCheck(void);

// On failure, count from the displacement itself (byte 5 or 7). Short displacements are unsigned.
// 0x14  IF compares two unsigned bytes.
s32 OpcodeFuncIf(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("if", 5);
    }
    if (IfCheck()) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if=true", 0, 0);
        }
        PC_INC(6);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if=false", 0, 0);
        }
        PC_INC(GET_PARAM_U8(5) + 5);
    }
    return 0;
}

// 0x15  LIF compares two unsigned bytes with a signed 16-bit branch displacement.
s32 OpcodeFuncLif(void) {
    s16 param;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lif", 6);
    }
    if (IfCheck()) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif=true", 0, 0);
        }
        PC_INC(7);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif=false", 0, 0);
        }
        GET_PARAM_16(param, 5);
        PC_INC(param + 5);
    }
    return 0;
}

// The comparison of all IF opcodes. IF2U compares as u16, but its bits are taken as in IF2. An unknown operator leaves
// the result unset.
#define CHECK_CONDITION(result, ope, a, b, cast)                                                                       \
    switch (ope) {                                                                                                     \
    case IF_EQ:                                                                                                        \
        result = (cast)(a) == (cast)(b);                                                                               \
        break;                                                                                                         \
    case IF_NOT_EQ:                                                                                                    \
        result = (cast)(a) != (cast)(b);                                                                               \
        break;                                                                                                         \
    case IF_GT:                                                                                                        \
        result = (cast)(a) > (cast)(b);                                                                                \
        break;                                                                                                         \
    case IF_LT:                                                                                                        \
        result = (cast)(a) < (cast)(b);                                                                                \
        break;                                                                                                         \
    case IF_GTE:                                                                                                       \
        result = (cast)(a) >= (cast)(b);                                                                               \
        break;                                                                                                         \
    case IF_LTE:                                                                                                       \
        result = (cast)(a) <= (cast)(b);                                                                               \
        break;                                                                                                         \
    case IF_AND:                                                                                                       \
        result = (a) & (b);                                                                                            \
        break;                                                                                                         \
    case IF_XOR:                                                                                                       \
        result = (a) ^ (b);                                                                                            \
        break;                                                                                                         \
    case IF_OR:                                                                                                        \
        result = (a) | (b);                                                                                            \
        break;                                                                                                         \
    case IF_BIT:                                                                                                       \
        result = (a) & (1 << (b));                                                                                     \
        break;                                                                                                         \
    case IF_NOT_BIT:                                                                                                   \
        result = (a) & (1 << (b));                                                                                     \
        result = result < 1;                                                                                           \
        break;                                                                                                         \
    default:                                                                                                           \
        if (g_DebugLevel & DEBUG_ANY) {                                                                                \
            FieldDebugPrintValue("ope err=", ope, 2);                                                                  \
        }                                                                                                              \
        break;                                                                                                         \
    }

static u32 IfCheck(void) {
    u8 ope;
    u8 result;

    ope = GET_PARAM_U8(4);
    CHECK_CONDITION(result, ope, FieldEventReadMemoryU8(1, 2), FieldEventReadMemoryU8(2, 3), u8);
    return result;
}

static u32 If2CheckSigned(void);

// 0x16  IF2 compares signed 16-bit operands.
s32 OpcodeFuncIf2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("if2", 7);
    }
    if (If2CheckSigned() != 0) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if2=true", 0, 0);
        }
        PC_INC(8);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if2=false", 0, 0);
        }
        PC_INC(GET_PARAM_U8(7) + 7);
    }
    return 0;
}

// 0x17  LIF2 compares signed 16-bit operands with a signed 16-bit displacement.
s32 OpcodeFuncLif2(void) {
    s16 param;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lif2", 8);
    }
    if (If2CheckSigned() != 0) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif2=true", 0, 0);
        }
        PC_INC(9);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif2=false", 0, 0);
        }
        GET_PARAM_16(param, 7);
        PC_INC(param + 7);
    }
    return 0;
}

// Original bug: both IF2 variants truncate bitwise results to u8, losing bits 8 through 15.
static u32 If2CheckSigned(void) {
    u8 ope;
    u8 result;

    ope = GET_PARAM_U8(6);
    CHECK_CONDITION(result, ope, FieldEventReadMemoryS16(1, 2), FieldEventReadMemoryS16(2, 4), s16);
    return result;
}

static u32 If2CheckUnsigned(void);

// 0x18  IF2U compares unsigned 16-bit operands.
s32 OpcodeFuncIf2u(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("if2", 7);
    }
    if (If2CheckUnsigned()) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if2=true", 0, 0);
        }
        PC_INC(8);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("if2=false", 0, 0);
        }
        PC_INC(GET_PARAM_U8(7) + 7);
    }
    return 0;
}

// 0x19  LIF2U compares unsigned 16-bit operands with a signed 16-bit displacement.
s32 OpcodeFuncLif2u(void) {
    s16 param;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lif2", 8);
    }
    if (If2CheckUnsigned() != 0) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif2=true", 0, 0);
        }
        PC_INC(9);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("lif2=false", 0, 0);
        }
        GET_PARAM_16(param, 7);
        PC_INC(param + 7);
    }
    return 0;
}

static u32 If2CheckUnsigned(void) {
    u8 ope;
    u8 result;

    ope = GET_PARAM_U8(6);
    CHECK_CONDITION(result, ope, FieldEventReadMemoryS16(1, 2), FieldEventReadMemoryS16(2, 4), u16);
    return result;
}

// Controller input

static s32 KeyCheck(u16 keys);

// 0x30  KEY! tests the buttons held on controller 1. None of the selected buttons means branch.
s32 OpcodeFuncKeyEx(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("key!", 3);
    }
    if (GET_PARAM_U8(2) & KEY_MAPPED) {
        return KeyCheck(g_FieldStatePtr->activeKeys);
    }
    return KeyCheck(g_FieldStatePtr->activeKeysRaw);
}

// 0x31  KEYON tests buttons pressed this frame.
s32 OpcodeFuncKeyon(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("keyon", 3);
    }
    if (GET_PARAM_U8(2) & KEY_MAPPED) {
        return KeyCheck(g_FieldStatePtr->pressedKeys);
    }
    return KeyCheck(g_FieldStatePtr->pressedKeysRaw);
}

// 0x32  KEYOF tests buttons released this frame.
s32 OpcodeFuncKeyof(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("keyof", 3);
    }
    if (GET_PARAM_U8(2) & KEY_MAPPED) {
        return KeyCheck(g_FieldStatePtr->releasedKeys);
    }
    return KeyCheck(g_FieldStatePtr->releasedKeysRaw);
}

static s32 KeyCheck(u16 keys) {
    u16 param;

    GET_PARAM_16(param, 1);
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("key now=", keys, 4);
        FieldDebugPrintValue("key chk=", param, 4);
    }
    if (keys & param) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("key=true", 0, 0);
        }
        PC_INC(4);
    } else {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("key=false", 0, 0);
        }
        PC_INC(GET_PARAM_U8(3) + 3);
    }
    return 0;
}

// Script requests and returns

static s32 FieldEventRequest(s16 type, u8 target, u8 priority, u8 scriptId);

// 0x01 to 0x03 select an entity, 0x04 to 0x06 a party member. Byte 2 packs priority and script ID.
s32 OpcodeFuncReq(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("req", 2);
    }
    return FieldEventRequest(REQUEST_NO_WAIT, GET_PARAM_U8(1), GET_PRIORITY(GET_PARAM_U8(2)),
                             GET_SCRIPTID(GET_PARAM_U8(2)));
}

s32 OpcodeFuncReqsw(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("reqsw", 2);
    }
    return FieldEventRequest(REQUEST_WAIT_START, GET_PARAM_U8(1), GET_PRIORITY(GET_PARAM_U8(2)),
                             GET_SCRIPTID(GET_PARAM_U8(2)));
}

s32 OpcodeFuncReqew(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("reqew", 2);
    }
    return FieldEventRequest(REQUEST_WAIT_END, GET_PARAM_U8(1), GET_PRIORITY(GET_PARAM_U8(2)),
                             GET_SCRIPTID(GET_PARAM_U8(2)));
}

s32 OpcodeFuncPreq(void) {
    u8 charId;
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("preq", 2);
    }
    charId = FIELD_PARTY(GET_PARAM_U8(1));
    GET_CHAR_ENTITY(entityId, charId);
    return FieldEventRequest(REQUEST_NO_WAIT, entityId, GET_PRIORITY(GET_PARAM_U8(2)), GET_SCRIPTID(GET_PARAM_U8(2)));
}

s32 OpcodeFuncPrqsw(void) {
    u8 charId;
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prqsw", 2);
    }
    charId = FIELD_PARTY(GET_PARAM_U8(1));
    GET_CHAR_ENTITY(entityId, charId);
    return FieldEventRequest(REQUEST_WAIT_START, entityId, GET_PRIORITY(GET_PARAM_U8(2)),
                             GET_SCRIPTID(GET_PARAM_U8(2)));
}

s32 OpcodeFuncPrqew(void) {
    u8 charId;
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prqew", 2);
    }
    charId = FIELD_PARTY(GET_PARAM_U8(1));
    GET_CHAR_ENTITY(entityId, charId);
    return FieldEventRequest(REQUEST_WAIT_END, entityId, GET_PRIORITY(GET_PARAM_U8(2)), GET_SCRIPTID(GET_PARAM_U8(2)));
}

static s32 FieldEventRequest(s16 type, u8 target, u8 priority, u8 scriptId) {
    s32 scriptOffset;
    s32 entityDataSize;
    s32 extrasHeaderSize;

    if (target == NO_ENTITY) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("rqew=no one", 0, 0);
        }
        PC_INC(3);
        return 0;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugStringCopy(g_DebugMessageBuffer, "rq=");
        FieldDebugStringConcat(g_DebugMessageBuffer, GET_ENTITY_NAME(target));
        FieldDebugStringConcat(g_DebugMessageBuffer, "/");
        FieldDebugPrintValue(g_DebugMessageBuffer, scriptId, 2);
    }

    switch (type) {
    case REQUEST_NO_WAIT:
    case REQUEST_WAIT_START:
        break;
    case REQUEST_WAIT_END:
        if (g_FieldScriptSyncWaitEntity[target][priority] == g_CurrentEntity) {
            switch (g_FieldScriptSyncState[target][priority]) {
            case SYNC_WAITING:
                if (g_DebugLevel & DEBUG_ANY) {
                    FieldDebugPrintValue("rqew=wait", 0, 0);
                }
                return 1;
            case SYNC_DONE:
                if (g_DebugLevel & DEBUG_ANY) {
                    FieldDebugPrintValue("rqew=end", 0, 0);
                }
                g_FieldScriptSyncState[target][priority] = SYNC_NONE;
                g_FieldScriptSyncWaitEntity[target][priority] = NO_ENTITY;
                PC_INC(3);
                return 0;
            }
        }
        break;
    }

    if (g_FieldScriptPriority[target] == priority) {
        switch (type) {
        case REQUEST_NO_WAIT:
            PC_INC(3);
            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("rq=skip", 0, 0);
            }
            return 0;
        case REQUEST_WAIT_START:
        case REQUEST_WAIT_END:
            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("rqw=busy", 0, 0);
            }
            return 1;
        }
        return 1;
    }
    if (g_FieldScriptPriority[target] < priority) {
        if (g_SavedFieldScriptPC[target][priority] != 0) {
            switch (type) {
            case REQUEST_NO_WAIT:
                PC_INC(3);
                if (g_DebugLevel & DEBUG_ANY) {
                    FieldDebugPrintValue("rq=skip", 0, 0);
                }
                return 0;
            case REQUEST_WAIT_START:
            case REQUEST_WAIT_END:
                if (g_DebugLevel & DEBUG_ANY) {
                    FieldDebugPrintValue("rqw=busy", 0, 0);
                }
                return 1;
            }
            return 1;
        }
        scriptOffset = scriptId * 2;
        entityDataSize = target * ENTITY_SCRIPTS_SIZE;
        extrasHeaderSize = (s16)(g_FieldScripts->numExtras * 4);

        // The names of the entities take 8 bytes each. As a product, here and below, the additions come in another
        // order.
        GET_FIELD_SCRIPT_OFFSET(g_SavedFieldScriptPC[target][priority], scriptOffset,
                                entityDataSize + (g_FieldScripts->numEntities << 3), extrasHeaderSize);

        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("rq=send", 0, 0);
        }

        switch (type) {
        case REQUEST_NO_WAIT:
        case REQUEST_WAIT_START:
            PC_INC(3);
            return 0;
        case REQUEST_WAIT_END:
            g_FieldScriptSyncWaitEntity[target][priority] = g_CurrentEntity;
            g_FieldScriptSyncState[target][priority] = SYNC_WAITING;
            return 1;
        }
        return 1;
    }
    if (g_FieldScriptSyncState[target][priority] == SYNC_NONE) {
        s32 scriptOffset;
        s32 entityDataSize;
        s32 extrasHeaderSize;

        g_FieldSavedScriptIds[target][priority] = scriptId;
        g_SavedFieldScriptPC[target][g_FieldScriptPriority[target]] = g_FieldScriptPC[target];

        extrasHeaderSize = (s16)(g_FieldScripts->numExtras * 4);
        scriptOffset = scriptId * 2;
        entityDataSize = target * ENTITY_SCRIPTS_SIZE;

        GET_FIELD_SCRIPT_OFFSET(g_FieldScriptPC[target], scriptOffset,
                                entityDataSize + (g_FieldScripts->numEntities << 3), extrasHeaderSize);

        g_FieldScriptPriority[target] = priority;

        if (g_EntityToModel[target] != NO_MODEL) {
            ENTITY_MODEL(target).scriptedMoveMode = SMODE_NONE;
        }
        g_FieldWaitCounter[target] = 0;

        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("rq=send", 0, 0);
        }

        switch (type) {
        case REQUEST_NO_WAIT:
        case REQUEST_WAIT_START:
            PC_INC(3);
            return 0;
        case REQUEST_WAIT_END:
            g_FieldScriptSyncWaitEntity[target][priority] = g_CurrentEntity;
            g_FieldScriptSyncState[target][priority] = SYNC_WAITING;
            return 1;
        }
        return 1;
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("rqw=busy*", 0, 0);
    }
    return 1;
}

s32 OpcodeFuncRet(void) {
    u16* fieldScriptPC;
    u16 (*savedPC)[NUM_SCRIPT_PRIORITIES];
    u16* savedRow;
    u16 scriptPc;
    u32 entity;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ret", 0);
    }
    if (g_FieldScriptPriority[g_CurrentEntity] >= LOWEST_PRIORITY) {
        return 1;
    }

    if (g_FieldScriptSyncState[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] == SYNC_WAITING) {
        g_FieldScriptSyncState[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] = SYNC_DONE;
    }

    g_FieldScriptPriority[g_CurrentEntity]++;

    entity = g_CurrentEntity;
    savedPC = g_SavedFieldScriptPC;
    fieldScriptPC = g_FieldScriptPC;

    savedRow = savedPC[entity];
    scriptPc = savedRow[g_FieldScriptPriority[entity]];
    fieldScriptPC[entity] = scriptPc;

    while (scriptPc == 0 && g_FieldScriptPriority[entity] < LOWEST_PRIORITY) {
        u16* activePcSlot;
        u16* loopSavedRow;
        u16 nextPc;

        g_FieldScriptPriority[g_CurrentEntity]++;
        entity = g_CurrentEntity;

        // The addresses spelled out: as indexes the operands of the two additions change places
        activePcSlot = (u16*)((entity * sizeof(*fieldScriptPC)) + (uintptr_t)fieldScriptPC);
        loopSavedRow = (u16*)((entity * sizeof(*savedPC)) + (uintptr_t)savedPC);
        nextPc = loopSavedRow[g_FieldScriptPriority[entity]];

        *activePcSlot = nextPc;
        scriptPc = nextPc;
    }

    g_SavedFieldScriptPC[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] = 0;
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("ret=", g_FieldScriptPriority[g_CurrentEntity], 2);
    }
    return 0;
}

// Ends the running scripts up to a priority and starts another script there. Bug: the loop stops one priority early, so
// an entity that waits with REQEW for the script at priority - 1 is not released.
s32 OpcodeFuncRetto(void) {
    s16 scriptId;
    u8 priority;
    s32 extrasHeaderSize;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("retto", 1);
    }

    priority = GET_PRIORITY(GET_PARAM_U8(1));
    scriptId = GET_SCRIPTID(GET_PARAM_U8(1));

    while (g_FieldScriptPriority[g_CurrentEntity] < (priority - 1) &&
           g_FieldScriptPriority[g_CurrentEntity] < LOWEST_PRIORITY) {
        if (g_FieldScriptSyncState[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] == SYNC_WAITING) {
            g_FieldScriptSyncState[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] = SYNC_DONE;
        }
        g_FieldScriptPriority[g_CurrentEntity]++;
        g_SavedFieldScriptPC[g_CurrentEntity][g_FieldScriptPriority[g_CurrentEntity]] = 0;
    }
    g_FieldSavedScriptIds[g_CurrentEntity][priority] = scriptId;
    extrasHeaderSize = (s16)(g_FieldScripts->numExtras * 4);

    GET_FIELD_SCRIPT_OFFSET(g_FieldScriptPC[g_CurrentEntity], scriptId * 2,
                            (g_FieldScripts->numEntities * ENTITY_NAME_SIZE) + (g_CurrentEntity * ENTITY_SCRIPTS_SIZE),
                            extrasHeaderSize);

    g_FieldScriptPriority[g_CurrentEntity] = priority;
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("ret=", g_FieldScriptPriority[g_CurrentEntity], 2);
    }
    return 0;
}

// Relative jumps

// BACK and LBACK count from the opcode and yield. SKIP and LSKIP count from byte 1 and continue.
s32 OpcodeFuncBack(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("back", 1);
    }
    PC_DEC(GET_PARAM_U8(1));
    return 1;
}

s32 OpcodeFuncLback(void) {
    u16 param;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lback", 2);
    }
    GET_PARAM_16(param, 1);
    PC_DEC(param);
    return 1;
}

s32 OpcodeFuncSkip(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("skip", 1);
    }
    PC_INC(GET_PARAM_U8(1) + 1);
    return 0;
}

s32 OpcodeFuncLskip(void) {
    u16 param;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lskip", 2);
    }
    GET_PARAM_16(param, 1);
    PC_INC(param + 1);
    return 0;
}

#include "field_transitions_audio.inc"
#include "field_actor_commands.inc"
#include "field_windows.inc"
#include "field_arithmetic.inc"
#include "field_background.inc"
#include "field_party.inc"
#include "field_screen.inc"
#include "field_inventory_menu.inc"
