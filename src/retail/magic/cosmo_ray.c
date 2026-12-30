//! PSYQ=3.3 CC1=2.6.3
#include "cosmo.h"

#define SHOCKWAVE_FRAMES 30
#define BEAM_FRAMES 30
#define PILLAR_FRAMES 60

// A flat ring that spreads over the ground from the middle of the targets and fades.
void MagicDrawShockwave(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicCosmoEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicShockwaveRotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->frame * 2000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicShockwave.color = effect->frame * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShockwave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == SHOCKWAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// From the orb towards the targets, but level and of a fixed length, so it passes above them. Gets thinner and goes
// out.
void MagicDrawBeam(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicCosmoEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicBeamRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    scale.vx = scale.vz = 0x5000 - effect->frame * 600;
    scale.vy = 0x4000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBeam.color = 0x1000 - g_MagicBeamLevel * 256;
    g_MagicBeam.model = g_MagicBeamModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBeam.model = g_MagicBeamGlowModels[effect->frame % 8];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= BEAM_FRAMES - 8) {
            g_MagicBeamLevel--;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Widens over a glow on the ground and fades, while rocks fly up and hits flash around it. Shakes the camera.
void MagicDrawPillar(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    MagicCosmoEffect* child;
    s16 radius;
    s16 angle;
    s16 i;

    RotMatrixYXZ(&g_MagicPillarRotation, &matrix);
    scale.vx = scale.vz = effect->frame * 400 + 0x1000;
    scale.vy = 0x7F00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPillar.color = effect->frame * 68;
    g_MagicPillar.model = g_MagicPillarModels[effect->frame % 8];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicPillar.model = g_MagicPillarGlowModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        radius = effect->frame * 70 + 400;
        if (effect->frame < PILLAR_FRAMES - 10) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            angle = rand() % 4096;
            child->pos.vx = effect->pos.vx + ((rsin(angle) * radius) >> 12);
            child->pos.vz = effect->pos.vz + ((rcos(angle) * radius) >> 12);
            child->pos.vy = 0;
            child->kind = rand() % 4;
            child->angle = rand() % 4096;
        }
        for (i = 0; i < 4; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBattleImpact)];
            angle = rand() % 4096;
            child->pos.vx = effect->pos.vx + ((rsin(angle) * radius) >> 12);
            child->pos.vz = effect->pos.vz + ((rcos(angle) * radius) >> 12);
            child->pos.vy = 0;
        }
        g_BattleCameraTarget.vy += 64 - effect->frame % 2 * 128;
        if (++effect->frame == PILLAR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Flies towards the middle of the orb and leaves a glint a step before it.
void MagicDrawStreak(void) {
    MATRIX matrix;
    MATRIX basis;
    MATRIX view;
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    MagicCosmoEffect* child;

    BattleMatrixFromDirection(&effect->velocity, &basis);
    RotMatrixYXZ(&g_MagicStreakRotation, &matrix);
    MulMatrix0(&basis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicStreakScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStreak, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == STREAK_STEPS - 1) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawGlint)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            effect->startFrame = EFFECT_DONE;
        }
    }
}
