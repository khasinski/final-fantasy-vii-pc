//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "menu.h"

u8* SnowDrawOutline(SnowPanel* panel, u8* prim, OT_TYPE* ot);
u8* SnowDrawDot(SnowPanel* panel, u8* prim, OT_TYPE* ot);

// The frame of a panel and its dark blue ground, which grow from the middle outwards while it opens.
void SnowDrawPanel(SnowPanel* panel, s32 scale, OT_TYPE* ot) {
    u8* prim;
    SnowRect* rect;
    s16 x;
    s16 y;
    s16 endX;
    s16 endY;
    s32 size;
    s16 right;
    s16 bottom;

    prim = g_SnowPrim;
    size = (panel->width * scale) >> 8;
    x = panel->x + (panel->width >> 1) - (size >> 1);
    endX = x + size;
    size = (panel->height * scale) >> 8;
    y = panel->y + (panel->height >> 1) - (size >> 1);
    endY = y + size;
    right = endX - 1;
    bottom = endY - 1;

    panel->value = 0xE0E0E0;
    panel->points[0].vx = x;
    panel->points[1].vx = panel->points[2].vx = right;
    panel->points[3].vx = x - 1;
    panel->points[0].vy = panel->points[1].vy = y - 2;
    panel->points[2].vy = panel->points[3].vy = y - 1;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = panel->points[1].vx = endX;
    panel->points[2].vx = panel->points[3].vx = endX + 1;
    panel->points[0].vy = y - 1;
    panel->points[1].vy = panel->points[2].vy = bottom;
    panel->points[3].vy = y;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = endX;
    panel->points[1].vx = panel->points[2].vx = x;
    panel->points[3].vx = right;
    panel->points[0].vy = panel->points[1].vy = endY;
    panel->points[2].vy = panel->points[3].vy = endY + 1;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = panel->points[1].vx = x - 1;
    panel->points[2].vx = panel->points[3].vx = x - 2;
    panel->points[0].vy = endY;
    panel->points[1].vy = panel->points[2].vy = y;
    panel->points[3].vy = bottom;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = x;
    panel->points[0].vy = y;
    prim = SnowDrawDot(panel, prim, ot);
    panel->points[0].vx = right;
    prim = SnowDrawDot(panel, prim, ot);
    panel->points[0].vy = bottom;
    prim = SnowDrawDot(panel, prim, ot);
    panel->points[0].vx = x;
    prim = SnowDrawDot(panel, prim, ot);

    panel->value = 0x202020;
    panel->points[0].vx = panel->points[1].vx = x;
    panel->points[2].vx = x + 1;
    panel->points[3].vx = endX - 2;
    panel->points[0].vy = endY - 2;
    panel->points[1].vy = y + 1;
    panel->points[2].vy = panel->points[3].vy = y;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = x + 2;
    panel->points[1].vx = right;
    panel->points[2].vx = panel->points[3].vx = endX + 2;
    panel->points[0].vy = panel->points[1].vy = endY + 2;
    panel->points[2].vy = bottom;
    panel->points[3].vy = y + 2;
    prim = SnowDrawOutline(panel, prim, ot);
    panel->points[0].vx = x + 1;
    panel->points[0].vy = y + 1;
    prim = SnowDrawDot(panel, prim, ot);
    rect = (SnowRect*)prim;
    SNOW_SET_TAG(rect, 3);
    rect->colorCode = SNOW_CODE_TILE_SEMI_TRANS | 0x402020;
    rect->xy = SNOW_PAIR(x + 1, y + 1);
    rect->wh = SNOW_PAIR(right - x, bottom - y);
    addPrim(ot, rect);
    prim += sizeof(SnowRect);
    g_SnowPrim = prim;
}

u8* SnowDrawOutline(SnowPanel* panel, u8* prim, OT_TYPE* ot) {
    SnowOutline* line = (SnowOutline*)prim;

    SNOW_SET_TAG(line, 6);
    line->colorCode = panel->value | 0x4C000000;
    line->xy[0] = SNOW_PAIR(panel->points[0].vx, panel->points[0].vy);
    line->xy[1] = SNOW_PAIR(panel->points[1].vx, panel->points[1].vy);
    line->xy[2] = SNOW_PAIR(panel->points[2].vx, panel->points[2].vy);
    line->xy[3] = SNOW_PAIR(panel->points[3].vx, panel->points[3].vy);
    line->end = 0x55555555;
    addPrim(ot, line);
    return (u8*)(line + 1);
}

u8* SnowDrawDot(SnowPanel* panel, u8* prim, OT_TYPE* ot) {
    SnowDot* dot = (SnowDot*)prim;

    SNOW_SET_TAG(dot, 2);
    dot->colorCode = panel->value | 0x68000000;
    dot->xy = SNOW_PAIR(panel->points[0].vx, panel->points[0].vy);
    addPrim(ot, dot);
    return (u8*)(dot + 1);
}
