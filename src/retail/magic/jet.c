//! PSYQ=3.3 CC1=2.6.3
#include "jet.h"

extern ModelRenderDesc g_MagicJet;
extern VECTOR g_MagicJetScale;
extern SVECTOR g_MagicJetRotation;
extern s16 g_MagicJetFrame;

// The jet shoots out towards the target, then thins away. The model is 2150 long and `length` made for 2800, so it
// comes near the target only with the fifth quarter, at frame 4.
void MagicDrawJet(void) {
    MagicJetEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX facing;
    MATRIX view;

    BattleMatrixFromDirection(&effect->velocity, &facing);
    RotMatrix(&g_MagicJetRotation, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    g_MagicJetScale.vy = effect->length * g_MagicJetFrame / 4;
    ScaleMatrix(&matrix, &g_MagicJetScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicJet, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 4) {
            g_MagicJetFrame++;
        } else {
            g_MagicJetScale.vx -= 0x800;
            g_MagicJetScale.vz -= 0x800;
        }
        if (++effect->frame == 8) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
