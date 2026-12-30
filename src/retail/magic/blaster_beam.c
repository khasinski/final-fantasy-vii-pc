//! PSYQ=3.3 CC1=2.6.3
#include "blaster.h"

extern s16 g_MagicBeamLevel;
extern SVECTOR g_MagicBeamRotation;
extern ModelRenderDesc g_MagicBeam;

// Gets longer until it reaches the target, and thinner. A second one of half the width lies inside.
void MagicDrawBeam(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicBlastEffect* effect = CURRENT_EFFECT;
    s16 frame = effect->frame > BEAM_FLIGHT_FRAMES ? BEAM_FLIGHT_FRAMES : effect->frame;

    RotMatrixYXZ(&g_MagicBeamRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    scale.vx = scale.vz = 0x4000 - (frame << 10);
    scale.vy = effect->scale * frame / BEAM_FLIGHT_FRAMES;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBeam.color = 0x1000 - g_MagicBeamLevel * 128;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrixYXZ(&g_MagicBeamRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    scale.vx = scale.vz = 0x2000 - (frame << 9);
    scale.vy = effect->scale * frame / BEAM_FLIGHT_FRAMES;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= BEAM_FADE_FRAME) {
            g_MagicBeamLevel -= 2;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
