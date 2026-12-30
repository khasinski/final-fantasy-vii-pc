//! PSYQ=3.3 CC1=2.6.3
#include "bio.h"

#include "bio_slime.c"

#include "bio_bubbles.c"

void MagicUpdateSlime(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* child;
    s32 spread;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < 15 && effect->frame % 4 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSlime)];
        spread = 500;
        child->pos.vx = effect->pos.vx - spread + rand() % 1000;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz - spread + rand() % 1000;
        child->size = rand() % 1280 + 0x1000;
        child->speed = rand() % 90 + 60;
    }
    if (effect->frame >= 0 && effect->frame < 15 && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBubbles)];
        child->pos.vx = effect->pos.vx + rand() % 800 - 400;
        child->pos.vy = effect->pos.vy + rand() % 800 - 400;
        child->pos.vz = effect->pos.vz + rand() % 800 - 400;
        child->size = rand() % 2304 + 0x700;
    }
    if (effect->frame == 15) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == 15) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
