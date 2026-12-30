//! PSYQ=3.3 CC1=2.6.3
#include "timedmg.h"

#define DEPTH 1500
#define AMPLITUDE 0x200

// The screen around the target sinks in, holds, comes back rippling and calms down.
void MagicUpdateRipple(void) {
    TimeDmgEffect* effect = CURRENT_EFFECT;
    s32 step = effect->frame;
    s32 frame = step;
    s32 depth;
    s32 phase;
    s32 amp;

    if (step < 10) {
        depth = step * (DEPTH / 10);
        phase = 0;
        amp = 0;
    } else if ((step -= 10) < 5) {
        depth = DEPTH;
        phase = 0;
        amp = 0;
    } else if ((step -= 5) < 5) {
        depth = -(step * DEPTH) / 5 + DEPTH;
        phase = -frame * 0x200;
        amp = step * AMPLITUDE / 5;
    } else if ((step -= 5) < 15) {
        depth = 0;
        phase = -frame * 0x200;
        amp = AMPLITUDE;
    } else if ((step -= 15) < 10) {
        depth = 0;
        phase = -frame * 0x200;
        amp = -(step * AMPLITUDE) / 10 + AMPLITUDE;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicUpdateRippleGrid(depth, phase, amp);
    MagicDrawRippleMesh(g_MagicScreenPos.vx, g_MagicScreenPos.vy);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
