//! PSYQ=3.3 CC1=2.6.3
#include "osen.h"

extern SpriteRenderDesc g_MagicImpact;
s32 g_MagicImpactFrameCount; // of its animation

void MagicDrawImpact(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MATRIX* view = BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);

    if (view->t[2] > 0) {
        // The author passes what the entry holds, not its address: the mode comes behind the prim added last.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        g_MagicImpact.frameIndex = effect->frame;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicImpact, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicImpactFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
