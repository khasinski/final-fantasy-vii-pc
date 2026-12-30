//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];

extern SpriteRenderDesc g_MagicRisingPlume;

// Eight plumes of vapour, rising more and more slowly. Nothing starts this.
void MagicDrawRisingPlumes(void) {
    MagicIceEffect* effect = CURRENT_EFFECT;
    s32 i;
    s32 j;
    s32 value;

    g_MagicRisingPlume.frameIndex = effect->frame;
    i = effect->step;
    for (j = 0; j < 8; j++) {
        value = g_MagicPuffs[i].pos.pad; // the size
        BattleSetBillboardMatrix(&g_MagicPuffs[i].pos, value, -(value >> 3));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicRisingPlume, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            value = g_MagicPuffs[i].rise;
            g_MagicPuffs[i].pos.vy += value;
            g_MagicPuffs[i].rise = value - (value >> 4);
        }
        if (++i >= PUFF_COUNT) {
            i = 0;
        }
    }
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
