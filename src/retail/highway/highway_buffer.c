//! PSYQ=3.3

#include "highway_private.h"

void HighwayBuffersInit(void) {
    SetDefDrawEnv(&g_HighwayBuffers[0].draw, 0, 0, 320, 240);
    SetDefDispEnv(&g_HighwayBuffers[0].disp, 0, 240, 320, 240);
    SetDefDrawEnv(&g_HighwayBuffers[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&g_HighwayBuffers[1].disp, 0, 0, 320, 240);
#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT) && !defined(RETAIL_USA)
    g_HighwayBuffers[0].disp.screen.y = 24;
    g_HighwayBuffers[1].disp.screen.y = 24;
#endif
    g_HighwayBuffers[0].draw.isbg = 0;
    g_HighwayBuffers[1].draw.isbg = 0;
    setRGB0(&g_HighwayBuffers[0].draw, 0, 0, 0);
    setRGB0(&g_HighwayBuffers[1].draw, 0, 0, 0);
    SetGeomOffset(160, 120);
    SetGeomScreen(RIDE_PROJECTION);
    SetDispMask(1);
    SetBackColor(0x80, 0x80, 0x80);
    SetFarColor(0, 0, 0);
    SetFogNearFar(HIGHWAY_FOG_NEAR, HIGHWAY_FOG_FAR, RIDE_PROJECTION);
    RidePrimsInit(&g_HighwayBuffers[0].prims);
    RidePrimsInit(&g_HighwayBuffers[1].prims);
    RidePrimCursorsReset(&g_HighwayBuffers[0].prims);
    RidePrimCursorsReset(&g_HighwayBuffers[1].prims);
    ClearOTagR(g_HighwayBuffers[0].ot, LEN(g_HighwayBuffers[0].ot));
    ClearOTagR(g_HighwayBuffers[1].ot, LEN(g_HighwayBuffers[1].ot));
    ClearOTagR(g_HighwayBuffers[0].bgOt, LEN(g_HighwayBuffers[0].bgOt));
    ClearOTagR(g_HighwayBuffers[1].bgOt, LEN(g_HighwayBuffers[1].bgOt));
    ClearOTagR(g_HighwayBuffers[0].hudOt, LEN(g_HighwayBuffers[0].hudOt));
    ClearOTagR(g_HighwayBuffers[1].hudOt, LEN(g_HighwayBuffers[1].hudOt));
    g_HighwayBufferPtr = &g_HighwayBuffers[0];
}

// Unused: MINI_Highway does the same itself.
void HighwayBufferReset(void) {
    ClearOTagR(g_HighwayBufferPtr->ot, LEN(g_HighwayBufferPtr->ot));
    ClearOTagR(g_HighwayBufferPtr->bgOt, LEN(g_HighwayBufferPtr->bgOt));
    ClearOTagR(g_HighwayBufferPtr->hudOt, LEN(g_HighwayBufferPtr->hudOt));
    RidePrimCursorsReset(&g_HighwayBufferPtr->prims);
}

#include "../ride_prims.inc"
