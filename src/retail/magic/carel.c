//! PSYQ=3.3 CC1=2.6.3
#include "carel.h"

// As card_sparkle.c, but for 16 frames, and the sparkles have one of two shapes. The & 500 stands where the other units
// have % 500, which looks like a mistake of the original.
void MagicUpdateTwoSparkles(void) {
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
        sparkle->pos.vx += (rand() & 500) - 250;
        sparkle->pos.vy += (rand() & 500) - 250;
        sparkle->pos.vz += (rand() & 500) - 250;
        sparkle->row = (rand() & 1) * 0x60 + 0x20;
        sparkle->clut = SPARK_CLUT(2);
        sparkle->scale = (rand() & 0xFFF) + 0x1000;
        sparkle->tpage = effect->tpage;
    }
    if (effect->frame++ >= SPAWN_FRAMES / 2) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}
