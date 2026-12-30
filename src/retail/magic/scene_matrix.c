//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "view.h"

MATRIX g_MagicSceneMatrix;

// Place and rotation are in the space of the camera: the view plays no part.
MATRIX* MagicSetSceneMatrix(SVECTOR* pos, SVECTOR* rotation, s16 size) {
    VECTOR scale;

    RotMatrixYXZ(rotation, &g_MagicSceneMatrix);
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&g_MagicSceneMatrix, &scale);
    g_MagicSceneMatrix.t[0] = pos->vx;
    g_MagicSceneMatrix.t[1] = pos->vy;
    g_MagicSceneMatrix.t[2] = pos->vz;
    SetRotMatrix(&g_MagicSceneMatrix);
    SetTransMatrix(&g_MagicSceneMatrix);
    return &g_MagicSceneMatrix;
}
