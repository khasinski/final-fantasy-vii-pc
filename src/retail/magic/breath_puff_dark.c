//! PSYQ=3.3 CC1=2.6.3

#include "breath.h"

// A puff that leaves the mouth of the caster.
void MagicDrawPuff(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    VECTOR scale; // prepared but never used
    MATRIX* view;

    scale.vx = effect->speed;
    scale.vy = scale.vz = 0x4000;
    view = BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicPuff.frameIndex = effect->shape;
    if (view->t[2] > 0) {
        // Takes the content of the bucket for its address, a mistake of the original.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >> 1 == g_MagicPuffAnimation.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
