//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];

// Eight per frame on frames 1..9, scattered over the upper hemisphere around the middle of the targets.
void MagicSpawnPlumes(void) {
    VECTOR direction;
    MagicIceEffect* effect = CURRENT_EFFECT;
    MagicPlumeEffect* child;
    s32 distance;
    s32 size;
    s16 reach;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame > 0 && effect->frame < 10) {
        size = 11200;
        reach = effect->scale >> 1;
        for (i = 0; i < 8; i++) {
            child = (MagicPlumeEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawPlume)];
            direction.vx = rand() % 4096 - 2048;
            direction.vy = -(rand() % 2048);
            direction.vz = rand() % 4096 - 2048;
            VectorNormal(&direction, &direction);
            distance = reach + rand() % (reach >> 1);
            child->pos.vx = effect->pos.vx + ((distance * direction.vx) >> 12);
            child->pos.vy = (distance * direction.vy) >> 12;
            child->pos.vz = effect->pos.vz + ((distance * direction.vz) >> 12);
            child->direction = direction;
            child->scale = (size * (rand() % 4352 + 2560)) >> 12;
            child->speed = rand() % 210 + 130;
        }
    }
    if (effect->frame >= 16) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
