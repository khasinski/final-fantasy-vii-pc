#ifndef CONDOR_COLORS_H
#define CONDOR_COLORS_H

#include "condor.h"

// Gives a triangle the colors of its shape.
static inline void CondorCopyColors(POLY_G3* poly, CondorShapeTri* shape) {
    poly->r0 = shape->r0;
    poly->g0 = shape->g0;
    poly->b0 = shape->b0;
    poly->r1 = shape->r1;
    poly->g1 = shape->g1;
    poly->b1 = shape->b1;
    poly->r2 = shape->r2;
    poly->g2 = shape->g2;
    poly->b2 = shape->b2;
}

// Shades of blue instead of the colors of the shape, with a u8 and an s32 of these names.
#define CONDOR_BLUE_SHADE(r, g, b, r1, g1, b1)                                                     \
    shade = r1;                                                                                    \
    old = shade;                                                                                   \
    if (old < g1) {                                                                                \
        shade = g1;                                                                                \
    }                                                                                              \
    old = shade;                                                                                   \
    if (old < b1) {                                                                                \
        shade = b1;                                                                                \
    }                                                                                              \
    b = shade;                                                                                     \
    r = g = shade >> 1

static inline void CondorCopyBlueColors(POLY_G3* poly, CondorShapeTri* shape) {
    u8 shade;
    s32 old;

    CONDOR_BLUE_SHADE(poly->r0, poly->g0, poly->b0, shape->r0, shape->g0, shape->b0);
    CONDOR_BLUE_SHADE(poly->r1, poly->g1, poly->b1, shape->r1, shape->g1, shape->b1);
    CONDOR_BLUE_SHADE(poly->r2, poly->g2, poly->b2, shape->r2, shape->g2, shape->b2);
}

#endif
