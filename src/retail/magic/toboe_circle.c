//! PSYQ=3.3 CC1=2.6.3
#include "toboe.h"

extern SpriteRenderDesc g_MagicCircle;

// An orange circle flies off the target and gets darker.
void MagicDrawCircle(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicCircle.color.r = g_MagicCircle.color.g = g_MagicCircle.color.b = 0x80 - effect->frame * 10;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCircle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == 12) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
