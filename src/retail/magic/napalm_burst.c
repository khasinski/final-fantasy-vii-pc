//! PSYQ=3.3 CC1=2.6.3
#include "napalm.h"
#include "targets.h"
#include "hit_draw.h"

#define LAUNCH_FRAME 10
#define UPDATE_FRAMES 55

void MagicUpdatePath(void) {
    SVECTOR rotation; // unused, like the three below: left over, MagicUpdatePath in mizu.c has them for its water
    SVECTOR speed;
    SVECTOR path;
    MATRIX matrix;
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* child;
    s16 heading;
    s32 turn;
    s16 angle;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame < LAUNCH_FRAME) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                angle = rand() % 0x1000;
                child->velocity.vx = rcos(angle) * 80 >> 12;
                child->velocity.vz = rsin(angle) * 80 >> 12;
                child->velocity.vy = -rand() % 80;
                child->type = PUFF_LAUNCH;
            }
        }
        if (effect->frame == 5) {
            heading = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSpark)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                turn = heading - 300 + i * 600;
                child->velocity.vx = rsin(turn) * 150 >> 12;
                child->velocity.vz = rcos(turn) * 150 >> 12;
                child->velocity.vy = -rand() % 50 - 50;
            }
        }
        if (effect->frame == LAUNCH_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMissile)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
            child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
            child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
            child->angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        }
        if (effect->frame == 40) {
            BattleQueueTargetImpact(effect->target);
        }
        if (effect->frame == LAUNCH_FRAME + FLIGHT_FRAMES) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawExplosion)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = -300;
            child->pos.vz = effect->velocity.vz;
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
                child->pos.vx = effect->velocity.vx;
                child->pos.vz = effect->velocity.vz;
                child->pos.vy = 0;
                MagicRandomOffset(-250, 100, &child->velocity);
                child->type = rand() % 7;
            }
            BattlePlaySoundAtActor(0x176, effect->target, AKAO_PAN_CENTER);
        }
        effect->frame++;
        if (effect->frame == UPDATE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicNapalmEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    BattlePlaySoundAtActor(SFX_MATRA_MAGIC, caster, AKAO_PAN_CENTER);
}
