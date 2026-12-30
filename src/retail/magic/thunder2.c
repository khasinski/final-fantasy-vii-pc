//! PSYQ=3.3 CC1=2.6.3
#include "thunder2.h"

#define STRIKE_FRAMES 10 // until the bolt reaches the target

// The place where the bolt strikes moves from the caster to the target and a little past it, and throws up debris.
void MagicUpdateStrike(void) {
    MagicTailEffect* effect = CURRENT_EFFECT;
    MagicTailEffect* child;
    s16 angle;

    if (g_BattlePaused) {
        return;
    }
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
    child->velocity.vx = effect->pos.vx;
    child->velocity.vz = effect->pos.vz;
    child->velocity.vy = 0;
    child->type = effect->frame % 4 + 3;
    effect->pos.vx += effect->velocity.vx;
    effect->pos.vz += effect->velocity.vz;
    if (!(effect->frame & 1)) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
        child->pos.vx = effect->pos.vx;
        child->pos.vz = effect->pos.vz;
        child->pos.vy = 0;
        angle = rand() % 0x1000;
        child->velocity.vx = (rcos(angle) * 100) >> 12;
        child->velocity.vz = (rsin(angle) * 100) >> 12;
        child->velocity.vy = -rand() % 200 - 100;
        child->type = rand() % 16 + 4;
    }
    if (++effect->frame == STRIKE_FRAMES + 4) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Sends the strike to the target, whose place is in velocity. There it bursts: spikes, three funnels of light and dust,
// then flashes and arcs of lightning.
void MagicUpdatePath(void) {
    SVECTOR velocity;
    SVECTOR angles;
    MATRIX rotation;
    s32 flag;
    MagicTailEffect* child;
    s16 angle;
    s16 i;
    MagicTailEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStrike)];
        child->pos.vx = g_MagicPathStart.vx;
        child->pos.vy = 0;
        child->pos.vz = g_MagicPathStart.vz;
        child->velocity.vx = (effect->velocity.vx - g_MagicPathStart.vx) / STRIKE_FRAMES;
        child->velocity.vz = (effect->velocity.vz - g_MagicPathStart.vz) / STRIKE_FRAMES;
        child->velocity.vy = 0;
    }
    if (effect->frame == STRIKE_FRAMES) {
        for (i = 0; i < SPIKE_COUNT; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSpike)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
            child->roll = angle = -rand() % 0x400;
            velocity.vx = (rcos(angle) * 160) >> 12;
            velocity.vy = (rsin(angle) * 160) >> 12;
            velocity.vz = 0;
            angles.vx = angles.vz = 0;
            child->type = angles.vy = i * 0x1000 / 16; // a quarter of the circle stays empty
            RotMatrixYXZ(&angles, &rotation);
            rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
            SetRotMatrix(&rotation);
            SetTransMatrix(&rotation);
            RotTransSV(&velocity, &child->velocity, &flag);
        }
    }
    if (effect->frame >= STRIKE_FRAMES && effect->frame < STRIKE_FRAMES + 12 && !(effect->frame % 4)) {
        i = (effect->frame - STRIKE_FRAMES) >> 2;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
        child->pos.vx = effect->velocity.vx + ((rsin(i * (0x1000 / 3)) * 600) >> 12);
        child->pos.vy = 0;
        child->pos.vz = effect->velocity.vz + ((rcos(i * (0x1000 / 3)) * 600) >> 12);
    }
    if (effect->frame >= 11 && effect->frame < 14) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            child->pos.vx = effect->velocity.vx + rand() % 1600 - 800;
            child->pos.vy = -rand() % 500;
            child->pos.vz = effect->velocity.vz + rand() % 1600 - 800;
        }
        BattlePlaySoundAtActor(SFX_EXPLOSION, effect->target, 0);
    }
    if (effect->frame >= 27 && effect->frame < 34) {
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
        child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
        child->pos.vy = effect->velocity.vy + -rand() % 500 - 200;
        child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
        child->type = rand() % 2 + 2;
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
        child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
        child->pos.vy = effect->velocity.vy + -rand() % 500 - 200;
        child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
        child->type = rand() % 2;
    }
    if (effect->frame == 30) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == 60) {
        effect->startFrame = EFFECT_DONE;
    }
}
