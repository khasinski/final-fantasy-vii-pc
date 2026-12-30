//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"
#include "model_prims.h"

extern ModelRenderDesc g_MagicStageModel;
extern MATRIX g_MagicStageMat;
extern TILE g_MagicClearTile;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];

// Draws the ground of the stage, seen from above pos, into a part of the video memory. The primitives go into the list
// in reverse.
void MagicRenderStage(SVECTOR* pos, RECT* rect) {
    s32 ox;
    s32 oy;

    g_MagicStageMat.t[0] = -pos->vz / 4;
    g_MagicStageMat.t[1] = -pos->vx / 4;
    g_MagicStageMat.t[2] = pos->vy;

    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(&g_MagicStageMat);
    SetTransMatrix(&g_MagicStageMat);

    g_MagicStageModel.model = (s32*)g_BattleStageFirstPart;
    g_MagicStageModel.color = g_BattleStageTint.level;
    SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
    g_BattlePrim = MagicAddModelPrims(&g_MagicStageModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);

    SetGeomOffset(ox, oy);

    g_MagicClearTile.w = rect->w;
    g_MagicClearTile.h = rect->h;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicClearTile);

    SetDrawArea(&g_MagicDrawArea, rect);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawArea);

    g_MagicDrawOffsetPos[0] = rect->x;
    g_MagicDrawOffsetPos[1] = rect->y;
    SetDrawOffset(&g_MagicDrawOffset, g_MagicDrawOffsetPos);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawOffset);
}
