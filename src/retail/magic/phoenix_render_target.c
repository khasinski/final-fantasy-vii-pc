//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "model_prims.h"

extern ModelRenderDesc g_MagicStageModel;
extern MATRIX g_MagicStageMat[2]; // straight down on the ground, and the same when the summon looks the other way
extern TILE g_MagicClearTile;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];

// Draws the ground of the stage around "pos" from above into the video memory, where MagicDrawGround has its texture.
// The primitives go into the list in reverse.
void MagicRenderGround(SVECTOR* pos, RECT* rect) {
    s32 ox;
    s32 oy;
    MATRIX* mat;

    if (g_MagicPlaceAngle.vy == 0) {
        g_MagicStageMat[0].t[0] = -pos->vx - g_MagicLocal.t[0];
        g_MagicStageMat[0].t[1] = -pos->vz - g_MagicLocal.t[2];
        g_MagicStageMat[0].t[2] = pos->vy;
        mat = &g_MagicStageMat[0];
    } else {
        g_MagicStageMat[1].t[0] = pos->vx - g_MagicLocal.t[0];
        g_MagicStageMat[1].t[1] = pos->vz - g_MagicLocal.t[2];
        g_MagicStageMat[1].t[2] = pos->vy;
        mat = &g_MagicStageMat[1];
    }

    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(rect->w / 2, rect->h / 2);

    SetRotMatrix(mat);
    SetTransMatrix(mat);

    g_MagicStageModel.model = (s32*)g_BattleStageFirstPart;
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
