//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

extern EffectPosSlot g_BattleEffectSlots[];
SpriteRenderDesc g_MagicDust;

// A cloud of dust that grows and fades.
void MagicDrawDust(void) {
    s32 picture;
    EffectPosSlot* effect = CURRENT_EFFECT;

    picture = effect->frame;
    if (picture >= 8) {
        picture = 7;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)(effect->frame * 0xC0 + 0x2000), 0);
    g_MagicDust.frameIndex = picture;
    g_MagicDust.color.r = g_MagicDust.color.g = g_MagicDust.color.b = 0x60 - effect->frame * 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == 24) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
