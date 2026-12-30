//! PSYQ=3.3 CC1=2.6.3
#include "cho_kyu.h"

extern EffectPosSlot g_BattleEffectSlots[];
extern ModelRenderDesc g_MagicHalo;
extern SVECTOR g_MagicHaloRotation;

// Left behind by the shot. Shrinks and fades out.
void MagicDrawHalo(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    EffectPosSlot* effect = CURRENT_EFFECT;

    if (effect->frame >= 3) {
        RotMatrixYXZ(&g_MagicHaloRotation, &matrix);
        MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x4000 - effect->frame * 400;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicHalo.color = effect->frame * 200;
        SetFarColor(0, 0, 0);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHalo, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
