//! PSYQ=3.3 CC1=2.6.3
#include "blaster.h"

#define CHARGE_FRAMES 11
#define BEAM_FRAME 30
#define BLAST_FRAME (BEAM_FRAME + BEAM_FLIGHT_FRAMES)
#define SPARK_FRAME 51
#define FLASH_FRAME 67
#define HIT_FRAME 72
#define ATTACK_FRAMES 80

s16 g_MagicPuffAngle;

// The caster gathers energy and fires a beam. A blast grows at the target, throws sparks, and goes off.
void MagicUpdateAttack(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;
    MagicBlastEffect* child;
    SVECTOR distance;
    SVECTOR offset;
    SVECTOR unused; // the original reserves this space
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < CHARGE_FRAMES && effect->frame % 4 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCore)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->scale = 0;
    }
    if (effect->frame == BEAM_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        distance.vx = effect->velocity.vx - child->pos.vx;
        distance.vy = effect->velocity.vy - child->pos.vy;
        distance.vz = effect->velocity.vz - child->pos.vz;
        length = SquareRoot0(distance.vx * distance.vx + distance.vy * distance.vy + distance.vz * distance.vz);
        child->scale = length * 0x1200 / 3000;
        child->speed = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeamHead)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->scale = length;
        child->speed = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        g_BattlePrim = BattleAddScreenFlash(128, 128, 128);
    }
    if (effect->frame == BLAST_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        g_BattleStageTint.color.b = g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.r = 32;
        BattleStartStageFade(0x1000, 10);
    }
    if (effect->frame >= SPARK_FRAME && effect->frame < SPARK_FRAME + 15) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            g_MagicPuffAngle = effect->frame << 9;
            offset.vx = (rsin(g_MagicPuffAngle) * 800) >> 12;
            offset.vz = (rcos(g_MagicPuffAngle) * 800) >> 12;
            child->pos.vx = effect->velocity.vx + offset.vx;
            child->pos.vy = effect->velocity.vy + rand() % 800;
            child->pos.vz = effect->velocity.vz + offset.vz;
            child->velocity.vx = offset.vx >> 2;
            child->velocity.vz = offset.vz >> 2;
            child->kind = PUFF_SPARK;
        }
    }
    if (effect->frame == FLASH_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        for (i = 0; i < 4; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            child->pos.vx += -600 + rand() % 1200;
            child->pos.vy += -600 + rand() % 1200;
            child->pos.vz += -600 + rand() % 1200;
            child->kind = PUFF_CLOUD;
        }
        BattlePlaySoundAtActor(SFX_BLAST, effect->target, AKAO_PAN_CENTER);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicBlastEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    SVECTOR direction;

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    direction.vx = effect->velocity.vx - effect->pos.vx;
    direction.vy = effect->velocity.vy - effect->pos.vy;
    direction.vz = effect->velocity.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBurstBasis);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x78, caster, AKAO_PAN_CENTER);
}
