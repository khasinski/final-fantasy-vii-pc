//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "tube.h"
#include "effect_prims.h"

// Draws a translucent line between two points of the battlefield. Nothing calls it.
void MagicAddWorldLine(MagicTubeWork* work, SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = g_MagicPrimBuffer;
    work->otz = RotTransPers(from, (s32*)&line->x0, &work->p, &work->flag);
    RotTransPers(to, (s32*)&line->x1, &work->p, &work->flag);
    PRIM_WORD(line->r0) = color;
    PRIM_WORD(line->r1) = color;
    setlen(line, 4);
    line->code = PRIM_LINE_G2 | PRIM_TRANS;
    addPrim(&g_CurrentDb->ot[work->otz >> 2], line);
    line++;
    g_MagicPrimBuffer = line;
}
