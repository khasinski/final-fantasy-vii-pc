//! PSYQ=3.3 CC1=2.6.3

#include "reazer.h"

void MagicDrawBlast(void) {
    MagicMatraEffect* effect = CURRENT_EFFECT;

    g_MagicBlast.frameIndex = effect->frame; // to 17, one too far: g_MagicForward stands there and draws nothing
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 17) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
