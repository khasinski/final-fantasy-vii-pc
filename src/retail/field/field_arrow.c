//! PSYQ=3.3 CC1=2.6.3 COMM=true
// The arrows over the exits and doors of a field map, which the player turns on with SELECT.
#ifndef RETAIL_JP
#define RETAIL
#include <game.h>
#include <libetc.h>
#include "field/field_private.h"

#define NUM_GATEWAYS LEN(g_FieldTriggers->gateways)
#define ARROW_CLUT(row) GetClut(MENU_CLUT_X, MENU_CLUT_Y + 8 + (row))
#define ARROW_U(tick) (48 + ((tick) * 4 & 0x30)) // four animation frames, 16 pixels wide
#define ARROW_V 208

// g_FieldTriggers->arrows[].type
enum { ARROW_NONE, ARROW_RED, ARROW_GREEN };

u16 g_FieldArrowTick;

void FieldArrowsInit(SPRT_16* arrows, DR_MODE* drawMode) {
    s16 i;

    for (i = 0; i < LEN(g_FieldRenderData[0].arrows); i++, arrows++) {
        SetSprt16(arrows);
        SetShadeTex(arrows, 1);
        SetSemiTrans(arrows, 0);
        setRGB0(arrows, 128, 128, 128);
        arrows->clut = ARROW_CLUT(1);
    }
    SetDrawMode(drawMode, 0, 1, GetTPage(0, 0, MENU_TPAGE_X, MENU_TPAGE_Y), NULL);
}

// The first half of the packets belongs to the exits, the other one to the arrows that the map places itself.
void FieldArrowsAddToRender(FieldRenderData* renderData, MATRIX* matrix, FieldGateway* gateways) {
    SVECTOR pos;
    int p;
    int flag;
    s16 i;

    if ((Savemap.memory_bank_4[POS_CURSOR_MODE] == 1 && !g_FieldState.characterLock) ||
        Savemap.memory_bank_4[POS_CURSOR_MODE] == 2) {
        PushMatrix();
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);

        for (i = 0; i < NUM_GATEWAYS; i++) {
            if (g_FieldTriggers->showArrow[i] == 1) {
                pos.vx = (gateways[i].pos.x1 + gateways[i].pos.x2) / 2;
                pos.vy = (gateways[i].pos.y1 + gateways[i].pos.y2) / 2;
                pos.vz = (gateways[i].pos.z1 + gateways[i].pos.z2) / 2;
                if (pos.vx || pos.vy) {
                    RotTransPers(&pos, (int*)&pos, &p, &flag);
                    setUV0(&renderData->arrows[i], ARROW_U(g_FieldArrowTick), ARROW_V);
                    renderData->arrows[i].x0 = pos.vx - 7;
                    renderData->arrows[i].y0 = pos.vy - 8;
                    addPrim(renderData->ot, &renderData->arrows[i]);
                }
            }
        }

        for (i = 0; i < LEN(g_FieldTriggers->arrows); i++) {
            if (g_FieldTriggers->arrows[i].type != ARROW_NONE) {
                pos.vx = g_FieldTriggers->arrows[i].x;
                pos.vy = g_FieldTriggers->arrows[i].y;
                pos.vz = g_FieldTriggers->arrows[i].z;
                RotTransPers(&pos, (int*)&pos, &p, &flag);
                setUV0(&renderData->arrows[i + NUM_GATEWAYS], ARROW_U(g_FieldArrowTick), ARROW_V);
                renderData->arrows[i + NUM_GATEWAYS].x0 = pos.vx - 7;
                renderData->arrows[i + NUM_GATEWAYS].y0 = pos.vy - 8;
                if (g_FieldTriggers->arrows[i].type == ARROW_GREEN) {
                    renderData->arrows[i + NUM_GATEWAYS].clut = ARROW_CLUT(0);
                }
                addPrim(renderData->ot, &renderData->arrows[i + NUM_GATEWAYS]);
            }
        }

        PopMatrix();
        addPrim(renderData->ot, &renderData->arrowsDm);
        g_FieldArrowTick++;
    }
}
#endif
