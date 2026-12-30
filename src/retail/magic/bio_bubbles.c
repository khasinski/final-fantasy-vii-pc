//! PSYQ=3.3 CC1=2.6.3
// A part of bio.c, biora.c and bioga2.c.
#include "bio.h"

void MagicDrawBubbles(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;

    g_MagicBubbles.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBubbles, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= 6) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
