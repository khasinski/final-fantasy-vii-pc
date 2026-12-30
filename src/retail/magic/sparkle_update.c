//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

#define SPAWN_FRAMES 10

#ifndef SPARKLE_SPEED_MIN
#define SPARKLE_SPEED_MIN 100
#define SPARKLE_SPEED_RANGE 400
#endif

// Throws out a ring of sparkles on each of ten frames, then hits.
void MagicUpdateSparkles(void) {
    MagicSparkleEffect* effect = CURRENT_EFFECT;
    MagicSparkleEffect* sparkle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < SPAWN_FRAMES) {
        g_MagicDirection.vy = rand() & 0xFFF;
        for (i = 0; i < g_MagicSparkleCount; i++) {
            sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            sparkle->pos = effect->pos;
            sparkle->scale = rand() % SPARKLE_SCALE_RANGE + SPARKLE_SCALE_MIN;
            sparkle->rotation = g_MagicDirection;
            sparkle->speed = (rand() % SPARKLE_SPEED_RANGE + SPARKLE_SPEED_MIN) * 16;
            sparkle->spin = rand() % 100 - 50;
            g_MagicDirection.vy += 0x1000 / g_MagicSparkleCount;
        }
    } else {
#ifdef SPARKLE_HITS_ALL
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
#else
        BattleQueueTargetImpact(effect->target);
#endif
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
