//! PSYQ=3.3 CC1=2.6.3
#include "tri_pers3.h"
#include "effect_prims.h"

// Projects g_MagicTriVerts into a new triangle. The caller sets its colours and adds it to the list.
POLY_G3* MagicProjectTriG3(void) {
    POLY_G3* prim = g_BattlePrim;
    s32 p;
    s32 flag;

    RotTransPers3(&g_MagicTriVerts[0], &g_MagicTriVerts[1], &g_MagicTriVerts[2], (s32*)&prim->x0, (s32*)&prim->x1,
                  (s32*)&prim->x2, &p, &flag);
    setlen(prim, 6);
    g_BattlePrim = prim + 1;
    return prim;
}
