//! PSYQ=3.3 CC1=2.6.3
#include "kama.h"

s32 g_MagicPuffFrameCount; // of its animation
extern SpriteRenderDesc g_MagicPuff;

// A puff that rises until its animation ends.
void MagicDrawPuff(void) {
    MagicSickleEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1600, 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 50;
        if (++effect->frame >= g_MagicPuffFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
