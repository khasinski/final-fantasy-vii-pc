//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"
#include "model_prims.h"
#include "effect_data.h"

extern ModelRenderDesc g_MagicStageModel;
extern ModelRenderDesc g_MagicShadowModel;
extern TILE g_MagicClearTile;
extern MATRIX g_MagicShadowMat;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];

#define MASK_RADIUS 900
#define MASK_CORNERS 16
#define MASK_UV 0xF37F // the same texel everywhere; written as s16, the compiler needs it

// Draws the ground of the stage into another part of the video memory, where the effect takes it from as a texture,
// with the shadow of the summon on it. The primitives go into the list in reverse. The triangles are drawn last, over
// the shadow: they add black, which gives the pixels the mask bit, else black ones were holes in the texture.
void MagicRenderStageToRect(MATRIX* mat, RECT* rect) {
    MATRIX shadow;
    SVECTOR centre;
    SVECTOR from;
    SVECTOR to;
    s32 ox;
    s32 oy;
    s32 p;
    s32 flag;
    POLY_FT3* poly;
    s32 i;

    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(rect->w / 2, rect->h / 2);

    if (g_MagicPlaceAngle.vy == 0) {
        g_MagicShadowMat.t[2] = g_MagicPlace.t[2] + KUJATA_SUMMON_Z;
    } else {
        g_MagicShadowMat.t[2] = g_MagicPlace.t[2] - KUJATA_SUMMON_Z;
    }
    CompMatrix(mat, &g_MagicShadowMat, &shadow);
    SetRotMatrix(&shadow);
    SetTransMatrix(&shadow);
    poly = g_BattlePrim;
    centre.vy = centre.vx = centre.vz = 0;
    from.vy = to.vy = 0;
    for (i = 0; i < MASK_CORNERS; i++) {
        from.vx = (rsin(i * (0x1000 / MASK_CORNERS)) * MASK_RADIUS) >> 12;
        from.vz = (rcos(i * (0x1000 / MASK_CORNERS)) * MASK_RADIUS) >> 12;
        to.vx = (rsin(i * (0x1000 / MASK_CORNERS) + (0x1000 / MASK_CORNERS)) * MASK_RADIUS) >> 12;
        to.vz = (rcos(i * (0x1000 / MASK_CORNERS) + (0x1000 / MASK_CORNERS)) * MASK_RADIUS) >> 12;
        RotTransPers3(&centre, &from, &to, (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, &p, &flag);
        setlen(poly, 7);
        PRIM_WORD(poly->r0) = FT3_CODE_TRANS;
        *(s16*)&poly->u0 = *(s16*)&poly->u1 = *(s16*)&poly->u2 = MASK_UV;
        poly->tpage = TPAGE(2, 1, 0, 256);
        AddPrim(&g_CurrentDb->otFront[1], poly);
        poly++;
    }
    g_BattlePrim = poly;
    BattleAddDrawModePrim(&g_CurrentDb->otFront[1], BLEND_ADD);
    g_BattlePrim = MagicAddModelPrims(&g_MagicShadowModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    BattleAddDrawModePrim(&g_CurrentDb->otFront[1], BLEND_SUBTRACT);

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
