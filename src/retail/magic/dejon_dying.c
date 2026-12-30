//! PSYQ=3.3 CC1=2.6.3
#include "dejon.h"

// The target shrinks into the centre and disappears.
void MagicUpdateDying(void) {
    MagicHeartEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= DYING_FRAMES) {
        g_BattleModels[effect->target].rootTrans = effect->pos;
        g_BattleModels[effect->target].scale = effect->scale;
        BattleModelDeactivate(effect->target);
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_BattleModels[effect->target].scale = effect->scale + -effect->scale * effect->frame / DYING_FRAMES;
    g_BattleModels[effect->target].rootTrans.vx += effect->velocity.vx;
    g_BattleModels[effect->target].rootTrans.vy += effect->velocity.vy;
    g_BattleModels[effect->target].rootTrans.vz += effect->velocity.vz;
    effect->frame++;
}
