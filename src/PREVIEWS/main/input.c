//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include <game.h>
#include "main/main_private.h"
#include "main/cd.h"
#include "main/sysmenu.h"
#include <libetc.h>
#include "main/main_calls.h"
#include <host/pad.h>

typedef struct PadRepeatState {
    s16 enabled[2];
    s16 counter[2];
} PadRepeatState;

/*
Receive buffer data format for 16 button pad:
Offset: Contents:
0       Received result, 0x00: Success, 0xFF: Failure
1       Upper 4 bits: 4 (terminal type)
        Lower 4 bits: Number of received bytes/2 (always 1 for 16 button pad)
2,3     Key status bits, 1: Release, 0: Push

Max possible number of received bytes is 32 (when offset 1, lower 4 bits = 0) so Psy-Q recommends allocating 34 bytes.

Macros inspired by CTRLLER.H from SDK samples.
*/
#define GOOD_DATA(x) ((x)[0] != 0xFF)
#define GOOD_FORMAT(x) ((x)[1] == 0x41)
#define GET_KEYS(x) (~((x)[3] | ((x)[2] << 8)))

PadRepeatState s_PadRepeatState = {{0}, {0}};
PadRepeatState s_PadBattleRepeatState = {{0}, {0}};
u8 s_PadsInitialized = 0;
u8 s_TutorialMessageVisible = 0;
s16 s_TutorialMessageX = 0;
s16 s_TutorialMessageY = 0;

static u32 s_TutorialDelay;
static s32 s_TutorialTimer; // unused in the original
static u8* s_Tutorial;
static u8 s_PadBuffers[2][34];

void InputInit(void) {
    if (!s_PadsInitialized) {
        s_PadsInitialized = 1;
        StartPAD();
        InitPAD(s_PadBuffers[0], 4, s_PadBuffers[1], 4);
    }
    g_TutorialActive = 0;
}

// Tutorial script commands.
enum {
    TUTORIAL_DELAY = 0, // u16 frames
    TUTORIAL_UP = 2,
    TUTORIAL_DOWN,
    TUTORIAL_LEFT,
    TUTORIAL_RIGHT,
    TUTORIAL_TRIANGLE,
    TUTORIAL_CROSS,
    TUTORIAL_SQUARE,
    TUTORIAL_CIRCLE,
    TUTORIAL_R1,
    TUTORIAL_R2,
    TUTORIAL_L1,
    TUTORIAL_L2,
    TUTORIAL_MESSAGE = 16, // text
    TUTORIAL_END,
    TUTORIAL_MESSAGE_POS, // s16 x, s16 y
};

#define TUTORIAL_KEY_DELAY 20 // frames

void TutorialInit(u8* tutorial) {
    s_Tutorial = tutorial;
    s_TutorialDelay = TUTORIAL_KEY_DELAY;
}

// Returns key states as read directly from pad 0.
// Tutorial override and player-configured remapping are ignored.
u16 InputReadPad0Raw(void) {
    u16 input;

    if (GOOD_DATA(s_PadBuffers[0]) && GOOD_FORMAT(s_PadBuffers[0])) {
        input = GET_KEYS(s_PadBuffers[0]);
    } else {
        input = 0;
    }
    return input | HostPadScript();
}

// Opens the message window and returns the script position after the text.
static u8* TutorialShowMessage(u8* txt) {
    s32 i, c;

    s_TutorialMessageVisible = 1;
    SysMenuSetPosAddWindow(1, s_TutorialMessageX, s_TutorialMessageY);
    SysMenuRequestAddWindow(txt, TEXT_WHITE);

    for (i = 0; i < 256; i++) {
        c = *txt;
        if (c < TEXT_END) {
            if (c < TEXT_FONT_PAGE1) {
                txt++;
            } else {
                txt += 2;
            }
        } else {
            txt++;
        }
        if (*txt == TEXT_END) {
            txt++;
            break;
        }
    }
    return txt;
}

static void TutorialUpdateMessageState(void) {
    if (!SysMenuIsWindowActive()) {
        s_TutorialMessageVisible = 0;
    }
}

static u16 TutorialDoNextEvent(void) {
    u16 key = 0;

    if (s_TutorialMessageVisible) {
        TutorialUpdateMessageState();
    } else {
        switch (*s_Tutorial++) {
        case TUTORIAL_DELAY:
            s_TutorialDelay = *s_Tutorial++;
            s_TutorialDelay += *s_Tutorial << 8;
            s_Tutorial++;
            break;
        case TUTORIAL_UP:
            key = PAD_UP;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_DOWN:
            key = PAD_DOWN;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_LEFT:
            key = PAD_LEFT;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_RIGHT:
            key = PAD_RIGHT;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_SQUARE:
            key = PAD_SQUARE;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_CIRCLE:
            key = PAD_CIRCLE;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_TRIANGLE:
            key = PAD_TRIANGLE;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_CROSS:
            key = PAD_CROSS;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_R1:
            key = PAD_R1;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_R2:
            key = PAD_R2;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_L1:
            key = PAD_L1;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_L2:
            key = PAD_L2;
            s_TutorialDelay = TUTORIAL_KEY_DELAY;
            break;
        case TUTORIAL_MESSAGE:
            s_Tutorial = TutorialShowMessage(s_Tutorial);
            s_TutorialDelay = 80;
            break;
        case TUTORIAL_MESSAGE_POS:
            s_TutorialMessageX = *s_Tutorial++;
            s_TutorialMessageX += *s_Tutorial << 8;
            s_Tutorial++;
            s_TutorialMessageY = *s_Tutorial++;
            s_TutorialMessageY += *s_Tutorial << 8;
            s_Tutorial++;
            s_TutorialDelay = 60;
            break;
        case TUTORIAL_END:
            SysMenuSetPosAddWindow(0, 0, 0);
            g_TutorialActive = 0;
            s_TutorialDelay = 0;
            break;
        }
    }
    return key;
}

static u16 TutorialFrameUpdate(void) {
    u16 input = 0;

    if (s_TutorialDelay != 0) {
        s_TutorialDelay -= 1;
    } else if ((SysMenuGetMenuListState() == MENU_LIST_CLOSED || SysMenuGetMenuListState() == MENU_LIST_OPEN) &&
               SystemCdromReadChain() == CDOP_IDLE) {
        input = TutorialDoNextEvent();
    }
    return input;
}

// Returns key states directly from both pads.
// If tutorial is active, its synthetic key state replaces pad 0.
u32 InputReadPadsRaw(void) {
    u16 inputA, inputB;

    if (!g_TutorialActive) {
        if (GOOD_DATA(s_PadBuffers[0]) && GOOD_FORMAT(s_PadBuffers[0])) {
            inputA = GET_KEYS(s_PadBuffers[0]);
        } else {
            inputA = 0;
        }
        inputA |= HostPadScript();
    } else {
        inputA = TutorialFrameUpdate();
    }

    if (GOOD_DATA(s_PadBuffers[1]) && GOOD_FORMAT(s_PadBuffers[1])) {
        inputB = GET_KEYS(s_PadBuffers[1]);
    } else {
        inputB = 0;
    }

    return inputA | (inputB << 16);
}

// Same as InputReadPadsRaw, but player configured remapping is applied to pad 0.
u32 InputReadPads(void) {
    u32 inputs, inputA, inputB;
    s32 i;

    inputs = InputReadPadsRaw();
    inputB = inputs & 0xFFFF0000;
    if (CONFIG_CONTROLLER(Savemap.config) && !g_TutorialActive) {
        inputA = 0;
        for (i = 0; i < 16; i++) {
            if (inputs & (1 << i)) {
                inputA |= (1 << Savemap.button_config[i]);
            }
        }
    } else {
        inputA = inputs & 0xFFFF;
    }
    return inputA | inputB;
}

// Called by battle to update key states at 15 fps.
// Uses states previously read from pads by InputUpdateKeyStates.
void InputUpdateBattleKeyStates(void) {
    g_Pad1BattleKeys = g_Pad1Keys;
    g_Pad0BattleKeys = g_Pad0Keys;

    g_Pad0BattleKeysPressed = g_Pad0BattleKeys ^ g_Pad0BattleKeysPrev;
    g_Pad0BattleKeysPressed &= g_Pad0BattleKeys;

    // State machine for repeating keys.
    // First repeat is triggered 10 frames (~667 ms) after key press, then every 2 frames (~133 ms) after that.
    // g_Pad0BattleKeysRepeat is not cleared per call so if a release immediately follows a repeat, that repeat state
    // can survive through the next call to this function.
    if (g_Pad0BattleKeys != g_Pad0BattleKeysPrev) {
        s_PadBattleRepeatState.enabled[0] = 0;
        s_PadBattleRepeatState.counter[0] = 0;
    } else if (s_PadBattleRepeatState.enabled[0]) {
        if (s_PadBattleRepeatState.counter[0] == 1) {
            g_Pad0BattleKeysRepeat = g_Pad0BattleKeys;
            s_PadBattleRepeatState.counter[0] = 0;
        } else {
            s_PadBattleRepeatState.counter[0]++;
            g_Pad0BattleKeysRepeat = 0;
        }
    } else {
        if (s_PadBattleRepeatState.counter[0] == 7) {
            s_PadBattleRepeatState.enabled[0] = 1;
            s_PadBattleRepeatState.counter[0] = 0;
        } else {
            s_PadBattleRepeatState.counter[0]++;
        }
        g_Pad0BattleKeysRepeat = 0;
    }

    g_Pad1BattleKeysPressed = g_Pad1BattleKeys ^ g_Pad1BattleKeysPrev;
    g_Pad1BattleKeysPressed &= g_Pad1BattleKeys;
    if (g_Pad1BattleKeys != g_Pad1BattleKeysPrev) {
        s_PadBattleRepeatState.enabled[1] = 0;
        s_PadBattleRepeatState.counter[1] = 0;
    } else if (s_PadBattleRepeatState.enabled[1]) {
        if (s_PadBattleRepeatState.counter[1] == 1) {
            g_Pad1BattleKeysRepeat = g_Pad1BattleKeys;
            s_PadBattleRepeatState.counter[1] = 0;
        } else {
            s_PadBattleRepeatState.counter[1]++;
            g_Pad1BattleKeysRepeat = 0;
        }
    } else {
        if (s_PadBattleRepeatState.counter[1] == 7) {
            s_PadBattleRepeatState.enabled[1] = 1;
            s_PadBattleRepeatState.counter[1] = 0;
        } else {
            s_PadBattleRepeatState.counter[1]++;
        }
        g_Pad1BattleKeysRepeat = 0;
    }
    g_Pad0BattleKeysRepeat |= g_Pad0BattleKeysPressed;
    g_Pad1BattleKeysRepeat |= g_Pad1BattleKeysPressed;
    g_Pad0BattleKeysPrev = g_Pad0BattleKeys;
    g_Pad1BattleKeysPrev = g_Pad1BattleKeys;
}

// The main key state update function. Called normally at each v-sync.
// Reads key states from pads, applies remapping (if tutorial is inactive), and updates state globals.
void InputUpdateKeyStates(void) {
    s32 i;
    u32 inputs;

    inputs = InputReadPadsRaw();
    g_Pad1Keys = inputs >> 16;
    if (CONFIG_CONTROLLER(Savemap.config) && !g_TutorialActive) {
        g_Pad0Keys = 0;
        for (i = 0; i < 16; i++) {
            if (inputs & (1 << i)) {
                g_Pad0Keys |= 1 << Savemap.button_config[i];
            }
        }
    } else {
        g_Pad0Keys = inputs;
    }

    g_Pad0KeysRepeat = 0;
    g_Pad0KeysPressed = g_Pad0Keys ^ g_Pad0KeysPrev;
    g_Pad0KeysPressed &= g_Pad0Keys;

    // State machine for repeating keys.
    // First repeat is triggered 20 frames (~330 ms) after key press, then every 4 frames (~67 ms) after that.
    // State machine works on the entire key state so pressing or releasing any key will reset repeat state for all
    // keys.
    if (g_Pad0Keys != g_Pad0KeysPrev) {
        s_PadRepeatState.counter[0] = 0;
        s_PadRepeatState.enabled[0] = 0;
    } else if (s_PadRepeatState.enabled[0]) {
        if (s_PadRepeatState.counter[0] == 3) {
            g_Pad0KeysRepeat = g_Pad0Keys;
            s_PadRepeatState.counter[0] = 0;
        } else {
            s_PadRepeatState.counter[0]++;
        }
    } else {
        if (s_PadRepeatState.counter[0] == 15) {
            s_PadRepeatState.enabled[0] = 1;
            s_PadRepeatState.counter[0] = 0;
        } else {
            s_PadRepeatState.counter[0]++;
        }
    }

    g_Pad1KeysPressed = g_Pad1Keys ^ g_Pad1KeysPrev;
    g_Pad1KeysPressed &= g_Pad1Keys;
    // BUG: g_Pad1KeysRepeat is not cleared when the keys change, so the last repeat can stay for one more call
    if (g_Pad1Keys != g_Pad1KeysPrev) {
        s_PadRepeatState.enabled[1] = 0;
        s_PadRepeatState.counter[1] = 0;
    } else if (s_PadRepeatState.enabled[1]) {
        if (s_PadRepeatState.counter[1] == 3) {
            g_Pad1KeysRepeat = g_Pad1Keys;
            s_PadRepeatState.counter[1] = 0;
        } else {
            s_PadRepeatState.counter[1]++;
            g_Pad1KeysRepeat = 0;
        }
    } else {
        if (s_PadRepeatState.counter[1] == 15) {
            s_PadRepeatState.enabled[1] = 1;
            s_PadRepeatState.counter[1] = 0;
        } else {
            s_PadRepeatState.counter[1]++;
        }
        g_Pad1KeysRepeat = 0;
    }

    // Pressed keys are added to repeat globals so they can be used to detect both new key presses and repeats.
    g_Pad0KeysRepeat |= g_Pad0KeysPressed;
    g_Pad1KeysRepeat |= g_Pad1KeysPressed;
    g_Pad0KeysPrev = g_Pad0Keys;
    g_Pad1KeysPrev = g_Pad1Keys;
}
