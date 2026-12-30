//! PSYQ=3.3 CC1=2.6.3
#include "jammer.h"

#define PULSE_FRAME 24
#define PUFFS_START 25
#define PUFFS_END 36
#define HIT_FRAME 30
#define ATTACK_FRAMES 50

// Rings fly to the target in a spread stream, then glints light up around it.
void MagicUpdateAttack(void) {
    MagicJammerEffect* effect = CURRENT_EFFECT;
    MagicJammerEffect* child;
    SVECTOR spread;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < RING_SPAWN_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / RING_FLIGHT;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / RING_FLIGHT;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / RING_FLIGHT;
        angle = rand() % 4096;
        spread.vx = (rcos(angle) * 60) >> 12;
        spread.vy = (rsin(angle) * 60) >> 12;
        spread.vz = 0;
        rotation.vx = rotation.vz = 0;
        rotation.vy = child->yaw = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = child->velocity.vx;
        matrix.t[1] = child->velocity.vy;
        matrix.t[2] = child->velocity.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&spread, &child->velocity, &flag);
        child->kind = rand() % RING_KINDS;
    }
    if (effect->frame == PULSE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        BattlePlaySoundAtActor(0x189, effect->target, 0);
    }
    if (effect->frame >= PUFFS_START && effect->frame < PUFFS_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
            child->pos.vy += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
            child->pos.vz += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
            child->kind = rand() % PUFF_KINDS;
            child->scale = rand() % 3 * 2048 + 4096;
            angle = rand() % 4096;
            spread.vx = (rcos(angle) * 60) >> 12;
            spread.vy = (rsin(angle) * 60) >> 12;
            spread.vz = 0;
            rotation.vx = rotation.vz = 0;
            rotation.vy = rand() % 4096;
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&spread, &child->velocity, &flag);
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicJammerEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
    BattlePlaySoundAtActor(0x11E, caster, 0);
}
