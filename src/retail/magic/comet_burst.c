//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"

#ifndef BURST_SCALE
#define BURST_SCALE 0x2800
#endif

SpriteRenderDesc g_MagicBurst;
s32 g_MagicBurstFrameCount;

// One of the explosions around the place where a comet has struck. mrain has this code, too, but never starts it.
void MagicDrawBurst(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;

    g_MagicBurst.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, BURST_SCALE, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicBurstFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
