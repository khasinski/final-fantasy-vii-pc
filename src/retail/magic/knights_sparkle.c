//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern SpriteRenderDesc g_MagicSparkle;

// A sparkle that flies on at the same speed.
void MagicDrawSparkle(void) {
    KnightEffect* effect = CURRENT_EFFECT;

    MagicSetSpriteMatrix(&effect->pos, 0x1000, 0);
    g_MagicSparkle.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicSparkleFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->rot.vx;
        effect->pos.vy += effect->rot.vy;
        effect->pos.vz += effect->rot.vz;
    }
}
