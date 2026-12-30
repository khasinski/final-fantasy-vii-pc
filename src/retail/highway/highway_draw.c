//! PSYQ=3.3

#include "highway_private.h"

void HighwayDrawGauge(HighwayBuffer* db, s16 index, s32 flash, u8 state) {
    POLY_FT4* poly;
    s32 len;
    s32 barR;
    s32 barG;
    u8 barB;
    u8 r;
    u8 g;
    u8 b;

    if (!g_HighwayGauges[index].maxHp ||
        (len = (g_HighwayGauges[index].hp * 64) / g_HighwayGauges[index].maxHp - 1) < 0) {
        len = 0;
    }
    barR = flash * 2;
    barG = 0x80 - flash;
    barB = 0;
    if (!g_HighwayGauges[index].hp) {
        r = 0x30;
        g = 0x30;
        b = 0x30;
    } else {
        r = 0x80;
        g = 0x80;
        b = 0x80;
    }
    poly = db->prims.ft4Cursor;
    setXY4(poly, g_HighwayGaugeLayout[index].barX, g_HighwayGaugeLayout[index].barY,
           g_HighwayGaugeLayout[index].barX + len, g_HighwayGaugeLayout[index].barY, g_HighwayGaugeLayout[index].barX,
           g_HighwayGaugeLayout[index].barY + 4, g_HighwayGaugeLayout[index].barX + len,
           g_HighwayGaugeLayout[index].barY + 4);
    setRGB0(poly, barR, barG, barB);
    setUV4(poly, 0, 0x38, 0, 0x38, 0, 0x3D, 0, 0x3D);
    poly->tpage = g_HighwayGaugeTPage;
    poly->clut = g_HighwayGaugeClut;
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
    poly++;
    setXY4(
        poly, g_HighwayGaugeLayout[index].x + g_HighwayGaugeLayout[index].iconOffsetX,
        g_HighwayGaugeLayout[index].y + 1,
        g_HighwayGaugeLayout[index].x + g_HighwayGaugeLayout[index].iconOffsetX + g_HighwayGaugeLayout[index].iconSize,
        g_HighwayGaugeLayout[index].y + 1, g_HighwayGaugeLayout[index].x + g_HighwayGaugeLayout[index].iconOffsetX,
        g_HighwayGaugeLayout[index].y + (g_HighwayGaugeLayout[index].iconSize + 1),
        g_HighwayGaugeLayout[index].x + g_HighwayGaugeLayout[index].iconOffsetX + g_HighwayGaugeLayout[index].iconSize,
        g_HighwayGaugeLayout[index].y + (g_HighwayGaugeLayout[index].iconSize + 1));
    setRGB0(poly, r, g, b);
    setUV4(poly, g_HighwayGaugeLayout[index].iconU[state], g_HighwayGaugeLayout[index].iconV[state],
           g_HighwayGaugeLayout[index].iconU[state] + g_HighwayGaugeLayout[index].iconSize,
           g_HighwayGaugeLayout[index].iconV[state], g_HighwayGaugeLayout[index].iconU[state],
           g_HighwayGaugeLayout[index].iconV[state] + g_HighwayGaugeLayout[index].iconSize,
           g_HighwayGaugeLayout[index].iconU[state] + g_HighwayGaugeLayout[index].iconSize,
           g_HighwayGaugeLayout[index].iconV[state] + g_HighwayGaugeLayout[index].iconSize);
    poly->tpage = g_HighwayGaugeTPage;
    poly->clut = g_HighwayGaugeClut;
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
    poly++;
    setXYWH(poly, g_HighwayGaugeLayout[index].x, g_HighwayGaugeLayout[index].y, g_HighwayGaugeLayout[index].w,
            g_HighwayGaugeLayout[index].h);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setUVWH(poly, g_HighwayGaugeLayout[index].iconU[0], g_HighwayGaugeLayout[index].iconV[0],
            g_HighwayGaugeLayout[index].w, g_HighwayGaugeLayout[index].h);
    poly->tpage = g_HighwayGaugeTPage;
    poly->clut = g_HighwayGaugeClut;
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
    poly++;
    db->prims.ft4Cursor = poly;
}

void HighwayDrawNumber(HighwayBuffer* db, s32 value, s32 x, s32 y, s16 zeroPad) {
    POLY_FT4* poly;
    s32 digit;
    s32 power;
    s32 remain;
    s32 i;
    u16 startX;
    s32 rightOffset;
    s32 left;
    u8 leading;

    startX = x;
    power = 10000;
    leading = 1;
    remain = value + 1;
    poly = db->prims.ft4Cursor;
    for (i = 0; i < 5; i++) {
        digit = 0;
        while (remain > power) {
            remain -= power;
            digit++;
        }
        if (digit) {
            leading = 0;
        }
        if (!value && power == 1) {
            leading = 0;
        }
        if (zeroPad == 1 || digit || !leading) {
            left = x + i * 12;
            rightOffset = i * 12 + 16;
            setXY4(poly, left, y, startX + rightOffset, y, left, y + 16, startX + rightOffset, y + 16);
            setRGB0(poly, 0x80, 0x80, 0x80);
            setUV4(poly, digit * 16, 0xC8, digit * 16 + 15, 0xC8, digit * 16, 0xD7, digit * 16 + 15, 0xD7);
            poly->tpage = g_HighwaySpriteTPage[0];
            poly->clut = g_HighwaySpriteClut[0];
            SetSemiTrans(poly, 0);
            addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
            poly++;
        }
        power /= 10;
    }
    db->prims.ft4Cursor = poly;
}

void HighwayDrawNumberSmall(HighwayBuffer* db, s32 value, s32 x, s32 y, s16 zeroPad) {
    POLY_FT4* poly;
    s32 digit;
    s32 power;
    s32 remain;
    s32 i;
    u16 startX;
    s32 left;
    s32 rightOffset;
    u8 leading;

    startX = x;
    power = 10000;
    leading = 1;
    remain = value + 1;
    poly = db->prims.ft4Cursor;
    for (i = 0; i < 5; i++) {
        digit = 0;
        while (remain > power) {
            remain -= power;
            digit++;
        }
        if (digit) {
            leading = 0;
        }
        if (!value && power == 1) {
            leading = 0;
        }
        if (zeroPad == 1 || digit || !leading) {
            left = x + i * 8;
            poly->x0 = left;
            poly->y0 = y;
            rightOffset = i * 8 + 8;
            poly->x1 = startX + rightOffset;
            poly->y1 = y;
            poly->x2 = left;
            poly->y2 = y + 16;
            poly->x3 = startX + rightOffset;
            poly->y3 = y + 16;
            setRGB0(poly, 0x80, 0x80, 0x80);
            setUV4(poly, digit * 8, 0xE0, digit * 8 + 8, 0xE0, digit * 8, 0xEF, digit * 8 + 8, 0xEF);
            poly->tpage = g_HighwaySpriteTPage[0];
            poly->clut = g_HighwaySpriteClut[0];
            SetSemiTrans(poly, 0);
            addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
            poly++;
        }
        power /= 10;
    }
    db->prims.ft4Cursor = poly;
}

// Draw a textured sprite, like JetDrawSprite.
void HighwayDrawSprite(HighwayBuffer* db, s16 sprite, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 textureWidth,
                       u8 textureHeight, u8 semiTrans) {
    POLY_FT4* poly;

    poly = db->prims.ft4Cursor;
    setXYWH(poly, x, y, w, h);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setUVWH(poly, u, v, textureWidth, textureHeight);
    poly->tpage = g_HighwaySpriteTPage[sprite];
    poly->clut = g_HighwaySpriteClut[sprite];
    SetSemiTrans(poly, semiTrans);
    addPrim(&db->hudOt[HIGHWAY_HUD_OT_DISPLAY], poly);
    poly++;
    db->prims.ft4Cursor = poly;
}
