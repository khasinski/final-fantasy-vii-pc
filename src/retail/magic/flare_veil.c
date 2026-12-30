//! PSYQ=3.3 CC1=2.6.3
#include "flare_super.h"

// Covers the stage behind the fighters with one color, in strips of the width of the screen.
void MagicDrawVeil(u8 r, u8 g, u8 b) {
    POLY_F4* poly = g_MagicPrimBuffer;
    s32 count = 30;
    s32 left = 0; // the ends of an edge, each with x in the low half and y in the high one
    s32 right = VIEW_WIDTH - 1;
    s32 height = 6 << 16;
    s32 color = r | (g << 8) | (b << 16);
    s32 i;

    for (i = 0; i < count; i++) {
        PRIM_WORD(poly->x2) = left;
        left += height;
        PRIM_WORD(poly->x3) = right;
        right += height;
        PRIM_WORD(poly->x0) = left;
        PRIM_WORD(poly->x1) = right;
        PRIM_WORD(poly->r0) = color;
        setPolyF4(poly);
        addPrim(OT_BACK, poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}
