//! PSYQ=3.3 CC1=2.6.3
#include "atomic.h"

#define BALL_FRAME 20
#define BOLT_FRAME 30
#define ORB_FRAME 50
#define ORBS 6
#define HIT_FRAME 90
#define ATOMIC_FRAMES 100

// Puts a part somewhere near the body of the target.
#define PLACE_ON_TARGET(child)                                                                                         \
    BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &(child)->pos);                                  \
    (child)->pos.vx += rand() % 1000 - 500;                                                                            \
    (child)->pos.vy += rand() % 1000 - 500;                                                                            \
    (child)->pos.vz += rand() % 1000 - 500

MagicAtomicEffect* g_MagicBallEffect;

// Three phases: a ball gathers energy over the middle of the scene, a bolt joins it with the target, the target bursts.
void MagicUpdatePath(void) {
    MagicAtomicEffect* effect = CURRENT_EFFECT;
    MagicAtomicEffect* child;
    MagicAtomicEffect* other;
    SVECTOR distance;
    SVECTOR offset;
    SVECTOR velocity; // unused, like `matrix`: left over, MagicUpdatePath in seed.c throws its seeds with them
    MATRIX matrix;
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFloor)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0x1000, 20);
    }
    if (effect->frame == BALL_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
        g_MagicBallEffect = child;
        child->pos.vx = 0;
        child->pos.vy = -400;
        child->pos.vz = 0;
        child->velocity.vy = -140;
    }
    if (effect->frame >= 10 && effect->frame < 30 && effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
    }
    if (effect->frame >= BOLT_FRAME && effect->frame < BOLT_FRAME + 8) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
        child->pos.vx = rand() % 4000 - 2000;
        child->pos.vy = 0;
        child->pos.vz = rand() % 4000 - 2000;
        child->kind = rand() % 2;
        other = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
        other->pos.vx = child->pos.vx;
        other->pos.vy = 0;
        other->pos.vz = child->pos.vz;
    }
    if (effect->frame == BOLT_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLight)];
        offset.vx = effect->velocity.vx - g_MagicBallEffect->pos.vx;
        offset.vy = effect->velocity.vy - g_MagicBallEffect->pos.vy;
        offset.vz = effect->velocity.vz - g_MagicBallEffect->pos.vz;
        BattleMatrixFromDirection(&offset, &g_MagicDirection);
        g_MagicDirection.t[0] = g_MagicBallEffect->pos.vx;
        g_MagicDirection.t[1] = g_MagicBallEffect->pos.vy;
        g_MagicDirection.t[2] = g_MagicBallEffect->pos.vz;
        SetRotMatrix(&g_MagicDirection);
        SetTransMatrix(&g_MagicDirection);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = 600;
        RotTransSV(&offset, &child->pos, &flag);
        child->kind = 0;
        other = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
        distance.vx = effect->velocity.vx - child->pos.vx;
        distance.vy = effect->velocity.vy - child->pos.vy;
        distance.vz = effect->velocity.vz - child->pos.vz;
        other->scale =
            (s16)SquareRoot0(distance.vx * distance.vx + distance.vy * distance.vy + distance.vz * distance.vz) * 4096 /
            900;
        other->pos.vx = child->pos.vx;
        other->pos.vy = child->pos.vy;
        other->pos.vz = child->pos.vz;
        other->velocity.vx = 0;
        other->velocity.vy = -0x400;
        other->velocity.vz = 0x400;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLight)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        child->kind = 1;
    }
    if (effect->frame == ORB_FRAME) {
        for (i = 0; i < ORBS; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            child->velocity.vx = child->velocity.vy = 0;
            child->velocity.vz = i * 170 - 0x200;
            child->angle = rand() % 4096;
            child->scale = rand() % 4 * 512 + 0x1800;
        }
    }
    if (effect->frame >= ORB_FRAME + 1 && effect->frame < 80) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        PLACE_ON_TARGET(child);
        child->kind = rand() % 4;
    }
    if (effect->frame >= HIT_FRAME - 3 && effect->frame < HIT_FRAME + 4) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        PLACE_ON_TARGET(child);
        child->kind = LARGE_BURST;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(SFX_BLAST, effect->target, 0);
        BattleStartStageFade(0, 20);
    }
    if (++effect->frame == ATOMIC_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
