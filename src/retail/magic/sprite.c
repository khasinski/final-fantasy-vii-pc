//! PSYQ=3.3 CC1=2.6.3

#include <common.h>
#include <libgte.h>
#include "view.h"

extern MATRIX g_MagicSpriteMatrix;

// Sets the GTE for a sprite that faces the camera, `depthBias` further away, in the view of the scene. The battle has
// BattleSetBillboardMatrix for its own view. Choco0SetSpriteMatrix in the Previews demo is another copy.
MATRIX* MagicSetSpriteMatrix(SVECTOR* pos, s16 scale, s32 depthBias) {
    VECTOR dir;
    s32 flag;

    g_MagicSpriteMatrix.m[0][0] = g_MagicSpriteMatrix.m[1][1] = g_MagicSpriteMatrix.m[2][2] = scale;
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(pos, (VECTOR*)g_MagicSpriteMatrix.t, &flag);
    if (depthBias) {
        VectorNormal((VECTOR*)g_MagicSpriteMatrix.t, &dir);
        g_MagicSpriteMatrix.t[0] += (depthBias * dir.vx) >> 12;
        g_MagicSpriteMatrix.t[1] += (depthBias * dir.vy) >> 12;
        g_MagicSpriteMatrix.t[2] += (depthBias * dir.vz) >> 12;
    }
    SetRotMatrix(&g_MagicSpriteMatrix);
    SetTransMatrix(&g_MagicSpriteMatrix);
    return &g_MagicSpriteMatrix;
}
