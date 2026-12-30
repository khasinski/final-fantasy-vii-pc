//! PSYQ=3.3 CC1=2.6.3
#include "rakuseki.h"

#define HALF_FRAMES 10
#define BOULDER_FRAMES 5
#define FALL_FRAMES 50
#define SHAKE_FRAMES 6

extern VECTOR g_MagicHalfScale;
extern ModelRenderDesc g_MagicHalf;
extern s32* g_MagicHalfModels[2];
extern VECTOR g_MagicBoulderScale;
extern ModelRenderDesc g_MagicBoulder;

void MagicDrawHalf(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    MagicRockEffect* piece;
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR rotation;
    s16 i;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    SET_MODEL_TRANSFORM(g_MagicHalfScale);
    g_MagicHalf.model = g_MagicHalfModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHalf, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vy += 10;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->angle += effect->spin;
        if (++effect->frame == HALF_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            for (i = 0; i < 2; i++) {
                piece = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPiece)];
                piece->pos.vx = effect->pos.vx;
                piece->pos.vy = effect->pos.vy;
                piece->pos.vz = effect->pos.vz;
                piece->velocity.vx = effect->velocity.vx + (i == 0 ? 40 : -40);
                piece->velocity.vy = effect->velocity.vy;
                piece->velocity.vz = rand() % 200 - 100;
                piece->angle = effect->angle;
                piece->spin = i == 0 ? 100 : -100;
                piece->kind = effect->kind * 2 + i;
            }
            MagicSpawnPebbles(effect, effect->velocity.vy);
        }
    }
}

void MagicDrawBoulder(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    MagicRockEffect* half;
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR rotation;
    s16 i;

    rotation.vx = rotation.vy = rotation.vz = 0;
    SET_MODEL_TRANSFORM(g_MagicBoulderScale);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBoulder, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vy += 30;
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame == BOULDER_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            for (i = 0; i < 2; i++) {
                half = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHalf)];
                half->pos.vx = effect->pos.vx;
                half->pos.vy = effect->pos.vy;
                half->pos.vz = effect->pos.vz;
                half->velocity.vx = i == 0 ? 50 : -50;
                half->velocity.vy = -140;
                half->velocity.vz = rand() % 200 - 100;
                half->angle = 0;
                half->spin = i == 0 ? 100 : -100;
                half->kind = i;
            }
            MagicSpawnPebbles(effect, -140);
        }
    }
}

void MagicShakeCamera(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    s32 strength;
    s32 offset;

    if (!g_BattlePaused) {
        strength = SHAKE_FRAMES - effect->frame;
        offset = (1 - effect->frame % 2 * 2) * 5;
        g_BattleCameraTarget.vy += strength * offset;
        if (++effect->frame == SHAKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateFall(void) {
    MagicRockEffect* effect = CURRENT_EFFECT;
    MagicRockEffect* child;
    MATRIX unused[2]; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoulder)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vy = -2000;
        child->velocity.vy = 100;
    }
    if (effect->frame == 4) {
        for (i = 0; i < 5; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 800 - 400;
            child->pos.vy += rand() % 400 - 800;
            child->pos.vz += rand() % 800 - 400;
        }
    }
    if (effect->frame == 5 || effect->frame == 20) {
        BattleEffectRegister(MagicShakeCamera);
    }
    if (effect->frame == 5) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == FALL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Notes a place of the caster and that of the target too, but MagicUpdateFall reads neither.
void MagicSpawnFall(s32 target, s32 caster) {
    MagicRockEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFall)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[5], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnFall);
    BattlePlaySoundAtActor(0xD6, caster, AKAO_PAN_CENTER);
}
