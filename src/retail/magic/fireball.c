//! PSYQ=3.3 CC1=2.6.3

#include "fireball.h"

#ifndef FIREBALL_FRAMES
#define FIREBALL_FRAMES 45 // of the whole attack; the ball flies for FLIGHT_FRAMES
#define FIREBALL_DEBRIS 12
#endif
#define BURN_START 12
#define BURN_END 19
#define HIT_FRAME 15

// Fire, throw debris where the ball lands and burn there for a while.
void MagicUpdatePath(void) {
    MagicFireballEffect* effect = CURRENT_EFFECT;
    MagicFireballEffect* child;
    s16 i;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawExplosion)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->shape = 2;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFireball)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
            child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
            child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        }
        if (effect->frame == FLIGHT_FRAMES) {
            for (i = 0; i < FIREBALL_DEBRIS; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
                child->pos.vx = effect->velocity.vx + rand() % 400 - 200;
                child->pos.vz = effect->velocity.vz + rand() % 400 - 200;
                child->pos.vy = 0;
                MagicRandomOffset(-250, 100, &child->velocity);
                child->shape = rand() % 20;
            }
            BattlePlaySoundAtActor(SFX_BLAST, effect->target, 0);
        }
        if (effect->frame >= BURN_START && effect->frame < BURN_END) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawExplosion)];
            child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
            child->pos.vy = effect->velocity.vy + rand() % 1200 - 600;
            child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
            child->shape = 1;
        }
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->target);
        }
        if (++effect->frame == FIREBALL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
