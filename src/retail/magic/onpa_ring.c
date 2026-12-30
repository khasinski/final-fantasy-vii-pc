//! PSYQ=3.3 CC1=2.6.3
#include "toboe.h"

extern ModelRenderDesc g_MagicRing;
extern SVECTOR g_MagicRingRotation;

// A ring of sound: it flies to the target and widens on its way.
void MagicDrawRing(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;
    MATRIX facing;
    VECTOR scale;

    BattleMatrixFromDirection(&effect->velocity, &facing);
    RotMatrixYXZ(&g_MagicRingRotation, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->scale += 400;
        if (++effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
