//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"

// In the scratchpad
typedef struct {
    MATRIX matrix;
    VECTOR scale;
    MATRIX view;
} MagicCoreWork;

#define CORE_WORK ((MagicCoreWork*)PSX_SCRATCHPAD(0x000))

// The blast: two domes, one in the other, and a ring of twice their scale around them. They grow and then go out.
void MagicDrawBeamCore(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    MATRIX* mat = &CORE_WORK->matrix;
    VECTOR* scale = &CORE_WORK->scale;
    MATRIX* out = &CORE_WORK->view;
    s32 frame = effect->frame;

    if (frame < 5) {
        g_MagicCoreModel.color = 0;
    } else {
        frame -= 5;
        if (frame < 15) {
            g_MagicCoreModel.color = (frame << 12) / 15;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    scale->vx = scale->vy = scale->vz = (effect->frame << 12) / 20;
    RotMatrixYXZ(&effect->rot, mat);
    mat->t[0] = effect->pos.vx;
    mat->t[1] = effect->pos.vy;
    mat->t[2] = effect->pos.vz;
    ScaleMatrix(mat, scale);
    CompMatrix(&g_BattleWorldView.m, mat, out);
    SetRotMatrix(out);
    SetTransMatrix(out);
    SetFarColor(0, 0, 0);

    g_MagicCoreModel.model = g_MagicCoreMesh0;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCoreModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    g_MagicCoreModel.model = g_MagicCoreMesh1;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCoreModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    RotMatrixYXZ(&g_MagicCoreRot, mat);
    scale->vx = scale->vy = scale->vz = scale->vx * 2;
    ScaleMatrix(mat, scale);
    CompMatrix(&g_BattleWorldView.m, mat, out);
    SetRotMatrix(out);

    g_MagicCoreModel.model = g_MagicCoreMesh2;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCoreModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    if (!g_BattlePaused) {
        effect->frame++;
    }
}
