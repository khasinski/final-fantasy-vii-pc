//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

#define SHAFT_LENGTH 9141
#define SHAFT_MODEL_LENGTH 5103

// The great beam. It is first seen leaving the mouth and then, from outside, coming down on
// the planet, where a ball of light grows at its end when it has arrived.
void MagicDrawBeamShaft(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 length;
    s32 scale;

    if (frame < 30) {
        scale = (frame << 12) / 30;
        length = (scale * SHAFT_LENGTH) >> 12;
    } else {
        frame -= 30;
        if (frame < 40) {
            length = SHAFT_LENGTH;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    g_MagicShaftModel.color = g_MagicTipModel.color = !(effect->frame & 1) << 7;
    SetFarColor(0, 0, 0);
    if (effect->frame < 15) {
        RotMatrixYXZ(&g_MagicMouthRot, &g_MagicShaftWork->local);
        g_MagicShaftWork->local.t[0] = 0;
        g_MagicShaftWork->local.t[1] = -50;
        g_MagicShaftWork->local.t[2] = -950;
        g_MagicShaftWork->scale.vx = g_MagicShaftWork->scale.vy = 0x900;
        g_MagicShaftWork->scale.vz = ((((length << 12) / SHAFT_MODEL_LENGTH << 12) / 512) * 0xC00) >> 12;
        ScaleMatrix(&g_MagicShaftWork->local, &g_MagicShaftWork->scale);
        CompMatrix(&VAHAMUT0_MOUTH_MATRIX, &g_MagicShaftWork->local, &g_MagicShaftWork->mat);
        SetRotMatrix(&g_MagicShaftWork->mat);
        SetTransMatrix(&g_MagicShaftWork->mat);
        g_BattlePrim = BattleModelAddPrims(&g_MagicShaftModel, g_CurrentDb->ot, 12, g_BattlePrim);
    } else {
        RotMatrixYXZ(&g_MagicShaftRot, &g_MagicShaftWork->local);
        g_MagicShaftWork->local.t[0] = 0;
        g_MagicShaftWork->local.t[1] = -10000;
        g_MagicShaftWork->local.t[2] = -10000;
        g_MagicShaftWork->scale.vx = g_MagicShaftWork->scale.vy = 0x180;
        g_MagicShaftWork->scale.vz = (length << 12) / SHAFT_MODEL_LENGTH;
        ScaleMatrix(&g_MagicShaftWork->local, &g_MagicShaftWork->scale);
        CompMatrix(&g_MagicView, &g_MagicShaftWork->local, &g_MagicShaftWork->mat);
        SetRotMatrix(&g_MagicShaftWork->mat);
        SetTransMatrix(&g_MagicShaftWork->mat);
        g_BattlePrim = BattleModelAddPrims(&g_MagicShaftModel, g_CurrentDb->ot, 12, g_BattlePrim);
        if (effect->frame < 30) {
            RotMatrixYXZ(&g_MagicShaftRot, &g_MagicShaftWork->local);
            g_MagicShaftEndMat.t[2] = 637 - length;
            CompMatrix(&g_MagicShaftWork->local, &g_MagicShaftEndMat, &g_MagicShaftWork->mat);
            CompMatrix(&g_MagicView, &g_MagicShaftWork->mat, &g_MagicShaftWork->mat);
            SetRotMatrix(&g_MagicShaftWork->mat);
            SetTransMatrix(&g_MagicShaftWork->mat);
            g_BattlePrim = BattleModelAddPrims(&g_MagicTipModel, g_CurrentDb->ot, 12, g_BattlePrim);
        } else {
            frame = effect->frame - 30;
            scale = MagicEaseCamera((frame << 12) / 40, 0x2FF);
            RotMatrixYXZ(&g_MagicMouthRot, &g_MagicShaftWork->mat);
            g_MagicShaftWork->scale.vx = g_MagicShaftWork->scale.vy = g_MagicShaftWork->scale.vz = (scale * 32) >> 12;
            ScaleMatrix(&g_MagicShaftWork->mat, &g_MagicShaftWork->scale);
            g_MagicShaftWork->point.vx = g_MagicShaftRot.vx;
            g_MagicShaftWork->point.vy = g_MagicShaftRot.vy;
            g_MagicShaftWork->point.vz = 0;
            RotMatrixYXZ(&g_MagicShaftWork->point, &g_MagicShaftWork->local);
            CompMatrix(&g_MagicView, &g_MagicShaftWork->local, &g_MagicShaftWork->local);
            g_MagicShaftWork->point.vx = g_MagicShaftWork->point.vy = 0;
            g_MagicShaftWork->point.vz = -length;
            SetRotMatrix(&g_MagicShaftWork->local);
            SetTransMatrix(&g_MagicShaftWork->local);
            RotTrans(&g_MagicShaftWork->point, (VECTOR*)g_MagicShaftWork->mat.t, &g_MagicShaftWork->flag);
            SetRotMatrix(&g_MagicShaftWork->mat);
            SetTransMatrix(&g_MagicShaftWork->mat);
            g_BattlePrim = BattleModelAddPrims(&g_MagicBallModel, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
