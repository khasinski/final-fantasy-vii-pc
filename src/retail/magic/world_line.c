//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Draws a translucent line between two points of the battlefield. Nothing calls it.
void MagicAddLine(SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* prim;
    s32 depthCue;
    s32 flag;
    s32 depth;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    depth = RotTransPers(from, (s32*)&prim->x0, &depthCue, &flag);
    RotTransPers(to, (s32*)&prim->x1, &depthCue, &flag);
    PRIM_WORD(prim->r0) = color;
    PRIM_WORD(prim->r1) = color;
    setLineG2(prim);
    setSemiTrans(prim, 1);
    addPrim(&g_CurrentDb->ot[depth >> 2], prim);
    prim++;
    g_MagicPrimBuffer = prim;
}
