//! PSYQ=3.3 CC1=2.6.3

#include "breath.h"

// A cloud around the target. The first kind darkens what is behind it. The second has pictures of half the size
// and is drawn at a larger scale.
void MagicDrawCloud(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MATRIX* view = BattleSetBillboardMatrix(&effect->pos, effect->shape == 0 ? 0x2000 : 0x3000, 0);

    g_MagicCloud.frameIndex = effect->frame;
    g_MagicCloud.color.r = g_MagicCloud.color.g = g_MagicCloud.color.b = effect->shape == 4 ? 0x40 : 0x60;
    g_MagicCloud.frames = g_MagicCloudAnimations[effect->shape];
    if (effect->shape == 0 && view->t[2] > 0) {
        // Takes the content of the bucket for its address, a mistake of the original.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCloud, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCloud, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicCloudAnimations[effect->shape]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
