//! PSYQ=3.3 CC1=2.6.3
#include "kafun.h"

#define IMPACTS_START 33
#define IMPACTS_END 44
#define HIT_FRAME 40
#define ATTACK_FRAMES 50

extern s16 g_MagicSourcePart; // where the beam leaves the caster, in boneIndices

void MagicUpdateAttack(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    SVECTOR distance;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = 0;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->growth = 0;
        child->angle = angle;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vz = 1024;
        child->velocity.vy = angle - 1024;
        distance.vx = effect->velocity.vx - effect->pos.vx;
        distance.vz = effect->velocity.vz - effect->pos.vz;
        // the cast is needed by the compiler
        child->length = (s16)SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) * 0x1500 / 2800;
        child->growth = 0;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMist)];
        child->pos.vx = 0;
        child->pos.vy = -100;
        child->pos.vz = 2000;
        child->length = 0xF00; // uniform mist scale
        child->angle = 6;      // 2D drift step
        child->look = 0;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= IMPACTS_START && effect->frame < IMPACTS_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            child->pos.vx = effect->velocity.vx + rand() % 1400 - 700;
            child->pos.vy = effect->velocity.vy + rand() % 1400 - 700;
            child->pos.vz = effect->velocity.vz + rand() % 1400 - 700;
        }
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicBeamEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    s16 i;

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[g_MagicSourcePart], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    for (i = 0; i < SPARK_COUNT; i++) {
        g_MagicSparks[i].active = 0;
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x69, caster, AKAO_PAN_CENTER);
}

void MagicStartAlternate(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x69, caster, AKAO_PAN_CENTER);
    g_MagicSourcePart = PART_ATTACK;
}
