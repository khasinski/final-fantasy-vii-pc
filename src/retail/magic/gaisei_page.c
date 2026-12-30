//! PSYQ=3.3 CC1=2.6.3
#include "gaisei.h"
#include "model_prims.h"
#include "effect_data.h"

extern ModelRenderDesc g_MagicStageModel;
extern SVECTOR g_MagicStageAngles;
extern VECTOR g_MagicStageScale;
extern POLY_FT4 g_MagicStageCover;
extern TILE g_MagicStageTile;
DR_ENV g_MagicStageEnv;
DR_AREA g_MagicStageArea;
DR_OFFSET g_MagicStageOffset;
u16 g_MagicOffset[2];

// Draws the ground of the stage into a page of its own, as the texture for the ground that breaks.
void MagicCopyGround(RECT* source, RECT* area) {
    MATRIX matrix;
    s32 x;
    s32 y;

    RotMatrix(&g_MagicStageAngles, &matrix);
    ScaleMatrix(&matrix, &g_MagicStageScale);
    matrix.t[0] = g_MagicPagePos.vx;
    matrix.t[1] = g_MagicPagePos.vz;
    matrix.t[2] = source->y;
    SetDrawEnv(&g_MagicStageEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageEnv);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageCover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicStageModel.model = (s32*)g_BattleStageFirstPart;
    g_BattlePrim = MagicAddModelPrims(&g_MagicStageModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    SetGeomOffset(x, y);
    SetTile(&g_MagicStageTile);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageTile);
    SetDrawArea(&g_MagicStageArea, area);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageArea);
    g_MagicOffset[0] = area->x;
    g_MagicOffset[1] = area->y;
    SetDrawOffset(&g_MagicStageOffset, g_MagicOffset);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageOffset);
}

// Shows the picture of the ground in the top left corner of the screen. Not used.
void MagicDrawPage(void) {
    POLY_FT4* poly = g_BattlePrim;

    SetPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setXYWH(poly, 0, 0, 0x60, 0x80);
    setUVWH(poly, 0, 0, 0xC0, 0xFF);
    poly->tpage = TPAGE(2, 0, 832, 0);
    AddPrim(&g_CurrentDb->otFront[1], poly);
    g_BattlePrim = poly + 1;
}
