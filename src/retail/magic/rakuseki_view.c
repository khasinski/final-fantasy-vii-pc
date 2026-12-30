//! PSYQ=3.3 CC1=2.6.3
#include "rakuseki.h"

MATRIX g_MagicViewMatrix;

// Makes a rotated and scaled thing at pos the current transform. Returns its own rotation with the position as the
// camera sees it.
MATRIX* MagicSetView(SVECTOR* pos, SVECTOR* rotation, s16 scale) {
    MATRIX matrix = {0};
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    MulMatrix(&matrix, &g_BattleWorldView.m);
    RotMatrixYXZ(rotation, &g_MagicViewMatrix);
    MulMatrix(&matrix, &g_MagicViewMatrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicViewMatrix.t[0] = matrix.t[0];
    g_MagicViewMatrix.t[1] = matrix.t[1];
    g_MagicViewMatrix.t[2] = matrix.t[2];
    return &g_MagicViewMatrix;
}
