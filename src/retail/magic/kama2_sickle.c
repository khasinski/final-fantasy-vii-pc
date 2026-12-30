//! PSYQ=3.3 CC1=2.6.3
#include "kama.h"

extern ModelRenderDesc g_MagicSickle;
extern VECTOR g_MagicSickleScale;

// Flies a full circle round the middle between the caster and the target.
void MagicDrawSickle(void) {
    MATRIX matrix;
    MATRIX view;
    ModelRenderDesc desc = g_MagicSickle;
    SVECTOR rotation;
    SVECTOR offset;
    s32 flag;
    MagicSickleEffect* effect = CURRENT_EFFECT;

    offset.vx = (rsin((effect->phase << 12) / SICKLE_FRAMES + 2048) * effect->radius) >> 12;
    offset.vz = (rcos((effect->phase << 12) / SICKLE_FRAMES + 2048) * effect->radius) >> 12;
    offset.vy = 0;
    RotMatrixYXZ(&effect->turn, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &offset, &flag);
    rotation.vx = 0;
    rotation.vy = effect->frame << 10;
    rotation.vz = effect->turn.vz;
    RotMatrixZYX(&rotation, &matrix);
    RotMatrixY(effect->turn.vy, &matrix);
    ScaleMatrix(&matrix, &g_MagicSickleScale);
    matrix.t[0] = offset.vx;
    matrix.t[1] = offset.vy;
    matrix.t[2] = offset.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifdef SICKLE_DEPTH_CUE
    SetFarColor(0, 0, 0);
#endif
    g_MagicPrimBuffer = BattleModelAddPrims(&desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->phase += effect->phaseStep;
        if (++effect->frame == SICKLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
