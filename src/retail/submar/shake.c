//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// Moves the picture along two sines whose size goes down after a hit.
void SubUpdateShake(void) {
    s32 sine;

    if (g_SubShake.request) {
        if (g_SubShake.size == 0) {
            g_SubShake.angleX = g_SubShake.startX;
            g_SubShake.angleY = g_SubShake.startY;
        }
        g_SubShake.request = 0;
        g_SubShake.size = g_SubShake.startSize;
    } else {
        g_SubShake.angleX = (g_SubShake.angleX + g_SubShake.speedX) & (SUB_CIRCLE - 1);
        g_SubShake.angleY = (g_SubShake.angleY + g_SubShake.speedY) & (SUB_CIRCLE - 1);
    }
    sine = ((SubSinCos*)g_SubSinCos)[g_SubShake.angleX].sine;
    g_SubShake.x = g_SubShake.size * sine / SUB_ONE >> 8;
    sine = ((SubSinCos*)g_SubSinCos)[g_SubShake.angleY].sine;
    g_SubShake.y = g_SubShake.size * sine / SUB_ONE >> 8;
    g_SubShake.size += g_SubShake.sizeStep;
    if (g_SubShake.size < 0) {
        g_SubShake.size = 0;
    }
}
