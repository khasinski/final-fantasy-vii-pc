//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

extern SpriteRenderDesc g_MagicSparkle;

// One of the sparks that the falling ball leaves behind.
void MagicDrawSparkle(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;

    MagicSetSpriteMatrix(&effect->pos, effect->scale, 0);
    g_MagicSparkle.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicSparkleFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
