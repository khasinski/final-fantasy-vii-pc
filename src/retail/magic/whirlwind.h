#ifndef RETAIL_MAGIC_WHIRLWIND_H
#define RETAIL_MAGIC_WHIRLWIND_H

#include "effect.h"

// The tornado of garyu_tornado.c and the whirlwind of tupon_tube.c: a tube of layers whose centers sway. Each layer
// takes over the sway of the one below it.
#define WHIRLWIND_LAYERS 16
#define WHIRLWIND_SIDES 16

typedef struct {
    SVECTOR center;
    SVECTOR sway; // phases of the three angles that turn its way from the axis
    s32 radius;
} WhirlwindLayer;

// Work areas in the scratchpad
typedef struct {
    SVECTOR vector; // first the angles, then the way from the axis
    SVECTOR pad08[2];
    MATRIX matrix;
} WhirlwindSwayWork;

typedef struct {
    SVECTOR center;
    SVECTOR pad08;
    SVECTOR rings[2][WHIRLWIND_SIDES]; // the current layer and the one before, in turn
    s32 otz;
    s32 p;
    s32 flag;
} WhirlwindWork;

#endif
