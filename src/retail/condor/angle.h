#ifndef CONDOR_ANGLE_H
#define CONDOR_ANGLE_H

#include "condor.h"

// Sets the step to a vector with this angle and length. Here the step is in whole pixels.
static inline void CondorTurnStep(s32 angle, s16 length) {
    s32 step;
    s32 sine;
    s32 cosine;
    s32 quarter;

    step = angle & 0x3FF;
    sine = (rsin(step) * length) >> 12;
    quarter = angle & 0xC00;
    cosine = (rcos(step) * length) >> 12;
    switch (quarter) {
    case 0:
        g_CondorLineStepX = -sine;
        g_CondorLineStepY = cosine;
        break;
    case 0x400:
        g_CondorLineStepX = -cosine;
        g_CondorLineStepY = -sine;
        break;
    case 0x800:
        g_CondorLineStepX = sine;
        g_CondorLineStepY = -cosine;
        break;
    case 0xC00:
        g_CondorLineStepX = cosine;
        g_CondorLineStepY = sine;
        break;
    default: // never, but the code differs without it
        g_CondorLineStepX = sine;
        g_CondorLineStepY = cosine;
        break;
    }
}

#endif
