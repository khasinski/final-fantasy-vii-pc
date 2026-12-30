//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

void MagicSpawnFires(void) {
    HadesFireEffect* slot;
    HadesFireEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->fire;
        for (i = 0; i < FIRE_COUNT; i++) {
            if (slot->frame == g_MagicFireStarts[i]) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFire)].fire;
                child->sideA = rand() % 2;
                child->sideB = child->sideA ^ 1;
                child->firstPicture = rand() % FIRE_CYCLE;
                child->pulse = (rand() % 4) << 10;
                child->index = i;
            }
        }
        if (slot->frame >= g_MagicFireStarts[FIRE_COUNT - 1]) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}
