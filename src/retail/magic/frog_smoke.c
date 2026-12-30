//! PSYQ=3.3 CC1=2.6.3
#include "frog.h"

SpriteRenderDesc g_MagicSmoke;
const SpriteAnimPair g_MagicSmokeFrames; // a flash of light, then a cloud that grows and fades

// A puff that plays two animations one after the other.
void MagicDrawSmoke(void) {
    SpriteAnimPair smoke = g_MagicSmokeFrames;
    MagicFrogEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2400, 0);
    g_MagicSmoke.frames = smoke.anims[effect->kind];
    g_MagicSmoke.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSmoke, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= smoke.anims[effect->kind]->frameCount) {
            if (effect->kind == 0) {
                effect->kind = 1;
                effect->frame = 0;
            } else {
                effect->startFrame = EFFECT_DONE;
            }
        }
    }
}
