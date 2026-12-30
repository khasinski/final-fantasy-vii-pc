//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include "main/main_private.h"
#include <host/enhancements.h>
#include "main/sysmenu.h"
#include "main/main_calls.h"

u8 g_MenuDrawModePerString;
OT_TYPE* g_CurrentOT;
void* s_SavedPoly;
OT_TYPE* s_SavedOtag;

u8 g_MenuMaxStringLength = 64;

void SysMenuSetPoly(void* prim) { g_PolyPtr.poly = prim; }

void SysMenuSavePoly(void) { s_SavedPoly = g_PolyPtr.poly; }

void SysMenuRestorePoly(void) { g_PolyPtr.poly = s_SavedPoly; }

void SysMenuSetOtag(OT_TYPE* otag) { g_CurrentOT = otag; }

// The next two are unused in the original.
void SysMenuSaveOtag(void) { s_SavedOtag = g_CurrentOT; }

void SysMenuRestoreOtag(void) { g_CurrentOT = s_SavedOtag; }

void SysMenuSetDrawMode(s32 dfe, s32 dtd, s32 tpage, RECT* tw) {
    SetDrawMode(g_PolyPtr.poly, dfe, dtd, tpage, tw);
    AddPrim(g_CurrentOT, g_PolyPtr.dr_mode++);
}

void SysMenuSetDrawenv(DRAWENV* src, RECT* rect) {
    DRAWENV env;

    SetDefDrawEnv(&env, src->ofs[0], src->ofs[1], src->clip.w, src->clip.h);
    env.dfe = 1;
    env.isbg = 0;
    env.clip.x += rect->x;
    env.clip.y += rect->y;
    env.clip.w = rect->w;
    env.clip.h = rect->h;
    env.tpage = MENU_TPAGE(1);
    SetDrawEnv(g_PolyPtr.dr_env, &env);
    AddPrim(g_CurrentOT, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

void SysMenuDebugMark(s32 color) {}

void SysMenuSetMaxStringLength(length)
u8 length;
{
    g_MenuMaxStringLength = length;
}

// Width in pixels of a string. A colour prefix is measured like two glyphs, though it is not drawn.
s32 SysGetSingleStringWidth(u8* str) {
    s32 width;
    s32 i;
    s32 page;
    u8 glyphWidth;

    width = 0;
    for (i = 0; i < g_MenuMaxStringLength; i++) {
        if (!str) {
            break;
        }
        if (*str == TEXT_END) {
            break;
        }
        switch (*str) {
        case TEXT_FONT_PAGE1:
            str++;
            page = FONT_PAGE1_GLYPHS;
            break;
        case TEXT_FONT_PAGE2:
            str++;
            page = FONT_PAGE2_GLYPHS;
            break;
        case TEXT_FONT_PAGE3:
            str++;
            page = FONT_PAGE3_GLYPHS;
            break;
        case TEXT_FONT_PAGE4:
            str++;
            page = FONT_PAGE4_GLYPHS;
            break;
        case TEXT_FONT_PAGE5:
            str++;
            page = FONT_PAGE5_GLYPHS;
            break;
        default:
            page = 0;
            break;
        }
        glyphWidth = g_FontWidths[*str++ + page];
        width += FONT_LEFT(glyphWidth);
        width += FONT_ADVANCE(glyphWidth);
    }
    return width;
}

// Draws the glyph `character`, a font page code in the low byte included, and returns the x after it.
s32 SysMenuDrawSingleLetter(s32 x, s32 y, s32 color, s32 character) {
    RECT rect;
    u16 glyph;
    s16 page;
    s32 v;
    s16 clutX;
    s16 tpageX;
    u8 u;
    u8* str;

    clutX = 0;
    tpageX = 0;
    glyph = character;
    str = (u8*)&glyph;
    switch (*str) {
    case TEXT_COLOR:
        return x;
    case TEXT_BACK_REF:
        page = 0;
        v = 0;
        break;
    case TEXT_FONT_PAGE1:
        str++;
        v = FONT_PAGE_V;
        page = FONT_PAGE1_GLYPHS;
        break;
    case TEXT_FONT_PAGE2:
        str++;
        v = 0;
        clutX = 16;
        page = FONT_PAGE2_GLYPHS;
        break;
    case TEXT_FONT_PAGE3:
        str++;
        v = FONT_PAGE_V;
        clutX = 16;
        page = FONT_PAGE3_GLYPHS;
        break;
    case TEXT_FONT_PAGE4:
        str++;
        v = FONT_PAGE_V;
        page = FONT_PAGE4_GLYPHS;
        tpageX = FONT_TPAGE2_DX;
        break;
    case TEXT_FONT_PAGE5:
        str++;
        v = FONT_PAGE_V;
        clutX = 16;
        page = FONT_PAGE5_GLYPHS;
        tpageX = FONT_TPAGE2_DX;
        break;
    default:
        page = 0;
        v = 0;
        break;
    }

    glyph = *str;
    u = (glyph % FONT_GLYPHS_PER_ROW) * FONT_GLYPH_SIZE;
    v = glyph / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE + v;
    x += FONT_LEFT(g_FontWidths[glyph + page]);
    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = x;
    g_PolyPtr.sprt->y0 = y;
    g_PolyPtr.sprt->u0 = u;
    g_PolyPtr.sprt->v0 = v;
    g_PolyPtr.sprt->w = FONT_GLYPH_SIZE;
    g_PolyPtr.sprt->h = FONT_GLYPH_SIZE;
    g_PolyPtr.sprt->clut = GetClut(clutX + MENU_CLUT_X, color + FONT_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
    if (page == 0 && clutX == 0 && color == TEXT_WHITE) {
        HostHdFontTagGlyph(g_CurrentOT, glyph);
    }
    x += FONT_ADVANCE(g_FontWidths[glyph + page]);
    if (g_MenuDrawModePerString == 0) {
        rect.w = 255;
        rect.h = 255;
        rect.x = 0;
        rect.y = 0;
        SetDrawMode(g_PolyPtr.dr_mode, 0, 1, FONT_TPAGE(tpageX + FONT_TPAGE_X), &rect);
        AddPrim(g_CurrentOT, g_PolyPtr.dr_mode++);
    }
    return x;
}

void SysMenuDrawString(s32 x, s32 y, const char* str, s32 color) {
    RECT rect;
    s16 i;
    u8 ch;

    if (!str) {
        return;
    }
    for (i = 0; i < g_MenuMaxStringLength; i++) {
        ch = *str;
        if (ch == TEXT_END) {
            break;
        }
        if (ch >= TEXT_FONT_PAGE1 && ch < TEXT_END || ch == TEXT_COLOR) {
            x = SysMenuDrawSingleLetter((s16)x, (s16)y, (u8)color, ch | (str[1] << 8));
            str += 2;
        } else {
            str++;
            x = SysMenuDrawSingleLetter((s16)x, (s16)y, (u8)color, ch);
        }
    }
    if (g_MenuDrawModePerString) {
        rect.w = 255;
        rect.h = 255;
        rect.x = 0;
        rect.y = 0;
        SetDrawMode(g_PolyPtr.dr_mode, 0, 1, FONT_TPAGE(FONT_TPAGE_X), &rect);
        AddPrim(g_CurrentOT, g_PolyPtr.dr_mode++);
    }
}

#define CHAR_FIRST_HALF_VOICED 0x29 // kana with a voicing mark come first, then those with the round mark
#define CHAR_FIRST_UNVOICED 0x33

// Draws one 8x8 letter. Kana with a mark are the plain kana plus the mark in the row above.
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 ch, s32 color) {
    s32 index;
    s32 u;
    s32 v;
    u32 c;

    c = ch & 0xFF;
    if (c < CHAR_FIRST_HALF_VOICED) {
        setSprt8(g_PolyPtr.sprt8);
        SetShadeTex(g_PolyPtr.sprt8, 1);
        g_PolyPtr.sprt8->x0 = x;
        g_PolyPtr.sprt8->y0 = y - 8;
        g_PolyPtr.sprt8->u0 = 136;
        g_PolyPtr.sprt8->v0 = 152;
        g_PolyPtr.sprt8->clut = GetClut(MENU_CLUT_X, color + MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt8++);
        index = c + 0x40;
        u = ((index & 0xF) * 8) | 0x80;
        index >>= 4;
        index *= 8;
        v = index + 0x80;
    } else if ((u8)(ch - 0xB4) >= 0x1A &&
               (u8)(ch - CHAR_FIRST_HALF_VOICED) < CHAR_FIRST_UNVOICED - CHAR_FIRST_HALF_VOICED) {
        setSprt8(g_PolyPtr.sprt8);
        SetShadeTex(g_PolyPtr.sprt8, 1);
        g_PolyPtr.sprt8->x0 = x;
        g_PolyPtr.sprt8->y0 = y - 8;
        g_PolyPtr.sprt8->u0 = 144;
        g_PolyPtr.sprt8->v0 = 152;
        g_PolyPtr.sprt8->clut = GetClut(MENU_CLUT_X, color + MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt8++);
        index = c + 0x17;
        u = ((index & 0xF) * 8) | 0x80;
        index >>= 4;
        index *= 8;
        v = index + 0x80;
    } else {
        u = ((ch & 0xF) * 8) | 0x80;
        v = ((c >> 4) * 8) | 0x80;
    }

    setSprt8(g_PolyPtr.sprt8);
    SetShadeTex(g_PolyPtr.sprt8, 1);
    g_PolyPtr.sprt8->x0 = x;
    g_PolyPtr.sprt8->y0 = y;
    g_PolyPtr.sprt8->u0 = u;
    g_PolyPtr.sprt8->v0 = v;
    g_PolyPtr.sprt8->clut = GetClut(MENU_CLUT_X, color + MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt8++);
}

void SysMenuDraw8widthFont(s32 x, s32 y, const char* text, s32 color) {
    const u8* str = (const u8*)text;
    s16 i;

    if (!str) {
        return;
    }
    for (i = 0; i < g_MenuMaxStringLength; i++) {
        if (*str == TEXT_END) {
            break;
        }
        SysMenuDrawSingleFontLetter(x, y, *str++, color);
        x += 8;
    }
}

void SysMenuDrawHpMpBar(MenuHpMpBar* bar) {
    s16 w;
    s16 fillWidth;
    s16 barWidth;
    s16 x;
    s16 y;
    s16 h;
    u8 r;
    u8 g;
    u8 b;

    if (bar->max == 0) {
        return;
    }
    w = bar->w;
    fillWidth = w * bar->fillValue / bar->max;
    barWidth = w * bar->barValue / bar->max;
    x = bar->x;
    y = bar->y;
    h = bar->h;

    SetPolyG4(g_PolyPtr.polyg4);
    setXYWH(g_PolyPtr.polyg4, x, y, barWidth, h);
    r = bar->r;
    g = bar->g;
    b = bar->b;
    setRGB0(g_PolyPtr.polyg4, r, g, b);
    setRGB1(g_PolyPtr.polyg4, 200, 200, 200);
    setRGB2(g_PolyPtr.polyg4, r, g, b);
    setRGB3(g_PolyPtr.polyg4, 200, 200, 200);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);

    if (bar->barMode != 0) {
        if (bar->barMode == 1) {
            r = 0;
            g = 200;
            b = 80;
        } else {
            r = 200;
            g = 0;
            b = 0;
        }
        SetPolyG4(g_PolyPtr.polyg4);
        setXYWH(g_PolyPtr.polyg4, x, y, fillWidth, h);
        setRGB0(g_PolyPtr.polyg4, r, g, b);
        setRGB1(g_PolyPtr.polyg4, r, g, b);
        setRGB2(g_PolyPtr.polyg4, r, g, b);
        setRGB3(g_PolyPtr.polyg4, r, g, b);
        AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);
    }

    SetPolyG4(g_PolyPtr.polyg4);
    setXY4(g_PolyPtr.polyg4, x, y, x + w, y, x, y + h + 1, x + w, y + h + 1);
    setRGB0(g_PolyPtr.polyg4, 80, 0, 0);
    setRGB1(g_PolyPtr.polyg4, 80, 0, 0);
    setRGB2(g_PolyPtr.polyg4, 0, 0, 0);
    setRGB3(g_PolyPtr.polyg4, 0, 0, 0);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);
}

void MENU_OutlineRect(s32 x, s32 y, s32 w, s32 h, s32 brightness) {
    setLineF4(g_PolyPtr.linef4);
    setXY4(g_PolyPtr.linef4, x, y, x + w - 1, y, x + w - 1, y + h - 1, x, y + h - 1);
    setRGB0(g_PolyPtr.linef4, brightness, brightness, brightness);
    AddPrim(g_CurrentOT, g_PolyPtr.linef4++);

    setLineF2(g_PolyPtr.linef2);
    setXY2(g_PolyPtr.linef2, x, y, x, y + h - 1);
    setRGB0(g_PolyPtr.linef2, brightness, brightness, brightness);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);
}

void SysMenuDrawScrollbarTrack(RECT* rect) {
    setLineF2(g_PolyPtr.linef2);
    SetSemiTrans(g_PolyPtr.linef2, 1);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y, rect->x + rect->w - 1, rect->y);
    setRGB0(g_PolyPtr.linef2, 16, 16, 16);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    SetSemiTrans(g_PolyPtr.linef2, 1);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y + rect->h - 1, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 112, 112, 112);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    SetSemiTrans(g_PolyPtr.linef2, 1);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y, rect->x, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 32, 32, 32);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    SetSemiTrans(g_PolyPtr.linef2, 1);
    setXY2(g_PolyPtr.linef2, rect->x + rect->w - 1, rect->y, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 112, 112, 112);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setTile(g_PolyPtr.tile);
    SetSemiTrans(g_PolyPtr.tile, 1);
    setXY0(g_PolyPtr.tile, rect->x, rect->y);
    setWH(g_PolyPtr.tile, rect->w, rect->h);
    setRGB0(g_PolyPtr.tile, 80, 80, 80);
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
}

void SysMenuDrawScrollbarSlider(RECT* rect) {
    setLineF2(g_PolyPtr.linef2);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y, rect->x + rect->w - 1, rect->y);
    setRGB0(g_PolyPtr.linef2, 240, 240, 240);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y + rect->h - 1, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 64, 64, 64);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    setXY2(g_PolyPtr.linef2, rect->x, rect->y, rect->x, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 200, 200, 200);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setLineF2(g_PolyPtr.linef2);
    setXY2(g_PolyPtr.linef2, rect->x + rect->w - 1, rect->y, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(g_PolyPtr.linef2, 112, 112, 112);
    AddPrim(g_CurrentOT, g_PolyPtr.linef2++);

    setTile(g_PolyPtr.tile);
    setXY0(g_PolyPtr.tile, rect->x, rect->y);
    setWH(g_PolyPtr.tile, rect->w, rect->h);
    setRGB0(g_PolyPtr.tile, 160, 160, 160);
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
}

void SysMenuDrawScrollbar(MenuScrollbar* bar) {
    RECT rect;
    s32 offset;
    s32 length;

    offset = bar->track.h * bar->topRow / bar->totalRows;
    length = bar->track.h * bar->visibleRows / bar->totalRows;

    rect.x = bar->track.x;
    rect.y = bar->track.y + offset;
    rect.w = bar->track.w - 1;
    rect.h = length + 1;
    SysMenuDrawScrollbarSlider(&rect);

    rect.x = bar->track.x;
    rect.y = bar->track.y;
    rect.w = bar->track.w;
    rect.h = bar->track.h;
    SysMenuDrawScrollbarTrack(&rect);

    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
}

void SysMenuDrawProgressBar(s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b) {
    SetPolyG4(g_PolyPtr.polyg4);
    SetSemiTrans(g_PolyPtr.polyg4, 1);
    setXY4(g_PolyPtr.polyg4, x, y, x + w, y, x, y + h / 2, x + w, y + h / 2);
    setRGB0(g_PolyPtr.polyg4, r, g, b);
    setRGB1(g_PolyPtr.polyg4, r, g, b);
    setRGB2(g_PolyPtr.polyg4, 128, 128, 128);
    setRGB3(g_PolyPtr.polyg4, 128, 128, 128);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);

    SetPolyG4(g_PolyPtr.polyg4);
    SetSemiTrans(g_PolyPtr.polyg4, 1);
    setXY4(g_PolyPtr.polyg4, x, y + h / 2, x + w, y + h / 2, x, y + h, x + w, y + h);
    setRGB0(g_PolyPtr.polyg4, r, g, b);
    setRGB1(g_PolyPtr.polyg4, r, g, b);
    setRGB2(g_PolyPtr.polyg4, 0, 0, 0);
    setRGB3(g_PolyPtr.polyg4, 0, 0, 0);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);
}

void SysMenuDrawReelShade(s16 x, s16 y, s16 w, s16 h) {
    SetPolyG4(g_PolyPtr.polyg4);
    SetSemiTrans(g_PolyPtr.polyg4, 1);
    setXYWH(g_PolyPtr.polyg4, x, y, w, h / 3);
    setRGB0(g_PolyPtr.polyg4, 255, 255, 255);
    setRGB1(g_PolyPtr.polyg4, 255, 255, 255);
    setRGB2(g_PolyPtr.polyg4, 0, 0, 0);
    setRGB3(g_PolyPtr.polyg4, 0, 0, 0);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);

    SetPolyG4(g_PolyPtr.polyg4);
    SetSemiTrans(g_PolyPtr.polyg4, 1);
    setXYWH(g_PolyPtr.polyg4, x, y + h - h / 3, w, h / 3);
    setRGB0(g_PolyPtr.polyg4, 0, 0, 0);
    setRGB1(g_PolyPtr.polyg4, 0, 0, 0);
    setRGB2(g_PolyPtr.polyg4, 255, 255, 255);
    setRGB3(g_PolyPtr.polyg4, 255, 255, 255);
    AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);
}

void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans) {
    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    if (semiTrans) {
        SetSemiTrans(g_PolyPtr.sprt, 1);
    }
    setXY0(g_PolyPtr.sprt, x, y);
    setUV0(g_PolyPtr.sprt, u, v);
    setWH(g_PolyPtr.sprt, w, h);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, clutY + MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;
}

void SysMenuDrawDigitsWithoutLeadingZeroes(s32 x, s32 y, u32 value, s32 digits, s32 clutY) {
    u32 div = 1;
    s16 first = 1;
    s16 i;
    u32 digit;
    u32 rest;

    for (i = 1; i < digits; i++) {
        div *= 10;
    }
    rest = value;
    if (digits == 3 && rest > 999) {
        rest = 999;
    }
    for (i = 1; i < digits; i++) {
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        digit = rest / div;
        setXY0(g_PolyPtr.sprt, x + (i - 1) * 7, y);
        setUV0(g_PolyPtr.sprt, digit * 8 + 136, 0);
        setWH(g_PolyPtr.sprt, 7, 8);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, clutY + MENU_CLUT_Y);
        if (first == 0 || digit != 0) {
            first = 0;
            AddPrim(g_CurrentOT, g_PolyPtr.sprt);
            g_PolyPtr.sprt++;
        }
        rest %= div;
        div /= 10;
    }
    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, x + (digits - 1) * 7, y);
    setUV0(g_PolyPtr.sprt, rest * 8 + 136, 0);
    setWH(g_PolyPtr.sprt, 7, 8);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, clutY + MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;
}

void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, u32 value, s32 digits, s32 clutY) {
    u32 div = 1;
    s16 i;
    u32 digit;
    u32 rest;

    for (i = 1; i < digits; i++) {
        div *= 10;
    }
    rest = value;
    for (i = 1; i < digits; i++) {
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        digit = rest / div;
        setXY0(g_PolyPtr.sprt, x + (i - 1) * 7, y);
        setUV0(g_PolyPtr.sprt, digit * 8 + 136, 0);
        setWH(g_PolyPtr.sprt, 7, 8);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, clutY + MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt);
        g_PolyPtr.sprt++;
        rest %= div;
        div /= 10;
    }
    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, x + (digits - 1) * 7, y);
    setUV0(g_PolyPtr.sprt, rest * 8 + 136, 0);
    setWH(g_PolyPtr.sprt, 7, 8);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, clutY + MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;
}
