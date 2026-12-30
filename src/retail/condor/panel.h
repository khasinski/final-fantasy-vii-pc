#ifndef CONDOR_PANEL_H
#define CONDOR_PANEL_H

#include "condor.h"

// The original has one copy of these functions, next to CondorInitPanel, and inlines them
// everywhere else. panel.c defines this as inline to get that copy.
#ifndef CONDOR_PANEL_INLINE
#define CONDOR_PANEL_INLINE extern inline
#endif

// Draws a panel at a place of the map, or where it was before. With an offset the place counts from there.
CONDOR_PANEL_INLINE void CondorDrawPanel(u16 id, u16 x, u16 y) {
    OT_TYPE* ot;
    CondorPanel* panel;
    SPRT_16* tile;
    s16* offset;
    s32 row;
    s32 col;

    ot = g_CondorDrawBuf->ot;
    panel = &g_CondorPanels[id];
    if (x != CONDOR_STAY) {
        panel->x = x;
        panel->y = y;
    }
    offset = panel->offset;
    if (offset != NULL) {
        panel->x += offset[0];
        panel->y += offset[1];
    }
    tile = &g_CondorDrawBuf->sprites[panel->firstTile];
    for (row = 0; row < panel->h * 16; row += 16) {
        for (col = 0; col < panel->w * 16; col += 16, tile++) {
            tile->x0 = panel->x + col - g_CondorCamX;
            tile->y0 = panel->y + row - g_CondorCamY;
            addPrim(ot, tile);
        }
    }
    AddPrim(ot, &panel->drMode);
}

CONDOR_PANEL_INLINE void CondorSetPanelClut(u16 id, u16 color) {
    CondorPanel* panel;
    s32 count;
    SPRT_16* tile0;
    SPRT_16* tile1;
    u16 clut;
    s32 i;

    panel = &g_CondorPanels[id];
    count = panel->w * panel->h;
    tile0 = &g_CondorBuffers[0].sprites[panel->firstTile];
    tile1 = &g_CondorBuffers[1].sprites[panel->firstTile];
    clut = GetClut(CONDOR_FRAMES_VRAM_X, color + CONDOR_UI_CLUT_Y);
    for (i = 0; i < count; i++) {
        tile1->clut = clut;
        tile0->clut = clut;
        tile0++;
        tile1++;
    }
}

static inline void CondorSetPanelImage(u16 id, u16 u, u16 v) {
    CondorPanel* panel;
    SPRT_16* tile0;
    SPRT_16* tile1;
    s32 row;
    s32 col;

    panel = &g_CondorPanels[id];
    tile0 = &g_CondorBuffers[0].sprites[panel->firstTile];
    tile1 = &g_CondorBuffers[1].sprites[panel->firstTile];
    for (row = 0; row < panel->h * 16; row += 16) {
        for (col = 0; col < panel->w * 16; col += 16) {
            tile0->u0 = tile1->u0 = u + col;
            tile0->v0 = tile1->v0 = v + row;
            tile0++;
            tile1++;
        }
    }
}

#endif
