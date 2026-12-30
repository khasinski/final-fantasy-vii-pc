#ifndef CONDOR_LINE_H
#define CONDOR_LINE_H

#include "condor.h"

// Finds the steps along a line. The longer one is a pixel, in 1/256.
static inline void CondorStartLine(s32 x0, s32 y0, s32 x1, s32 y1) {
    g_CondorLineErrY = 0;
    g_CondorLineErrX = 0;
    g_CondorLineSignY = 0;
    g_CondorLineSignX = 0;
    x0 = x1 - x0;
    g_CondorLineDx = x0;
    if (x0 < 0) {
        g_CondorLineSignX = 1;
        g_CondorLineDx = -x0;
    }
    y0 = y1 - y0;
    g_CondorLineDy = y0;
    if (y0 < 0) {
        g_CondorLineSignY = 1;
        g_CondorLineDy = -y0;
    }
    if (g_CondorLineDx >= g_CondorLineDy) {
        g_CondorLineStepX = 0x100;
        if ((g_CondorLineDy << 8) == 0) {
            g_CondorLineStepY = 1;
        } else {
            g_CondorLineStepY = (g_CondorLineDy << 8) / g_CondorLineDx;
        }
        if (g_CondorLineStepY == 0) {
            g_CondorLineStepY = 1;
        }
    } else {
        g_CondorLineStepY = 0x100;
        if ((g_CondorLineDx << 8) == 0) {
            g_CondorLineStepX = 1;
        } else {
            g_CondorLineStepX = (g_CondorLineDx << 8) / g_CondorLineDy;
        }
        if (g_CondorLineStepX == 0) {
            g_CondorLineStepX = 1;
        }
    }
    if (g_CondorLineSignX != 0) {
        g_CondorLineStepX = -g_CondorLineStepX;
    }
    if (g_CondorLineSignY != 0) {
        g_CondorLineStepY = -g_CondorLineStepY;
    }
}

static inline void CondorSpeedUpCursor(void) {
    if (g_CondorCursorSpeed < g_CondorCursorMaxSpeed) {
        g_CondorCursorSpeed++;
    } else {
        g_CondorCursorSpeed = g_CondorCursorMaxSpeed;
    }
}

#endif
