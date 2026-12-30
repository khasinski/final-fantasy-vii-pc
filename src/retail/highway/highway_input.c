//! PSYQ=3.3 COMM=true

#include "highway_private.h"

s32 g_HighwayInputDisabled;
s32 g_HighwayPadKeys;
s32 g_HighwayPadDir;
s32 g_HighwayPadAction;
s32 g_HighwayPadReset;

void HighwayInputReset(void) {
    g_HighwayPadReset = 0;
    g_HighwayPadDir = 0;
    g_HighwayPadAction = HIGHWAY_PAD_NONE;
    g_HighwayInputDisabled = 0;
}

static inline s32 HighwayReadPad(void) {
    if (!g_HighwayInputDisabled) {
        g_HighwayPadKeys = RIDE_READ_PADS();
        return 0;
    }
    g_HighwayPadKeys = 0;
    return 0;
}

void HighwayInputUpdate(void) {
    // Only the size of the stack frame shows these 16 bytes. A local of HighwayReadPad would fill them too. The helper
    // with a single return gives neither the bytes nor the code.
    VECTOR unused;

    if (!HighwayReadPad()) {
        g_HighwayPadDir = 0;
        g_HighwayPadAction = HIGHWAY_PAD_NONE;
        RIDE_SET_PAD_DIR(g_HighwayPadDir, g_HighwayPadKeys);
        if (g_HighwayPadKeys & PAD_SQUARE) {
            g_HighwayPadAction = HIGHWAY_PAD_ATTACK_LEFT;
        }
        if (g_HighwayPadKeys & PAD_CIRCLE) {
            g_HighwayPadAction = HIGHWAY_PAD_ATTACK_RIGHT;
        }
    }
}
