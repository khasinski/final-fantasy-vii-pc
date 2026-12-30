//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

// One hit sprite a frame, somewhere on the target.
void MagicSpawnHitSprites(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    Bushin2Effect* child;
    s16 radius;

    if (!g_BattlePaused) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        radius = g_BattleModels[effect->target].collisionRadius;
        child->pos.vx += (rand() % radius) * 2 - radius;
        child->pos.vy += (rand() % radius) * 2 - radius;
        child->pos.vz += (rand() % radius) * 2 - radius;
        child->scale = effect->scale;
        if (++effect->frame == effect->duration) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
