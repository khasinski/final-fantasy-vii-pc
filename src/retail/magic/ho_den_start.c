//! PSYQ=3.3 CC1=2.6.3
#include "ho_den.h"

#define SPARK_FRAMES 4
#define SPARK_MODELS 4
#define LAUNCH_FRAME 20
#define SPARKS_END 28
#define IMPACTS_START 28
#define IMPACTS_END 43
#define HIT_FRAME 35
#define ATTACK_FRAMES 45

extern ModelRenderDesc g_MagicSpark;
extern VECTOR g_MagicSparkScale;
extern s32* g_MagicSparkModels[SPARK_MODELS];

void MagicDrawSpark(void) {
    MATRIX matrix;
    MATRIX view;
    MagicEnergyEffect* effect = CURRENT_EFFECT;

    RotMatrix(&effect->velocity, &matrix);
    MulMatrix0(&g_MagicBeamBasis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicSparkScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicSpark.color = 128 - effect->frame * 32;
    g_MagicSpark.model = g_MagicSparkModels[effect->picture];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == SPARK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MagicEnergyEffect* effect = CURRENT_EFFECT;
    MagicEnergyEffect* child;
    SVECTOR distance;
    SVECTOR unused[2]; // the original reserves this space
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame < 12 && effect->frame % 4 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame >= LAUNCH_FRAME && effect->frame < SPARKS_END) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->picture = rand() % SPARK_MODELS;
        child->velocity.vx = -0x400;
        child->velocity.vz = 0;
        child->velocity.vy = rand() % 4096;
    }
    if (effect->frame == LAUNCH_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        distance.vx = effect->velocity.vx - child->pos.vx;
        distance.vy = effect->velocity.vy - child->pos.vy;
        distance.vz = effect->velocity.vz - child->pos.vz;
        length = SquareRoot0(distance.vx * distance.vx + distance.vy * distance.vy + distance.vz * distance.vz);
        child->length = length * 0x1200 / 3000;
        child->unused1A = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeamHead)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->length = length;
        child->unused1A = 0;
    }
    if (effect->frame >= IMPACTS_START && effect->frame < IMPACTS_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
            child->pos.vy = effect->velocity.vy + rand() % 1200 - 600;
            child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(SFX_BLAST, effect->target, AKAO_PAN_CENTER);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicEnergyEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    SVECTOR direction;

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    direction.vx = effect->velocity.vx - effect->pos.vx;
    direction.vy = effect->velocity.vy - effect->pos.vy;
    direction.vz = effect->velocity.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBeamBasis);
    effect->target = target;
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 20);
    BattlePlaySoundAtActor(0x1C8, caster, AKAO_PAN_CENTER);
}
