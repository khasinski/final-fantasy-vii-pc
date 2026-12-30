//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

extern ModelRenderDesc g_MagicRainbowRing;

// The rainbow ring comes up, stays and fades away, five frames each, and grows by a third all the while.
void MagicDrawRainbowRing(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < 5) {
        g_MagicRainbowRing.color = -(frame * 0x1000) / 5 + 0x1000;
    } else if ((frame -= 5) < 5) {
        g_MagicRainbowRing.color = 0;
    } else if ((frame -= 5) < 5) {
        g_MagicRainbowRing.color = frame * 0x1000 / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&effect->pos, effect->frame * 768 / 15 + 2048, -1000);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRainbowRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
