//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

DR_ENV g_MagicStageEnv;
extern POLY_FT4 g_MagicStageMask;
extern POLY_F4 g_MagicStageClear;
DR_AREA g_MagicStageArea;
DR_OFFSET g_MagicStageOffset;
u16 g_MagicOffset[2];

// Draws a part of the ground of the stage from above into the video memory, as the texture of the rocks of Final
// Heaven. x and y of `source` are its middle (x and z in the battle). The primitives go into the list in reverse.
void MagicRenderGround(RECT* source, RECT* area) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    s32 x;
    s32 y;
    s32 stepX = source->w / area->w;
    s32 stepY = source->h / area->h;

    if ((g_BattleModels[g_MagicCaster].rootRot.vy + 0x800) & 0xFFF) {
        angles.vx = 0x400;
        angles.vy = 0x800;
        angles.vz = 0;
        matrix.t[0] = source->x / stepX;
        matrix.t[1] = -(source->y / stepY);
    } else {
        angles.vx = 0x400;
        angles.vy = 0;
        angles.vz = 0;
        matrix.t[0] = -(source->x / stepX);
        matrix.t[1] = source->y / stepY;
    }
    matrix.t[2] = 0x200;
    RotMatrix(&angles, &matrix);
    scale.vx = 0x1000 / stepX;
    scale.vy = 1;
    scale.vz = 0x1000 / stepY;
    ScaleMatrix(&matrix, &scale);

    SetDrawEnv(&g_MagicStageEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageEnv);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageMask);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    TIFA_CTX->model = (s32*)g_BattleStageFirstPart;
    TIFA_CTX->otShift = 0;
    TIFA_CTX->flags = DRAW_BOTH_SIDES;
    TIFA_CTX->prim = g_MagicPrimBuffer;
    TIFA_CTX->ot = &g_CurrentDb->otFront[1];
    SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
    g_MagicPrimBuffer = MagicDrawTexturedModel(TIFA_CTX, 0x100);
    SetGeomOffset(x, y);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageClear);
    SetDrawArea(&g_MagicStageArea, area);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageArea);
    g_MagicOffset[0] = area->x;
    g_MagicOffset[1] = area->y;
    SetDrawOffset(&g_MagicStageOffset, g_MagicOffset);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicStageOffset);
}
