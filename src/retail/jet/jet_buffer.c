//! PSYQ=3.3 FORCE_MEM=true FORCE_ADDR=true COMM=true

#include "jet_private.h"

JetBuffer g_JetBuffers[2];
JetBuffer* g_JetBufferPtr;

void JetBuffersInit(void) {
    SetDefDrawEnv(&g_JetBuffers[0].draw, 0, 0, 320, 240);
    SetDefDispEnv(&g_JetBuffers[0].disp, 0, 240, 320, 240);
    SetDefDrawEnv(&g_JetBuffers[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&g_JetBuffers[1].disp, 0, 0, 320, 240);
#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT) && !defined(RETAIL_USA)
    g_JetBuffers[0].disp.screen.y = 24;
    g_JetBuffers[1].disp.screen.y = 24;
#endif
    g_JetBuffers[0].draw.isbg = 0;
    g_JetBuffers[1].draw.isbg = 0;
    setRGB0(&g_JetBuffers[0].draw, 0, 0, 8);
    setRGB0(&g_JetBuffers[1].draw, 0, 0, 8);
    SetGeomOffset(160, 160);
    SetGeomScreen(RIDE_PROJECTION);
    SetDispMask(1);
    SetBackColor(0x80, 0x80, 0x80);
    SetFarColor(0, 0, 8);
    RidePrimsInit(&g_JetBuffers[0].prims);
    RidePrimsInit(&g_JetBuffers[1].prims);
    RidePrimCursorsReset(&g_JetBuffers[0].prims);
    RidePrimCursorsReset(&g_JetBuffers[1].prims);
    ClearOTagR(g_JetBuffers[0].ot, LEN(g_JetBuffers[0].ot));
    ClearOTagR(g_JetBuffers[1].ot, LEN(g_JetBuffers[1].ot));
    ClearOTagR(g_JetBuffers[0].hudOt, LEN(g_JetBuffers[0].hudOt));
    ClearOTagR(g_JetBuffers[1].hudOt, LEN(g_JetBuffers[1].hudOt));
    g_JetBufferPtr = &g_JetBuffers[0];
}

// Unused: MINI_Jet does the same itself.
static void JetBufferReset(void) {
    ClearOTagR(g_JetBufferPtr->ot, LEN(g_JetBufferPtr->ot));
    ClearOTagR(g_JetBufferPtr->hudOt, LEN(g_JetBufferPtr->hudOt));
    RidePrimCursorsReset(&g_JetBufferPtr->prims);
}

#include "../ride_prims.inc"
