//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// Reads the pads. The buttons of g_SubRepeatButtons repeat in every second frame while they are held.
void SubReadPads(void) {
    u32 raw;
    u16 held;
    s32 last;
    s32 pressed;
    u32 i;

    raw = InputReadPadsRaw();
    last = g_SubPadLast;
    held = raw;
    g_SubPadHeld = held;
    g_SubPad2Held = raw >> 16;
    g_SubPadLast = held;
    pressed = raw & ~last;
    g_SubPadPressed = pressed;
    last &= raw;
    for (i = 0; i < SUB_REPEAT_BUTTONS; i++) {
        if (g_SubRepeatButtons[i] & pressed) {
            g_SubRepeatTimers[i] = SUB_REPEAT_DELAY;
        }
        if (g_SubRepeatButtons[i] & last) {
            if (g_SubRepeatTimers[i] == 0) {
                pressed |= g_SubRepeatButtons[i];
                g_SubRepeatTimers[i] = 1;
            } else {
                g_SubRepeatTimers[i]--;
            }
        }
    }
    g_SubPadRepeated = pressed;

    held = g_SubPad2Held;
    last = g_SubPad2Last;
    pressed = held & ~last;
    g_SubPad2Last = held;
    g_SubPad2Pressed = pressed;
    g_SubPad2Repeated = 0;
}
