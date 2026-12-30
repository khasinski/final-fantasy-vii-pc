//! PSYQ=3.3 CC1=2.6.3
#include "triangle.h"

SpriteRenderDesc g_MagicBurst;
extern SpriteAnim* g_MagicBurstAnims[5];

void MagicDrawBurst(void) {
    MagicTriangleEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = effect->type == BURST_SPARKS ? 0x40 : 0x60;
    g_MagicBurst.frames = g_MagicBurstAnims[effect->type];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == g_MagicBurstAnims[effect->type]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
