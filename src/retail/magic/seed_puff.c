//! PSYQ=3.3 CC1=2.6.3
#include "seed.h"

extern SpriteRenderDesc g_MagicPuff;
s32 g_MagicPuffFrameCount; // of its animation

// A puff at the target, moved by `depth` along the view (negative: nearer). mgbeam.h has the depth at the same offset.
void MagicDrawPuff(void) {
    MagicSeedEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, effect->depth);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= g_MagicPuffFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
