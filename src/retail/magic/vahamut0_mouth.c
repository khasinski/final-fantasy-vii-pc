//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

#define GLOW_DEPTH_BIAS 0

// A ring in front of the mouth that shrinks to nothing.
void MagicUpdateRing(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 5) {
        frame = (frame << 12) / 5;
        g_MagicRingModel.color = 0x1000 - frame;
    } else {
        frame -= 5;
        if (frame < 5) {
            g_MagicRingModel.color = 0;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    g_MagicRingMat.m[0][0] = g_MagicRingMat.m[1][1] = g_MagicRingMat.m[2][2] =
        (-(MagicEaseCamera((effect->frame << 12) / 10, -0x2FF) << 12) >> 12) + 0x1000;
    CompMatrix(&VAHAMUT0_MOUTH_MATRIX, &g_MagicRingMat, g_MagicRingWork);
    SetRotMatrix(g_MagicRingWork);
    SetTransMatrix(g_MagicRingWork);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRingModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Starts rings faster and faster, up to one in two frames. The count is in 1/256 rings.
void MagicSpawnRings(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 t;

    if (!g_BattlePaused) {
        t = (effect->frame << 12) / 65;
        g_MagicRingRest += 4 + ((t * 124) >> 12);
        while (g_MagicRingRest >= ONE_PIECE) {
            BattleEffectRegister(MagicUpdateRing);
            g_MagicRingRest -= ONE_PIECE;
        }
        effect->frame++;
        if (effect->frame >= 65) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The ball of light in the mouth: grows slowly, swells when the shot begins, collapses and stays small for five frames.
void MagicDrawMouthGlow(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    VECTOR dir;
    s32 flag;
    s32 frame = effect->frame;
    s32 scale;
    s32 back;

    if (frame < 75) {
        scale = (MagicEaseCamera((frame << 12) / 75, 0) * 0x400) >> 12;
    } else {
        frame -= 75;
        if (frame < 8) {
            back = MagicEaseCamera((frame << 12) / 8, 0x4FF);
            scale = ((back * 0x1C00) >> 12) + 0x400;
        } else {
            frame -= 8;
            if (frame < 2) {
                back = MagicEaseCamera((frame << 12) / 2, 0x1FF);
                scale = (-(back * 0x1A00) >> 12) + 0x2000;
            } else {
                frame -= 2;
                if (frame < 5) {
                    scale = 0x600;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
    }

    g_MagicGlowMat.m[0][0] = g_MagicGlowMat.m[1][1] = g_MagicGlowMat.m[2][2] = scale;
    SetRotMatrix(&VAHAMUT0_MOUTH_MATRIX);
    SetTransMatrix(&VAHAMUT0_MOUTH_MATRIX);
    RotTrans(&g_MagicGlowPos, (VECTOR*)g_MagicGlowMat.t, &flag);
    VectorNormal((VECTOR*)g_MagicGlowMat.t, &dir);
    g_MagicGlowMat.t[0] += (GLOW_DEPTH_BIAS * dir.vx) >> 12;
    g_MagicGlowMat.t[1] += (GLOW_DEPTH_BIAS * dir.vy) >> 12;
    g_MagicGlowMat.t[2] += (GLOW_DEPTH_BIAS * dir.vz) >> 12;
    SetRotMatrix(&g_MagicGlowMat);
    SetTransMatrix(&g_MagicGlowMat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGlowModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
