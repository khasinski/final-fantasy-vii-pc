//! PSYQ=3.3 CC1=2.6.3
#include "nadare.h"

VECTOR g_MagicWaveScale;
extern ModelRenderDesc g_MagicWave;
s16 g_MagicTargets;

// The wave of snow that runs over the targets.
void MagicDrawWave(void) {
    MATRIX matrix;
    MATRIX unused;        // the original reserves this space
    SVECTOR unusedAngles; // the original reserves this space
    SVECTOR angles;
    MagicAvalancheEffect* effect = CURRENT_EFFECT;
    MagicAvalancheEffect* snow;
    s16 i;

    angles.vx = angles.vz = 0;
    angles.vy = g_MagicSide * -0x400;
    RotMatrixYXZ(&angles, &matrix);
    ScaleMatrix(&matrix, &g_MagicWaveScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicWave.color = effect->frame >= 42 ? (WAVE_FRAMES - effect->frame) << 4 : 0x80;
    g_MagicWave.flags = g_MagicWave.color != 0x80 ? MODEL_SEMI_TRANS : 0;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        g_MagicWaveScale.vx += 300;
        g_MagicWaveScale.vy += 400;
        if (effect->frame < 15) {
            for (i = 0; i < 6; i++) {
                snow = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSnow)];
                snow->pos.vx = rand() % 0x4000 - 0x2000;
                snow->pos.vz = effect->pos.vz;
                snow->pos.vy = 0;
            }
        }
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vz -= g_MagicSide * 15;
        g_BattleCameraTarget.vy += 0x40 - (effect->frame % 2) * 0x80;
        effect->frame++;
        if (effect->frame == WAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    MATRIX unused[2]; // the original reserves this space
    MagicAvalancheEffect* effect = CURRENT_EFFECT;
    MagicAvalancheEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = g_MagicSide * -0x2000;
        child->velocity.vz = g_MagicSide * 1000;
    }
    if (effect->frame >= 87 && effect->frame < 94) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vx += rand() % 600 - 300;
                child->pos.vy += rand() % 600 - 300;
                child->pos.vz += rand() % 600 - 300;
            }
        }
    }
    if (effect->frame == 40) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIce)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
            }
        }
        BattleEffectRegister(MagicDropShards);
        BattlePlaySoundAtActor(0x189, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame == 90) {
        HIT_TARGETS();
    }
    effect->frame++;
    if (effect->frame == UPDATE_FRAMES) {
#ifndef RETAIL_JP
        BattleStartStageFade(0, 10);
#endif
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicAvalancheEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    effect->caster = caster;
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    if (effect->pos.vz > effect->velocity.vz) {
        g_MagicSide *= -1;
    }
    g_MagicTargets = targets;
    MagicSortShards();
    BattlePlaySoundAtActor(0x18B, caster, AKAO_PAN_CENTER);
#ifndef RETAIL_JP
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.b = 0x40;
    BattleStartStageFade(0xE00, 30);
#endif
}
