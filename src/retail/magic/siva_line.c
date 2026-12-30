//! PSYQ=3.6 CC1=2.6.3
#include "siva.h"

// A line from the particle's place to its last one, white to grey. Not called.
// `life` is there because the drawing functions of the particles share their parameters.
void MagicDrawParticleLine(SVECTOR* pos, SVECTOR* lastPos, s32 life) {
    LINE_G2* line = g_BattlePrim;
    s32 otz;
    s32 p;
    s32 flag;

    otz = RotTransPers3(pos, pos, lastPos, (s32*)&line->x0, (s32*)&line->x0, (s32*)&line->x1, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        SetLineG2(line);
        setRGB0(line, 255, 255, 255);
        setRGB1(line, 128, 128, 128);
        setSemiTrans(line, 1);
        AddPrim(&g_CurrentDb->ot[otz >> 2], line);
        line++;
    }
    g_BattlePrim = line;
}
