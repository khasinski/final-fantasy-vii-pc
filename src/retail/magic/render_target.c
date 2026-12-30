//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "render_target.h"
#include "model_prims.h"

extern ModelRenderDesc g_MagicStageModel;
extern TILE g_MagicClearTile;
// Drawn last, over the whole picture, with the same texel everywhere. MagicRenderStageToRect of kujata does this with
// triangles and says why.
extern POLY_FT4 g_MagicMaskPoly;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];

// Draws the ground of the stage into another part of the video memory, where the effect takes it from as a texture.
// The primitives go into the list in reverse.
void MagicRenderStageToRect(MATRIX* mat, RECT* rect) {
    s32 ox;
    s32 oy;

    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);

    g_MagicMaskPoly.x1 = g_MagicMaskPoly.x3 = rect->w;
    g_MagicMaskPoly.y2 = g_MagicMaskPoly.y3 = rect->h;
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicMaskPoly);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(mat);
    SetTransMatrix(mat);

    g_MagicStageModel.model = (s32*)g_BattleStageFirstPart;
#ifdef RENDER_STAGE_FADE // alex: with the tint that the stage has at the moment
    SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
    g_MagicStageModel.color = g_BattleStageTint.level;
#endif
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
