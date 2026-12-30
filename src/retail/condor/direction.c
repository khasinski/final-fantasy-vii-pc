//! PSYQ=3.3
#include "condor.h"
#include "line.h"

// The cursor goes along its line by itself, until it is at the end.
void CondorStepAutoCursor(void) {
    g_CondorAutoPad = 0;
    g_CondorLineErrX += g_CondorCursorStepX;
    g_CondorLineErrY += g_CondorCursorStepY;

    if (g_CondorCursorStepX == 0) {
        g_CondorLineDx = 0;
    } else if ((g_CondorLineErrX & 0xFF00) != 0) {
        if (g_CondorLineSignX != 0) {
            g_CondorAutoPad = PADLleft;
        } else {
            g_CondorAutoPad = PADLright;
        }
        if (g_CondorLineDx != 0) {
            g_CondorLineDx--;
        } else {
            g_CondorLineErrX = 0;
            g_CondorCursorStepX = 0;
        }
    }

    if (g_CondorCursorStepY == 0) {
        g_CondorLineDy = 0;
    } else if ((g_CondorLineErrY & 0xFF00) != 0) {
        if (g_CondorLineSignY != 0) {
            g_CondorAutoPad |= PADLup;
        } else {
            g_CondorAutoPad |= PADLdown;
        }
        if (g_CondorLineDy != 0) {
            g_CondorLineDy--;
        } else {
            g_CondorLineErrY = 0;
            g_CondorCursorStepY = 0;
        }
    }

    g_CondorLineErrX &= 0xFF;
    g_CondorLineErrY &= 0xFF;
    CondorMoveCursor(g_CondorAutoPad);

    if (((g_CondorLineDx | g_CondorLineDy) & 0xFFFF) == 0) {
        g_CondorSubMode = CONDOR_MODE_BATTLE;
    }
}

void CondorInitLineStep(s32 x0, s32 y0, s32 x1, s32 y1) { CondorStartLine(x0, y0, x1, y1); }

// Turns a step on the map into an angle, 0x1000 for the whole circle.
s16 CondorDirToAngle(SVECTOR* vel) {
    s16 x;
    s16 y;
    s16 angle; // first whether it goes to the left
    s32 up;
    s16 quarter;

    up = 0;
    angle = 0;
    x = vel->vx;
    if (x < 0) {
        x = -x;
        angle = 1;
    }
    y = vel->vy;
    if (y < 0) {
        y = -y;
        up = 2;
    }
    quarter = angle | up;
    switch (quarter) {
    case 0:
        if (x == 0x100) {
            angle = (y << 1) + 0xC00;
        } else {
            angle = 0x1000 - (x << 1);
        }
        break;
    case 1:
        if (y == 0x100) {
            angle = (x << 1);
        } else {
            angle = 0x400 - (y << 1);
        }
        break;
    case 2:
        if (y == 0x100) {
            angle = (x << 1) + 0x800;
        } else {
            angle = 0xC00 - (y << 1);
        }
        break;
    case 3:
        if (x == 0x100) {
            angle = (y << 1) + 0x400;
        } else {
            angle = 0x800 - (x << 1);
        }
        break;
    default: // never, but the code differs without it
        angle = 0;
        break;
    }
    return angle;
}

// Sets the step to a vector with this angle, whose longer side is a pixel.
void CondorAngleToVector(s32 angle) {
    u16 part;

    part = angle & 0x1FF;
    part >>= 1;
    switch (angle & 0xE00) {
    case 0x200:
        g_CondorLineStepX = -0x100;
        g_CondorLineStepY = 0xFF - part;
        break;
    case 0x400:
        g_CondorLineStepX = -0x100;
        g_CondorLineStepY = -part;
        break;
    case 0x600:
        g_CondorLineStepX = part - 0xFF;
        g_CondorLineStepY = -0x100;
        break;
    case 0x800:
        g_CondorLineStepX = part;
        g_CondorLineStepY = -0x100;
        break;
    case 0xA00:
        g_CondorLineStepX = 0x100;
        g_CondorLineStepY = part - 0xFF;
        break;
    case 0xC00:
        g_CondorLineStepX = 0x100;
        g_CondorLineStepY = part;
        break;
    case 0xE00:
        g_CondorLineStepX = 0xFF - part;
        g_CondorLineStepY = 0x100;
        break;
    case 0:
        g_CondorLineStepX = -part;
        g_CondorLineStepY = 0x100;
        break;
    }
}
