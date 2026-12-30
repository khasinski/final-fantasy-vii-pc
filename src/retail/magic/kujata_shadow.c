//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

void MagicUpdateRamp(void) {
    KujataEffect* slot = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (slot->frame == 0) {
            BattleScreenFlashIn(7);
        }
        if (slot->frame == 12) {
            BattleScreenFlashOut(10);
            slot->state = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// The shadow of the summon on the ground. MagicRenderStageToRect draws one more into the picture for the wave.
void MagicDrawSummonShadow(void) {
    KujataEffect* slot = CURRENT_EFFECT;

    CompMatrix(&g_MagicView, &g_MagicSummonShadowMat, g_MagicSummonShadowWork);
    SetRotMatrix(g_MagicSummonShadowWork);
    SetTransMatrix(g_MagicSummonShadowWork);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSummonShadowModel, g_CurrentDb->otShadow, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
        if (slot->frame >= 105) {
            slot->state = EFFECT_DONE;
        }
    }
}
