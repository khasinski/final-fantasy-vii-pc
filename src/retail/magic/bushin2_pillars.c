//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define PILLAR_FRAMES 60
#define PILLAR_FADE_FRAME 52
#define WAVE_FRAMES 16

// One of the two cylinders of the pillar.
#define DRAW_VORTEX(turn, size)                                                                                        \
    g_MagicPillarRot.vy = effect->frame * (turn);                                                                      \
    RotMatrix(&g_MagicPillarRot, &local);                                                                              \
    g_MagicPillarScale.vx = g_MagicPillarScale.vz = size;                                                              \
    ScaleMatrix(&local, &g_MagicPillarScale);                                                                          \
    local.t[0] = effect->pos.vx;                                                                                       \
    local.t[1] = effect->pos.vy;                                                                                       \
    local.t[2] = effect->pos.vz;                                                                                       \
    CompMatrix(&g_BattleWorldView.m, &local, &view);                                                                   \
    SetRotMatrix(&view);                                                                                               \
    SetTransMatrix(&view);                                                                                             \
    MagicDrawVortex(g_MagicPillarLevel)

// Two cylinders turn around the caster, one inside the other, and throw out dust.
void MagicDrawBushinPillar(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;

    DRAW_VORTEX(128, 0x6000);
    DRAW_VORTEX(196, 0x7000);

    if (!g_BattlePaused) {
        if (effect->frame < 20) {
            g_MagicPillarScale.vy += (20 - effect->frame) * 100;
        }
        if (effect->frame < 48) {
            MagicSpawnBushinDust(&effect->pos, 600, -100, 4);
        }
        if (effect->frame >= PILLAR_FADE_FRAME) {
            g_MagicPillarLevel -= 16;
        }
        if (++effect->frame == PILLAR_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Spreads on the ground around the caster.
void MagicDrawBushinWaveA(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;

    g_MagicWaveRotA.vy = effect->frame * 128;
    RotMatrix(&g_MagicWaveRotA, &local);
    g_MagicWaveScaleA.vx = g_MagicWaveScaleA.vz = (rsin(effect->frame << 6) * 0x7F00) >> 12;
    ScaleMatrix(&local, &g_MagicWaveScaleA);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicWaveModelA.color = (rsin(effect->frame << 7) * 0x80) >> 12;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWaveModelA, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        MagicSpawnBushinDust(&effect->pos, 600, -100, 1);
        if (++effect->frame == WAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Spreads on the ground around a target and fades.
void MagicDrawBushinWaveB(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;

    g_MagicWaveRotB.vy = effect->frame * 128;
    RotMatrix(&g_MagicWaveRotB, &local);
    g_MagicWaveScaleB.vx = g_MagicWaveScaleB.vz = (rsin(effect->frame << 6) * effect->scale) >> 12;
    ScaleMatrix(&local, &g_MagicWaveScaleB);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicWaveModelB.color = effect->frame * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWaveModelB, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == WAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
