//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];

SpriteRenderDesc g_MagicDust;

// Twenty puffs of dust, blown apart. Nothing starts this.
void MagicDrawDust(void) {
    MagicIceEffect* effect = CURRENT_EFFECT;
    s32 i;
    s32 j;

    g_MagicDust.frameIndex = effect->frame >> 1;
    i = effect->step;
    for (j = 0; j < 20; j++) {
        BattleSetBillboardMatrix(&g_MagicPuffs[i].pos, g_MagicPuffs[i].pos.pad, -(g_MagicPuffs[i].pos.pad >> 4));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            g_MagicPuffs[i].pos.vx += g_MagicPuffs[i].velocity[0];
            g_MagicPuffs[i].pos.vy += g_MagicPuffs[i].velocity[1];
            g_MagicPuffs[i].pos.vz += g_MagicPuffs[i].velocity[2];
            g_MagicPuffs[i].velocity[0] += g_MagicPuffs[i].velocity[0] >> 3;
            g_MagicPuffs[i].velocity[1] -= g_MagicPuffs[i].velocity[1] >> 4;
            g_MagicPuffs[i].velocity[2] += g_MagicPuffs[i].velocity[2] >> 3;
        }
        if (++i >= PUFF_COUNT) {
            i = 0;
        }
    }
    if (effect->frame >= 13) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
