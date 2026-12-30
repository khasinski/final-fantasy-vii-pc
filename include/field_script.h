#ifndef FIELD_SCRIPT_H
#define FIELD_SCRIPT_H

#define GET_PARAM_U8(offset) (*(FIELD_SCRIPT_BYTES + g_FieldScriptPC[g_CurrentEntity] + (offset)))
// Read into a signed or unsigned destination. Use braces around both statements.
#define GET_PARAM_16(value, offset)                                                                                    \
    value = GET_PARAM_U8(offset);                                                                                      \
    value |= (GET_PARAM_U8((offset) + 1) << 8)
#define PARAM_16(offset) (GET_PARAM_U8(offset) | (GET_PARAM_U8((offset) + 1) << 8))

#define PC_INC(x) (g_FieldScriptPC[g_CurrentEntity] += (x))
#define PC_DEC(x) (g_FieldScriptPC[g_CurrentEntity] -= (x))

// A script request packs the priority into the high three bits and the script ID into the low five.
#define GET_PRIORITY(x) (((x) >> 5) & 0x7)
#define GET_SCRIPTID(x) ((x) & 0x1F)

// A handler selects nibble 1 through 6, high then low in each of bytes 1 through 3.
// The selector comes from the handler. Its four-bit value comes from the script.
// Keep the six cases here. An inline helper with a default return changes the jump table.
#define READ_BANK_ID(dst, nibble)                                                                                      \
    switch (nibble) {                                                                                                  \
    case 1:                                                                                                            \
        (dst) = GET_PARAM_U8(1) >> 4;                                                                                  \
        break;                                                                                                         \
    case 2:                                                                                                            \
        (dst) = GET_PARAM_U8(1) & 0xF;                                                                                 \
        break;                                                                                                         \
    case 3:                                                                                                            \
        (dst) = GET_PARAM_U8(2) >> 4;                                                                                  \
        break;                                                                                                         \
    case 4:                                                                                                            \
        (dst) = GET_PARAM_U8(2) & 0xF;                                                                                 \
        break;                                                                                                         \
    case 5:                                                                                                            \
        (dst) = GET_PARAM_U8(3) >> 4;                                                                                  \
        break;                                                                                                         \
    case 6:                                                                                                            \
        (dst) = GET_PARAM_U8(3) & 0xF;                                                                                 \
        break;                                                                                                         \
    }

#endif
