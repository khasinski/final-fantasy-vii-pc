//! PSYQ=3.3 CC1=2.6.3

#include "ball.h"

extern BattleSpriteDesc g_MagicBallGlow;

// The glow shrinks to nothing in forty frames. It brightens in the first twenty, then keeps its brightness.
void MagicDrawBallGlow(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    s32 time = effect->frame;
    s16 scale = -(time * 0x3000) / 40 + 0x3000;
    s32 frame = time;
    s32 depth;

    if (frame < 20) {
        g_MagicBallGlow.r = g_MagicBallGlow.g = g_MagicBallGlow.b = frame * 128 / 20;
    } else {
        frame -= 20;
        if (frame < 20) {
            g_MagicBallGlow.r = g_MagicBallGlow.g = g_MagicBallGlow.b = 128;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    depth = BattleSetBillboardMatrix(&effect->pos, scale, effect->depthBias)->t[2];
    if (depth > 0) {
#ifdef BALL_DARK
        BattleAddDrawModePrim(&g_CurrentDb->ot[depth >> 4], BLEND_ADD);
#endif
        g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicBallGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
