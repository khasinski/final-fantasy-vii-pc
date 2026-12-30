//! PSYQ=3.3 CC1=2.6.3
#include "wpsi.h"

// One segment of the ribbon. The colour goes from nearly the far one at the newest point behind the tip to that of the
// style at the oldest; the tip has the latter, too.
void MagicAddTrailSegment(MagicTrailWork* work, s32 step, s32 count) {
    POLY_G4* prim;
    s32 depth;
    s32 color;
    s32 lastColor;

    DpqColor(&work->color.rgb, 0x1000 / count * step, &work->faded.rgb);
    prim = g_MagicPrimBuffer;
    color = work->faded.word;
    lastColor = work->lastFaded.word;
    depth = (work->lastDepth + work->depth) >> 3;
    if (depth > 0) {
        PRIM_WORD(prim->x0) = work->points[0];
        PRIM_WORD(prim->x1) = work->points[1];
        PRIM_WORD(prim->x2) = work->lastPoints[0];
        PRIM_WORD(prim->x3) = work->lastPoints[1];
        PRIM_WORD(prim->r0) = color;
        PRIM_WORD(prim->r1) = color;
        PRIM_WORD(prim->r2) = lastColor;
        PRIM_WORD(prim->r3) = lastColor;
        setPolyG4(prim);
        setSemiTrans(prim, 1);
        addPrim(&g_CurrentDb->ot[depth], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
}
