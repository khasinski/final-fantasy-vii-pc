//! PSYQ=3.3 CC1=2.6.3
#include "card_sparkle.h"

// Two sparkles a frame, on random parts of the target, which is hit at the end.
void MagicUpdateSparkles(void) {
    MagicSparkleEffect* effect = CURRENT_EFFECT;
    MagicSparkleEffect* sparkle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        effect->part = (effect->part + (rand() & 3) + 1) % g_BattleModels[effect->target].numBones;
        sparkle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
        BattleGetPartPosition(effect->target, effect->part, &sparkle->pos);
        sparkle->pos.vx += -250 + rand() % 500;
        sparkle->pos.vy += -250 + rand() % 500;
        sparkle->pos.vz += -250 + rand() % 500;
        sparkle->row = effect->row;
        sparkle->clut = effect->clut;
        sparkle->scale = (rand() & 0xFFF) + 0x1000;
        sparkle->tpage = effect->tpage;
    }
    if (++effect->frame >= SPAWN_FRAMES) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}
