//! PSYQ=3.3 CC1=2.6.3
#include "toboe.h"

extern SpriteAnim g_MagicStarFrames;
extern SpriteRenderDesc g_MagicStar;

// A star flies away from the target.
void MagicDrawStar(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicStar.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame == g_MagicStarFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
