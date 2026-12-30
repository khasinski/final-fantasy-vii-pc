//! PSYQ=3.3 CC1=2.6.3
#include "altema.h"
#include "effect_prims.h"

#define SCREEN_POINT(x, y) (((y) << 16) | (x))
#define HORIZON 90 // on the screen

// One colour from the top of the screen down to line 180. The caller passes `frame`, but nothing here uses it.
POLY_G4* MagicAddFlashBands(MagicBandWork* work, s16 frame) {
    s32 height = work->height << 16;
    s32 count = work->count;
    POLY_G4* prim = work->prim;
    s32 color = work->color;
    s32 left = SCREEN_POINT(0, 0);
    s32 right = SCREEN_POINT(VIEW_WIDTH - 1, 0);
    s32 i;

    for (i = 0; i < count; i++) {
        PRIM_WORD(prim->x2) = left;
        left += height;
        PRIM_WORD(prim->x3) = right;
        right += height;
        PRIM_WORD(prim->x0) = left;
        PRIM_WORD(prim->x1) = right;
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
        setlen(prim, 8);
        setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
        addPrim(&work->ot[4], prim);
        prim++;
    }
    return prim;
}

// The light above and below the horizon, brighter with the distance. The first `hidden` bands are clear already.
POLY_G4* MagicAddHorizonBands(MagicBandWork* work, s16 hidden) {
    s32 left = SCREEN_POINT(0, HORIZON);
    s32 right = SCREEN_POINT(VIEW_WIDTH - 1, HORIZON);
    s32 color = 0;
    POLY_G4* prim = work->prim;
    s32 step = work->color;
    s32 height = work->height << 16;
    s32 count = work->count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (i < hidden) {
            left -= height;
            right -= height;
        } else {
            PRIM_WORD(prim->x2) = left;
            left -= height;
            PRIM_WORD(prim->x3) = right;
            right -= height;
            PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
            color += step;
            PRIM_WORD(prim->x0) = left;
            PRIM_WORD(prim->x1) = right;
            if (color > WHITE) {
                color = WHITE;
            }
            PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = color;
            setlen(prim, 8);
            setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
            addPrim(&work->ot[4], prim);
            prim++;
        }
    }
    left = SCREEN_POINT(0, HORIZON);
    right = SCREEN_POINT(VIEW_WIDTH - 1, HORIZON);
    color = 0;
    step = work->color;
    for (i = 0; i < count; i++) {
        if (i < hidden) {
            left += height;
            right += height;
        } else {
            PRIM_WORD(prim->x0) = left;
            left += height;
            PRIM_WORD(prim->x1) = right;
            right += height;
            PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = color;
            color += step;
            PRIM_WORD(prim->x2) = left;
            PRIM_WORD(prim->x3) = right;
            if (color > WHITE) {
                color = WHITE;
            }
            PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
            setlen(prim, 8);
            setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
            addPrim(&work->ot[4], prim);
            prim++;
        }
    }
    return prim;
}
