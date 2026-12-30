//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "view.h"

// BattleSetMatrixPosition for the view of the scene.
MATRIX* MagicSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m) {
    VECTOR direction;
    s32 flag;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(pos, (VECTOR*)m->t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)m->t, &direction);
        m->t[0] += (depthBias * direction.vx) >> 12;
        m->t[1] += (depthBias * direction.vy) >> 12;
        m->t[2] += (depthBias * direction.vz) >> 12;
    }
    return m;
}
