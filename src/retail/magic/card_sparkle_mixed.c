//! PSYQ=3.3 CC1=2.6.3
#include "card_sparkle.h"

extern s16 g_MagicSparkleCluts[];

// As card_sparkle.c, but the sparkles have random shapes and colours.
void MagicUpdateMixedSparkles(void) {
    MagicSparkleEffect* effect = CURRENT_EFFECT;
    MagicSparkleEffect* sparkle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
        effect->part = (effect->part + (rand() & 3) + 1) % g_BattleModels[effect->target].numBones;
        BattleGetPartPosition(effect->target, effect->part, &sparkle->pos);
        sparkle->pos.vx += rand() % 500 - 250;
        sparkle->pos.vy += rand() % 500 - 250;
        sparkle->pos.vz += rand() % 500 - 250;
        sparkle->row = rand() % 3 << 5;
        sparkle->clut = g_MagicSparkleCluts[rand() % 5];
        sparkle->scale = (rand() & 0xFFF) + 0x1000;
        sparkle->tpage = effect->tpage;
    }
    if (++effect->frame >= SPAWN_FRAMES) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}
