//! PSYQ=3.3 CC1=2.6.3
#include "mgbeam.h"

extern SVECTOR g_MagicBoltAngles;
extern VECTOR g_MagicBoltScale;
extern ModelRenderDesc g_MagicBolt;

// One bolt of the beam, a long double pyramid, on its way from the caster to the target (mgbeam, reito).
void MagicDrawBolt(void) {
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    MagicBeamEffect* effect = CURRENT_EFFECT;

    RotMatrix(&g_MagicBoltAngles, &matrix);
    MulMatrix0(&g_MagicHeading, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicBoltScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBolt, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == FLIGHT_FRAMES - 1) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
