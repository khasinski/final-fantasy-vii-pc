//! PSYQ=3.3 CC1=2.6.3
#include "jet.h"

extern MagicJetEffect g_BattleDetachedSlots[];

void MagicDrawSplash(void) {
    MagicJetEffect* effect = CURRENT_DETACHED;
    MATRIX* view;
    u8 level;

    view = BattleSetBillboardMatrix(&effect->pos, effect->picture == 0 ? 0x1800 : 0x2000, 0);
    g_MagicSplash.frameIndex = effect->frame;
    level = 0x60;
    // never: there are two pictures
    if (effect->picture == 4) {
        level = 0x40;
    }
    g_MagicSplash.color.r = g_MagicSplash.color.g = g_MagicSplash.color.b = level;
    g_MagicSplash.frames = g_MagicSplashFrames[effect->picture];
    if (view->t[2] > 0) {
        // The author passes what the entry holds, not its address: the mode comes behind the prim added last.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSplash, g_CurrentDb->ot, 12, g_BattlePrim);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicSplashFrames[effect->picture]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
