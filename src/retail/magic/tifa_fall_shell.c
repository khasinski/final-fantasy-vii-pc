//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"
#include "draw_model.h"

extern VECTOR g_MagicFallShellAxis; // the way the closed end of the model points
extern s32 g_MagicFallShellModel[];

// Meteor Strike: the bowl of air in front of the target while it falls. It flickers between two palettes.
void MagicDrawFallShell(void) {
    SVECTOR rot;
    MATRIX mat;
    MATRIX alignMat;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    SVECTOR pos;
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;
    s32 half;

    pos = g_BattleModels[effect->target].rootTrans;
    dir.vx = g_MagicTargetHome.vx - g_BattleModels[effect->target].rootTrans.vx;
    dir.vy = g_MagicTargetHome.vy - g_BattleModels[effect->target].rootTrans.vy;
    dir.vz = g_MagicTargetHome.vz - g_BattleModels[effect->target].rootTrans.vz;
    VectorNormal(&dir, &dir);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicFallShellAxis, &dir, &axis), &alignMat, &axis);

    half = effect->scale / 3 * 2;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = pos.vx + ((half * dir.vx) >> 12);
    mat.t[1] = pos.vy + ((half * dir.vy) >> 12) - g_MagicTargetHead.vy + g_MagicTargetFeet.vy;
    mat.t[2] = pos.vz + ((half * dir.vz) >> 12);
    MulMatrix2(&alignMat, &mat);
    scale.vx = scale.vy = scale.vz = (effect->scale << 12) / 840;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicFallShellModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD,
                   (effect->frame & 1) * CLUT_ROW);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
