//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

extern SpriteRenderDesc g_MagicBall;

// The falling ball leaves three sparks every four frames.
void MagicDrawBall(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* spark;
    s32 rate;

    MagicSetSpriteMatrix(&effect->pos, 0x400, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(192, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            spark->pos.vx = effect->pos.vx + rand() % 400 - 200;
            spark->pos.vy = effect->pos.vy + rand() % 400 - 200;
            spark->pos.vz = effect->pos.vz + rand() % 400 - 200;
            spark->scale = 0x1000;
        }
        effect->frame++;
        if (effect->frame >= 20) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vy += effect->velocity.vy;
        }
    }
}
