//! PSYQ=3.3
#include "condor.h"

// Sets up a panel in both buffers: its size in tiles, and where they are in the texture page.
void CondorInitPanel(u16 id, u16 w, u16 h, u16 u, u16 v, u16 mode, u16 blend, u16 pageX, u16 pageY, u16 clutX,
                     u16 clutY, s16* offset) {
    CondorPanel* panel;
    u16 abr;
    u16 clut;
    s32 row;
    s32 col;

    if (blend == 0) {
        abr = 0;
    } else {
        abr = blend - 1;
    }
    panel = &g_CondorPanels[id];
    panel->w = w;
    panel->h = h;
    panel->x = 0;
    panel->y = 0;
    panel->offset = offset;
    panel->firstTile = g_CondorPanelTiles;
    if (clutY >= 256) {
        clut = GetClut(clutX - 64, clutY - 256);
    } else {
        clut = GetClut(clutX, clutY);
    }
    SetDrawMode(&panel->drMode, 0, 0, GetTPage(mode, abr, pageX, pageY), NULL);
    for (row = 0; row < panel->h; row++) {
        for (col = 0; col < panel->w; col++) {
            if (blend != 0) {
                SetSemiTrans(&g_CondorBuffers[0].sprites[g_CondorPanelTiles], 1);
                SetSemiTrans(&g_CondorBuffers[1].sprites[g_CondorPanelTiles], 1);
            }
            g_CondorBuffers[0].sprites[g_CondorPanelTiles].clut = clut;
            g_CondorBuffers[1].sprites[g_CondorPanelTiles].clut = clut;
            setUV0(&g_CondorBuffers[0].sprites[g_CondorPanelTiles], u + col * 16, v + row * 16);
            setUV0(&g_CondorBuffers[1].sprites[g_CondorPanelTiles], u + col * 16, v + row * 16);
            g_CondorPanelTiles++;
        }
    }
}

// The one copy of CondorDrawPanel and CondorSetPanelClut comes after CondorInitPanel.
#define CONDOR_PANEL_INLINE inline
#include "panel.h"
