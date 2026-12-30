//! PSYQ=3.3 CC1=2.6.3
#include "saikyo.h"

extern SpriteRenderDesc g_MagicStone;
SVECTOR g_MagicWaveRotation;
VECTOR g_MagicWaveScale;
extern ModelRenderDesc g_MagicWave;

#define STONE_EFFECT MagicWaveEffect
#include "stone.c"

// A flat ring spreads at the height of the blast and a smaller one over the ground; stones, rocks and puffs come
// with them. The rings do not fade: under MODEL_DEPTH_CUE their colour is the share of black, here at most 1/32.
void MagicDrawWave(void) {
    MATRIX view;
    MATRIX matrix;
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MagicWaveEffect* child;
    s16 radius;
    s16 angle;
    s16 i;

    g_MagicWaveRotation.vx = 0;
    g_MagicWaveRotation.vy = effect->frame << 6;
    g_MagicWaveRotation.vz = 0;
    RotMatrixYXZ(&g_MagicWaveRotation, &matrix);
    g_MagicWaveScale.vx = g_MagicWaveScale.vy = g_MagicWaveScale.vz = effect->frame * 2000;
    ScaleMatrix(&matrix, &g_MagicWaveScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicWave.color = 128 - effect->frame * 6;
    g_MagicWave.model = g_MagicWaveModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrix(&g_MagicWaveRotation, &matrix);
    g_MagicWaveScale.vx = g_MagicWaveScale.vy = g_MagicWaveScale.vz = effect->frame * 800;
    ScaleMatrix(&matrix, &g_MagicWaveScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicWave.color = 128 - effect->frame * 6;
    g_MagicWave.model = g_MagicWaveGroundModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        radius = effect->frame * 240;
        // Only one stone: the loop places the same one twice.
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStone)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
            child->kind = rand() % 16; // s_StoneAnim has seven frames only: see there
        }
        if (effect->frame % 2 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShard)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
            child->kind = rand() % 4;
            child->angle = rand() % 4096;
        }
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
        }
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
