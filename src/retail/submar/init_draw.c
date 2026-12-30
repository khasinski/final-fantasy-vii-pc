//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

// Clears the screen, sets up the two buffers and sets the matrices and the colours of the GTE to zero.
void SubInitDraw(void) {
    RECT rect;

    setRECT(&rect, 0, 0, SUB_SCREEN_W, SUB_SCREEN_H * 2);
    ClearImage(&rect, 0, 0, 0);
    SetDefDispEnv(&g_SubDispEnvs[0], 0, 0, SUB_SCREEN_W, SUB_SCREEN_H);
    SetDefDrawEnv(&g_SubDrawEnvs[0], 0, SUB_SCREEN_H, SUB_SCREEN_W, SUB_SCREEN_H);
    SetDefDispEnv(&g_SubDispEnvs[1], 0, SUB_SCREEN_H, SUB_SCREEN_W, SUB_SCREEN_H);
    SetDefDrawEnv(&g_SubDrawEnvs[1], 0, 0, SUB_SCREEN_W, SUB_SCREEN_H);

#ifdef SUB_PAL
    // The picture of 240 lines stands in the middle of the taller PAL screen.
    g_SubDispEnvs[0].screen.y = g_SubDispEnvs[1].screen.y = 24;
#endif
    g_SubDrawEnvs[1].ofs[0] = g_SubDrawEnvs[0].ofs[0] = SUB_CENTER_X;
    g_SubDrawEnvs[0].ofs[1] = SUB_SCREEN_H + SUB_CENTER_Y;
    g_SubDrawEnvs[1].ofs[1] = SUB_CENTER_Y;
    g_SubDrawEnvs[1].tpage = g_SubDrawEnvs[0].tpage = getTPage(0, 1, 512, 0);
    g_SubDrawEnvs[1].tw.w = g_SubDrawEnvs[0].tw.w = 255;
    g_SubDrawEnvs[1].tw.h = g_SubDrawEnvs[0].tw.h = 255;
    g_SubDrawEnvs[1].tw.x = g_SubDrawEnvs[0].tw.x = 0;
    g_SubDrawEnvs[1].tw.y = g_SubDrawEnvs[0].tw.y = 0;
    g_SubDrawEnvs[1].dtd = g_SubDrawEnvs[0].dtd = 0;
    g_SubDrawEnvs[1].isbg = g_SubDrawEnvs[0].isbg = 1;
    g_SubDrawEnvs[1].r0 = g_SubDrawEnvs[0].r0 = 0;
    g_SubDrawEnvs[1].g0 = g_SubDrawEnvs[0].g0 = 0;
    g_SubDrawEnvs[1].b0 = g_SubDrawEnvs[0].b0 = 0;

    srand(rand());
    g_SubUp.vx = g_SubAxisY.vx;
    g_SubUp.vy = g_SubAxisY.vy;
    g_SubUp.vz = g_SubAxisY.vz;

    gte_SetRotMatrix(&g_SubZeroMatrix);
    gte_SetTransMatrix(&g_SubZeroMatrix);
    gte_SetLightMatrix(&g_SubZeroMatrix);
    gte_ldbkdir(0, 0, 0);
    gte_SetColorMatrix(&g_SubZeroMatrix);
    gte_ldfcdir(0, 0, 0);
}
