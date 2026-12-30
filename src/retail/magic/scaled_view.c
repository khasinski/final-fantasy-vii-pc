//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Loads the scaled view for a model with this rotation, but without a place: its origin is at the camera. Not used. The
// original has the parameter `pos`, but the function ignores it.
void MagicSetScaledMatrix(SVECTOR* pos, SVECTOR* rotation, s16 scale) {
    MATRIX turn;
    MATRIX matrix = {0};
    VECTOR direction; // unused: left over, MagicSetTurnedMatrix in hari1000.c normalizes the place into it

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(rotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}
