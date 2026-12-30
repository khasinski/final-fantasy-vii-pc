//! PSYQ=3.3 CC1=2.6.3
#include "titan.h"
#include "model_prims.h"
#include "effect_data.h"

extern MATRIX g_MagicTopView;       // straight down on the ground
extern MATRIX g_MagicTurnedTopView; // the same when the summon looks the other way
extern ModelRenderDesc g_MagicStageModel;
extern POLY_FT4 g_MagicMaskPoly;
extern TILE g_MagicClearTile;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];

// Draws the ground of the stage, seen from above, into another part of the video memory. The ground that breaks and the
// plate take it from there as their texture. "pos" is relative to the summon, its y the height of the camera. The
// primitives go into the list in reverse.
// Original bug: a sign is wrong, that of z in the first case and that of x in the other. Unless it is 0, another spot
// is drawn.
void MagicRenderGround(SVECTOR* pos, RECT* area) {
    MATRIX* view;
    s32 ox;
    s32 oy;

    if (g_MagicPlaceAngle.vy == 0) {
        g_MagicTopView.t[0] = -pos->vx - g_MagicPos.vx;
        g_MagicTopView.t[1] = -pos->vz - g_MagicPos.vz;
        g_MagicTopView.t[2] = pos->vy;
        view = &g_MagicTopView;
    } else {
        g_MagicTurnedTopView.t[0] = pos->vx - g_MagicPos.vx;
        g_MagicTurnedTopView.t[1] = pos->vz - g_MagicPos.vz;
        g_MagicTurnedTopView.t[2] = pos->vy;
        view = &g_MagicTurnedTopView;
    }
    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicMaskPoly);
    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(view);
    SetTransMatrix(view);
    g_MagicStageModel.model = (s32*)g_BattleStageFirstPart;
    g_BattlePrim = MagicAddModelPrims(&g_MagicStageModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    SetGeomOffset(ox, oy);
    g_MagicClearTile.w = area->w;
    g_MagicClearTile.h = area->h;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicClearTile);
    SetDrawArea(&g_MagicDrawArea, area);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawArea);
    g_MagicDrawOffsetPos[0] = area->x;
    g_MagicDrawOffsetPos[1] = area->y;
    SetDrawOffset(&g_MagicDrawOffset, g_MagicDrawOffsetPos);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawOffset);
}

// Shows a page of the video memory in the upper left corner of the screen. No part of the effect starts it.
void MagicDrawPage(void) {
    POLY_FT4* prim = g_BattlePrim;
    MagicTitanEffect* effect = CURRENT_EFFECT;

    SetPolyFT4(prim);
    setRGB0(prim, 0x80, 0x80, 0x80);
    setXY4(prim, 0, 0, 0x60, 0, 0, 0x80, 0x60, 0x80);
    setUV4(prim, 0, 0, 0xC0, 0, 0, 0xFF, 0xC0, 0xFF);
    prim->tpage = TPAGE(2, 0, 768, 0);
    AddPrim(&g_CurrentDb->otFront[1], prim);
    g_BattlePrim = prim + 1;
    effect->frame++;
}
