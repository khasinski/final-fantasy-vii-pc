//! PSYQ=3.3 CC1=2.6.3
#include "mizufuki.h"

extern SpriteRenderDesc g_MagicSplash;
extern SpriteAnim* g_MagicSplashAnims[2];

void MagicDrawSplash(void) {
    MagicWaterEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x3000, 0);
    g_MagicSplash.frameIndex = effect->frame;
    g_MagicSplash.frames = g_MagicSplashAnims[effect->type];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSplash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == g_MagicSplashAnims[effect->type]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
