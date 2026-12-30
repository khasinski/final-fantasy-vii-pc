#ifndef RETAIL_MAGIC_TUBE_H
#define RETAIL_MAGIC_TUBE_H

#include "effect.h"

// Work area in the scratchpad: a four-sided tube drawn piece by piece.
typedef struct {
    s32 pad00;
    s32 p;
    s32 otz;
    s32 flag;
    SVECTOR corners[4];
    SVECTOR from;
    SVECTOR to;
    s32 screen[4];
    s32 lastScreen[4];
    s32 lastOtz;
    ColorWord base;
    ColorWord color;
    ColorWord lastColor;
#ifndef TUBE_SHORT
    s32 pad70[4];
#endif
    MATRIX matrix;
    MATRIX view;
    VECTOR direction;
    s32 padD0[3];
    s32 length; // from `from` to `to`, squared
    VECTOR axis;
} MagicTubeWork;

#define TUBE_WORK ((MagicTubeWork*)PSX_SCRATCHPAD(0x000))

void MagicProjectTube(MagicTubeWork* work, s32 radius, s32 advance);
void MagicAddTube(MagicTubeWork* work, s32 step, s32 steps, s32 reverse);

#endif
