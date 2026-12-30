//! PSYQ=3.3 CC1=2.6.3

#include "fist.h"

#define FLIGHT_FRAMES 6

// The second entry point: with both fists.
void MagicStartBoth(s32 targetMask, s32 caster) {
    g_MagicFlightTime = FLIGHT_FRAMES;
    g_MagicBothFists = 1;
    MagicLaunch(targetMask, caster);
}

void MagicStart(s32 targetMask, s32 caster) {
    g_MagicFlightTime = FLIGHT_FRAMES;
    MagicLaunch(targetMask, caster);
}
