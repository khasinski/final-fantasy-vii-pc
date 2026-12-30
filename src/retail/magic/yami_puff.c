//! PSYQ=3.3 CC1=2.6.3
#include "yami.h"

extern SpriteRenderDesc g_MagicPuff;
s32 g_MagicPuffFrameCount; // of its animation

void MagicDrawPuff(void) {
    MagicMissileEffect* effect = CURRENT_EFFECT;
    MATRIX* view = BattleSetBillboardMatrix(&effect->pos, 0x4000, 0);

    g_MagicPuff.frameIndex = effect->frame;
    if (view->t[2] > 0) {
        // Takes the content of the bucket for its address, a mistake of the original: the mode comes behind the prim
        // that was added last.
        BattleAddDrawModePrim(OT_LAST_PACKET(g_CurrentDb->ot[view->t[2] >> 4]), BLEND_ADD);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == g_MagicPuffFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
