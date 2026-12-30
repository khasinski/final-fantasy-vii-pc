//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

// Note: also compiled by retail wrappers (includes src/retail/main/dialog.inc).
#include "main/main_private.h"
#include <host/enhancements.h>
#include "main/sysmenu.h"

// Dialog text state, reset for every window.

s32 s_DialogRow;
s32 s_DialogBytesRead;

// These four are unused in the original.
RECT g_MenuGridRect = {0, 20, 160, 120};
DVECTOR g_MenuGridSize = {2, 1};
DVECTOR g_MenuGridMargin = {6, 6};
DVECTOR g_MenuGridStep = {1, 1};

u8 g_MenuColors[NUM_MENU_COLOR] = {0, 88, 176, 0, 0, 128, 0, 0, 80, 0, 0, 32};
s32 s_TimerDivisors[4] = {600, 60, 10, 1}; // tens and units of minutes and seconds
s32 g_DigitDivisors[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
s16 s_DialogColor = TEXT_WHITE;
s16 s_DialogBlink = 0;
s16 s_DialogRainbow = 0;
s16 s_DialogFrame = 0;     // animates blinking and rainbow text
s16 s_DialogCharsLeft = 0; // characters still to draw while the text is typed out
s32 s_DialogSemiTrans = 0;
s32 s_DialogFixedPitch = 0;
s32 g_MenuWindowSemiTrans = 0;

static u8 s_SavedMenuColors[NUM_MENU_COLOR];

// Unused in the original.
static void SysMenuDrawTexturePreview(void) {
    SetPolyFT4(g_PolyPtr.ft4);
    SetShadeTex(g_PolyPtr.ft4, 1);
    g_PolyPtr.ft4->x0 = 0;
    g_PolyPtr.ft4->y0 = 5;
    g_PolyPtr.ft4->x1 = 64;
    g_PolyPtr.ft4->y1 = 5;
    g_PolyPtr.ft4->x2 = 0;
    g_PolyPtr.ft4->y2 = 69;
    g_PolyPtr.ft4->x3 = 64;
    g_PolyPtr.ft4->y3 = 69;
    g_PolyPtr.ft4->u0 = 0;
    g_PolyPtr.ft4->v0 = 0;
    g_PolyPtr.ft4->u1 = 128;
    g_PolyPtr.ft4->v1 = 0;
    g_PolyPtr.ft4->u2 = 0;
    g_PolyPtr.ft4->v2 = 128;
    g_PolyPtr.ft4->u3 = 128;
    g_PolyPtr.ft4->v3 = 128;
    g_PolyPtr.ft4->clut = GetClut(0, 510);
    g_PolyPtr.ft4->tpage = GetTPage(1, 0, 832, 0);
    AddPrim(g_CurrentOT, g_PolyPtr.ft4);
    g_PolyPtr.ft4++;
}

void SysMenuDrawAvatar(x, y, w, h, u, v, tw, th, clut, semiTrans)
s16 x;
s16 y;
s16 w;
s16 h;
u16 u;
u16 v;
u16 tw;
u16 th;
s16 clut;
s16 semiTrans;
{
    SetPolyFT4(g_PolyPtr.ft4);
    SetShadeTex(g_PolyPtr.ft4, 1);
    if (semiTrans) {
        SetSemiTrans(g_PolyPtr.ft4, 1);
    }
    g_PolyPtr.ft4->x0 = x;
    g_PolyPtr.ft4->y0 = y;
    g_PolyPtr.ft4->x1 = x + w;
    g_PolyPtr.ft4->y1 = y;
    g_PolyPtr.ft4->x2 = x;
    g_PolyPtr.ft4->y2 = y + h;
    g_PolyPtr.ft4->x3 = x + w;
    g_PolyPtr.ft4->y3 = y + h;
    g_PolyPtr.ft4->u0 = u;
    g_PolyPtr.ft4->v0 = v;
    g_PolyPtr.ft4->u1 = u + tw;
    g_PolyPtr.ft4->v1 = v;
    g_PolyPtr.ft4->u2 = u;
    g_PolyPtr.ft4->v2 = v + th;
    g_PolyPtr.ft4->u3 = u + tw;
    g_PolyPtr.ft4->v3 = v + th;
    g_PolyPtr.ft4->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + clut);
    g_PolyPtr.ft4->tpage = GetTPage(1, 0, MENU_TPAGE_X, MENU_TPAGE_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.ft4);
    g_PolyPtr.ft4++;
}

// Like SysMenuDrawAvatar, but from the texture page at (832, 256) and the CLUTs at x 384.
void SysMenuDrawAvatar2(x, y, w, h, u, v, tw, th, clut, semiTrans)
s16 x;
s16 y;
s16 w;
s16 h;
u16 u;
u16 v;
u16 tw;
u16 th;
s16 clut;
s16 semiTrans;
{
    SetPolyFT4(g_PolyPtr.ft4);
    SetShadeTex(g_PolyPtr.ft4, 1);
    if (semiTrans) {
        SetSemiTrans(g_PolyPtr.ft4, 1);
    }
    g_PolyPtr.ft4->x0 = x;
    g_PolyPtr.ft4->y0 = y;
    g_PolyPtr.ft4->x1 = x + w;
    g_PolyPtr.ft4->y1 = y;
    g_PolyPtr.ft4->x2 = x;
    g_PolyPtr.ft4->y2 = y + h;
    g_PolyPtr.ft4->x3 = x + w;
    g_PolyPtr.ft4->y3 = y + h;
    g_PolyPtr.ft4->u0 = u;
    g_PolyPtr.ft4->v0 = v;
    g_PolyPtr.ft4->u1 = u + tw;
    g_PolyPtr.ft4->v1 = v;
    g_PolyPtr.ft4->u2 = u;
    g_PolyPtr.ft4->v2 = v + th;
    g_PolyPtr.ft4->u3 = u + tw;
    g_PolyPtr.ft4->v3 = v + th;
    g_PolyPtr.ft4->clut = GetClut(384, clut);
    g_PolyPtr.ft4->tpage = GetTPage(1, 0, 832, 256);
    AddPrim(g_CurrentOT, g_PolyPtr.ft4);
    g_PolyPtr.ft4++;
}

// Unused in the original.
static void SysMenuDrawYellowDot(s16 x, s16 y) {
    SetTile1(g_PolyPtr.tile1);
    g_PolyPtr.tile1->x0 = x;
    g_PolyPtr.tile1->y0 = y;
    g_PolyPtr.tile1->r0 = 0xFF;
    g_PolyPtr.tile1->g0 = 0xFF;
    g_PolyPtr.tile1->b0 = 0;
    AddPrim(g_CurrentOT, g_PolyPtr.tile1);
    g_PolyPtr.tile1++;
}

void SysMenuDrawHorizontalLine(x0, x1, y, color)
s16 x0;
s16 x1;
s16 y;
s32 color;
{
    SetLineF2(g_PolyPtr.linef2);
    g_PolyPtr.linef2->r0 = color >> 16;
    g_PolyPtr.linef2->g0 = color >> 8;
    g_PolyPtr.linef2->b0 = color;
    g_PolyPtr.linef2->x0 = x0;
    g_PolyPtr.linef2->y0 = y;
    g_PolyPtr.linef2->x1 = x1;
    g_PolyPtr.linef2->y1 = y;
    AddPrim(g_CurrentOT, g_PolyPtr.linef2);
    g_PolyPtr.linef2++;
}

// Unused in the original.
static void SysMenuDrawLine(s16 x0, s16 y0, s16 x1, s16 y1, s16 isYellow) {
    if (isYellow) {
        SetLineF2(g_PolyPtr.linef2);
        g_PolyPtr.linef2->r0 = 0xFF;
        g_PolyPtr.linef2->g0 = 0xFF;
        g_PolyPtr.linef2->b0 = 0;
    } else {
        SetLineF2(g_PolyPtr.linef2);
        g_PolyPtr.linef2->r0 = 0x80;
        g_PolyPtr.linef2->g0 = 0x80;
        g_PolyPtr.linef2->b0 = 0x80;
    }
    g_PolyPtr.linef2->x0 = x0;
    g_PolyPtr.linef2->y0 = y0;
    g_PolyPtr.linef2->x1 = x1;
    g_PolyPtr.linef2->y1 = y1;
    AddPrim(g_CurrentOT, g_PolyPtr.linef2);
    g_PolyPtr.linef2++;
}

#define DIALOG_TEXT_X 8

// Draws dialog text and returns the y of its last line.
#ifdef MENU_LOCALIZED
#include "../../retail/main/dialog.inc"
#else
static s16 SysMenuDrawDialogString(x, y, maxX, str)
s16 x;
s16 y;
s16 maxX;
u8* str;
{
    RECT rect;
    s16 i;
    s16 pos;
    s16 clutX;
    s16 tpageX;
    s16 page;
    s16 clutY;
    u8 u;
    s16 ch;
    u8 c;
    u8 v;

    pos = 0;
    for (i = 0; i < 256; i++, pos++) {
        c = *str;
        if (s_DialogCharsLeft == 0 || c == TEXT_END || (c >= TEXT_PAGE_END && c <= TEXT_PAGE_END2)) {
            break;
        }
        clutX = 0;
        if (c == TEXT_NEWLINE) {
            x = DIALOG_TEXT_X;
            y += DIALOG_LINE_HEIGHT;
            s_DialogRow++;
            s_DialogBytesRead++;
            str++;
            continue;
        }
        tpageX = 0;
        switch (c) {
        case TEXT_FONT_PAGE1:
            str++;
            v = FONT_PAGE_V;
            page = FONT_PAGE1_GLYPHS;
            s_DialogBytesRead++;
            break;
        case TEXT_FONT_PAGE2:
            str++;
            v = 0;
            clutX = 16;
            page = FONT_PAGE2_GLYPHS;
            s_DialogBytesRead++;
            break;
        case TEXT_FONT_PAGE3:
            str++;
            v = FONT_PAGE_V;
            clutX = 16;
            page = FONT_PAGE3_GLYPHS;
            s_DialogBytesRead++;
            break;
        case TEXT_FONT_PAGE4:
            str++;
            v = FONT_PAGE_V;
            page = FONT_PAGE4_GLYPHS;
            tpageX = FONT_TPAGE2_DX;
            s_DialogBytesRead++;
            break;
        case TEXT_FONT_PAGE5:
            str++;
            s_DialogBytesRead++;
            if (*str < TEXT_ATTR_COLOR) {
                v = FONT_PAGE_V;
                clutX = 16;
                page = FONT_PAGE5_GLYPHS;
                tpageX = FONT_TPAGE2_DX;
                break;
            }
            s_DialogBytesRead++;
            if (*str < TEXT_ATTR_BLINK) {
                s_DialogColor = *str - TEXT_ATTR_COLOR;
                str++;
                continue;
            }
            if (*str == TEXT_ATTR_BLINK) {
                s_DialogBlink ^= 1;
                str++;
                continue;
            }
            if (*str == TEXT_ATTR_RAINBOW) {
                s_DialogRainbow ^= 1;
                str++;
                continue;
            }
            if (*str == TEXT_ATTR_FIXED_PITCH) {
                s_DialogFixedPitch ^= 1;
                str++;
                continue;
            }
            break;
        default:
            if (c >= TEXT_BUTTON && c <= TEXT_BUTTON + 3) {
                setSprt(g_PolyPtr.sprt);
                SetShadeTex(g_PolyPtr.sprt, 1);
                if (s_DialogSemiTrans) {
                    SetSemiTrans(g_PolyPtr.sprt, 1);
                }
                g_PolyPtr.sprt->x0 = x;
                g_PolyPtr.sprt->y0 = y - 2;
                switch (*str - TEXT_BUTTON) {
                case 0:
                    g_PolyPtr.sprt->u0 = 96;
                    g_PolyPtr.sprt->v0 = 64;
                    break;
                case 1:
                    g_PolyPtr.sprt->u0 = 144;
                    g_PolyPtr.sprt->v0 = 64;
                    break;
                case 2:
                    g_PolyPtr.sprt->u0 = 128;
                    g_PolyPtr.sprt->v0 = 64;
                    break;
                case 3:
                    g_PolyPtr.sprt->u0 = 112;
                    g_PolyPtr.sprt->v0 = 64;
                    break;
                }
                g_PolyPtr.sprt->w = 16;
                g_PolyPtr.sprt->h = 16;
                g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 10);
                str++;
                AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
                rect.x = 0;
                rect.y = 0;
                rect.w = 256;
                rect.h = 256;
                s_DialogCharsLeft--;
                SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
                x += 16;
                s_DialogBytesRead++;
                continue;
            }
            page = 0;
            v = 0;
            break;
        }
        if (!s_DialogBlink) {
            if (s_DialogRainbow) {
                clutY = (((s_DialogFrame >> 2) - pos) & 7) | FONT_CLUT_Y;
            } else {
                clutY = s_DialogColor + FONT_CLUT_Y;
            }
        } else if (s_DialogRainbow) {
            clutY = (((s_DialogFrame >> 2) - pos) & 7) | FONT_CLUT_Y;
        } else if ((s_DialogFrame >> 2) & 1) {
            clutY = s_DialogColor + FONT_CLUT_Y;
        } else {
            if (s_DialogColor == TEXT_GREY) {
                // Bug: str does not advance, so the rest of the text is missing in the dark phase.
                x += clutX;
                continue;
            }
            clutY = FONT_CLUT_Y;
        }
        ch = *str;
        u = ch % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
        v += ch / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
        if (x + (FONT_LEFT(g_FontWidths[ch + page]) + FONT_ADVANCE(g_FontWidths[ch + page])) > maxX) {
            x = DIALOG_TEXT_X;
            y += DIALOG_LINE_HEIGHT;
            s_DialogRow++;
        }
        if (!s_DialogFixedPitch) {
            x += FONT_LEFT(g_FontWidths[ch + page]);
        }
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        if (s_DialogSemiTrans) {
            SetSemiTrans(g_PolyPtr.sprt, 1);
        }
        g_PolyPtr.sprt->x0 = x;
        g_PolyPtr.sprt->y0 = y;
        g_PolyPtr.sprt->u0 = u;
        g_PolyPtr.sprt->v0 = v;
        g_PolyPtr.sprt->w = FONT_GLYPH_SIZE;
        g_PolyPtr.sprt->h = FONT_GLYPH_SIZE;
        g_PolyPtr.sprt->clut = GetClut(clutX + MENU_CLUT_X, clutY);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
        if (page == 0 && clutX == 0 && clutY == FONT_CLUT_Y + TEXT_WHITE) {
            HostHdFontTagGlyph(g_CurrentOT, ch);
        }
        if (!s_DialogFixedPitch) {
            x += FONT_ADVANCE(g_FontWidths[ch + page]);
        } else {
            x += 13;
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 256;
        rect.h = 256;
        s_DialogCharsLeft--;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, tpageX + FONT_TPAGE_X, MENU_TPAGE_Y), &rect);
        str++;
        s_DialogBytesRead++;
    }
    return y;
}
#endif

void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h) {
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

void SysMenuMoveWindowRect(MenuRect* rect, s32 dx, s32 dy) {
    rect->x = rect->x + dx;
    rect->y = rect->y + dy;
}

void SysMenuCopyWindowRect(MenuRect* rect, MenuRect* src) {
    rect->x = src->x;
    rect->y = src->y;
    rect->w = src->w;
    rect->h = src->h;
}

void SysMenuStoreWindowColor(void) {
    s32 i;
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        s_SavedMenuColors[i] = g_MenuColors[i];
    }
}

void SysMenuRestoreWindowColor(void) {
    s32 i;
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        g_MenuColors[i] = s_SavedMenuColors[i];
    }
}

// Four corners x RGB.
void MENU_SetWindowColors(u8* menuColors) {
    s32 i;
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        g_MenuColors[i] = *menuColors++;
    }
}

void SysMenuDrawColoredRect(RECT* rect, u8 r, u8 g, u8 b) {
    setTile(g_PolyPtr.tile);
    SetShadeTex(g_PolyPtr.tile, 1);
    g_PolyPtr.tile->x0 = rect->x;
    g_PolyPtr.tile->y0 = rect->y;
    g_PolyPtr.tile->w = rect->w;
    g_PolyPtr.tile->h = rect->h;
    g_PolyPtr.tile->r0 = r;
    g_PolyPtr.tile->g0 = g;
    g_PolyPtr.tile->b0 = b;
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
}

void SysMenuDrawWindow(MenuRect* window) {
    RECT rect;
    s32 w;
    s32 h;
    s32 x;
    s32 y;

    if (window->w >= 9) {
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        setXY0(g_PolyPtr.sprt, window->x + 4, window->y);
        setWH(g_PolyPtr.sprt, window->w - 8, 4);
        setUV0(g_PolyPtr.sprt, 0, 0);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);

        rect.x = 0;
        rect.y = 224;
        rect.w = 16;
        rect.h = 16;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);

        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        setXY0(g_PolyPtr.sprt, window->x + 4, (window->y + window->h) - 4);
        setWH(g_PolyPtr.sprt, window->w - 8, 4);
        setUV0(g_PolyPtr.sprt, 0, 12);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);

        rect.x = 16;
        rect.y = 232;
        rect.w = 16;
        rect.h = 16;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
    }
    if (window->h >= 9) {
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        setXY0(g_PolyPtr.sprt, (window->x + window->w) - 4, window->y + 4);
        setWH(g_PolyPtr.sprt, 4, window->h - 8);
        setUV0(g_PolyPtr.sprt, 12, 0);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);

        rect.x = 16;
        rect.y = 240;
        rect.w = 16;
        rect.h = 16;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);

        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        setXY0(g_PolyPtr.sprt, window->x, window->y + 4);
        setWH(g_PolyPtr.sprt, 4, window->h - 8);
        setUV0(g_PolyPtr.sprt, 0, 0);
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);

        rect.x = 0;
        rect.y = 240;
        rect.w = 16;
        rect.h = 16;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
    }
    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, window->x, window->y);
    setUV0(g_PolyPtr.sprt, 0, 232);
    setWH(g_PolyPtr.sprt, 4, 4);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;

    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, (window->x + window->w) - 4, window->y);
    setUV0(g_PolyPtr.sprt, 12, 232);
    setWH(g_PolyPtr.sprt, 4, 4);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;

    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, window->x, (window->y + window->h) - 4);
    setUV0(g_PolyPtr.sprt, 16, 228);
    setWH(g_PolyPtr.sprt, 4, 4);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;

    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    setXY0(g_PolyPtr.sprt, (window->x + window->w) - 4, (window->y + window->h) - 4);
    setUV0(g_PolyPtr.sprt, 28, 228);
    setWH(g_PolyPtr.sprt, 4, 4);
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt);
    g_PolyPtr.sprt++;

    rect.x = 0;
    rect.y = 0;
    rect.w = 256;
    rect.h = 256;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);

    if (window->w >= 7 && window->h >= 7) {
        w = window->w - 6;
        h = window->h - 6;
        x = window->x + 3;
        y = window->y + 3;
        setPolyG4(g_PolyPtr.polyg4);
        if (g_MenuWindowSemiTrans) {
            SetSemiTrans(g_PolyPtr.polyg4, 1);
        }
        setXY4(g_PolyPtr.polyg4, x, y, x + w, y, x, y + h, x + w, y + h);
        setRGB0(g_PolyPtr.polyg4, g_MenuColors[0], g_MenuColors[1], g_MenuColors[2]);
        setRGB1(g_PolyPtr.polyg4, g_MenuColors[3], g_MenuColors[4], g_MenuColors[5]);
        setRGB2(g_PolyPtr.polyg4, g_MenuColors[6], g_MenuColors[7], g_MenuColors[8]);
        setRGB3(g_PolyPtr.polyg4, g_MenuColors[9], g_MenuColors[10], g_MenuColors[11]);
        AddPrim(g_CurrentOT, g_PolyPtr.polyg4++);
        rect.x = 96;
        rect.y = 224;
        rect.w = 32;
        rect.h = 32;
        SysMenuSetDrawMode(0, 1, GetTPage(0, 0, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
    }
}

// Pointing hand.
void SysMenuDrawCursor(x, y)
s16 x;
s16 y;
{
    RECT rect;

    setSprt(g_PolyPtr.sprt);
    SetSemiTrans(g_PolyPtr.sprt, 1);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = x;
    g_PolyPtr.sprt->y0 = y;
    g_PolyPtr.sprt->u0 = 224;
    g_PolyPtr.sprt->v0 = 8;
    g_PolyPtr.sprt->w = 24;
    g_PolyPtr.sprt->h = 16;
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
    rect.x = 0;
    rect.y = 0;
    rect.w = 255;
    rect.h = 255;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 2, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
}

// Draws a countdown as mm:ss, the colon blinking every second.
void SysMenuDrawDialogTimer(s32 x, s32 y, s32 t) {
    RECT rect;
    s32 i;
    s32 d;

    setSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = x + 32;
    g_PolyPtr.sprt->y0 = y;
    g_PolyPtr.sprt->u0 = (t & 1) ? 168 : 160;
    g_PolyPtr.sprt->v0 = 80;
    g_PolyPtr.sprt->w = 8;
    g_PolyPtr.sprt->h = 21;
    g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 12);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
    if (t >= 6000) {
        t = 5999;
    }
    for (i = 0; i < 4; i++) {
        d = t / s_TimerDivisors[i];
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        g_PolyPtr.sprt->x0 = x;
        g_PolyPtr.sprt->y0 = y;
        g_PolyPtr.sprt->u0 = (d % 5) * 16 - 80;
        g_PolyPtr.sprt->v0 = d >= 5 ? 104 : 80;
        g_PolyPtr.sprt->w = 16;
        g_PolyPtr.sprt->h = 21;
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 12);
        AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
        if (i == 1) {
            x += 8;
        }
        x += 16;
        t %= s_TimerDivisors[i];
    }
    rect.x = 0;
    rect.y = 0;
    rect.w = 255;
    rect.h = 255;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
}

static void SysMenuDrawDialogDigits(x, y, n, len)
s32 x;
s32 y;
s32 n;
s32 len;
{
    RECT rect;
    s32 i;
    s32 uv;

    for (i = 0; i < 8; i++) {
        uv = n / g_DigitDivisors[i];
        setSprt(g_PolyPtr.sprt);
        SetShadeTex(g_PolyPtr.sprt, 1);
        g_PolyPtr.sprt->x0 = x;
        g_PolyPtr.sprt->y0 = y;
        g_PolyPtr.sprt->u0 = (uv % 5) * 16 - 80;
        g_PolyPtr.sprt->v0 = uv >= 5 ? 104 : 80;
        g_PolyPtr.sprt->w = 16;
        g_PolyPtr.sprt->h = 21;
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 12);
        if (len >= 8 - i) {
            x += 16;
            AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
        }
        n %= g_DigitDivisors[i];
    }
    rect.x = 0;
    rect.y = 0;
    rect.w = 255;
    rect.h = 255;
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
}

// Draws the open field windows: text first, then the frame behind it, each in its own draw environment.
// Declared s32 (not void) to match original codegen.
s32 SystemMenuDrawDialog(windows, count, ot, buffer)
WindowData* windows;
s16 count;
OT_TYPE* ot;
s16 buffer;
{
    DRAWENV env;
    MenuRect rect;
    s16 i;
    s32 x;
    s32 y;
    s32 lastLineY;
    s16 half;

#ifdef MENU_LOCALIZED
    g_MenuDrawModePerString = 1;
#else
    g_MenuDrawModePerString = 0;
#endif
    s_DialogFrame++;
    SysMenuSetOtag(ot);
    SysMenuSetPoly(g_MenuPolyBuffers[buffer]);
    for (i = 0; i < count; i++) {
        if (windows[i].state) {
            s_DialogFixedPitch = 0;
            s_DialogRow = 0;
            s_DialogBytesRead = 0;
            if (windows[i].pointerEnabled) {
                SysMenuDrawCursor(windows[i].pointerX, windows[i].pointerY);
            }
            switch (windows[i].numDisplayType) {
            case WNDT_CLOCK:
                SysMenuDrawDialogTimer(windows[i].numDisplayX, windows[i].numDisplayY, Savemap.countdown_timer_seconds);
                break;
            case WNDT_NUMERICAL:
                // The display mode is passed but ignored.
                SysMenuDrawDialogDigits(windows[i].numDisplayX, windows[i].numDisplayY, windows[i].numDisplayValue,
                                        windows[i].numDisplayLength, windows[i].numDisplayMode);
                break;
            }
            {
                u8 style = windows[i].style;

                s_DialogColor = TEXT_WHITE;
                s_DialogRainbow = 0;
                s_DialogBlink = 0;
                s_DialogSemiTrans = (style >> 2) & 1; // style bit 2: semi-transparent text
                s_DialogCharsLeft = windows[i].stringLength;
                lastLineY = SysMenuDrawDialogString(DIALOG_TEXT_X, windows[i].textScrollY + 6, windows[i].width - 3,
                                                    windows[i].text);
            }
            if (windows[i].height - 3 < lastLineY + DIALOG_LINE_HEIGHT) {
                windows[i].isFull = 1;
            } else {
                windows[i].isFull = 0;
            }
            // text is clipped to the part of the window that is open
            x = windows[i].x;
            y = windows[i].y;
            if (buffer != 0) {
                y += 8;
            } else {
                y += 240;
            }
            SetDefDrawEnv(&env, x, y, windows[i].width, windows[i].height);
            env.isbg = 0;
            env.dfe = 1;
            half = (windows[i].width >> 1) + 3;
            env.clip.x = windows[i].x + half - (windows[i].currentWidth >> 1);
            half = windows[i].height >> 1;
            env.clip.y = windows[i].y + (s16)(buffer != 0 ? half + 11 : half + 243) - (windows[i].currentHeight >> 1);
            env.clip.w = windows[i].currentWidth - 6;
            env.clip.h = windows[i].currentHeight - 6;
            env.tpage = MENU_TPAGE(2);
            SetDrawEnv(g_PolyPtr.dr_env, &env);
            AddPrim(ot, g_PolyPtr.dr_env);
            g_PolyPtr.dr_env++;
            if (windows[i].style & WSTYLE_TRANS_BACKGROUND) {
                g_MenuWindowSemiTrans = 1;
            } else {
                g_MenuWindowSemiTrans = 0;
            }
            if (!(windows[i].style & WSTYLE_BACKGROUND_BORDER_OFF)) {
                if (windows[i].width != windows[i].currentWidth || windows[i].height != windows[i].currentHeight) {
                    SysMenuSetWindowRect(&rect, (windows[i].width >> 1) - (windows[i].currentWidth >> 1),
                                         (windows[i].height >> 1) - (windows[i].currentHeight >> 1),
                                         windows[i].currentWidth, windows[i].currentHeight);
                    SysMenuDrawWindow(&rect);
                } else {
                    SysMenuSetWindowRect(&rect, 0, 0, windows[i].width, windows[i].height);
                    SysMenuDrawWindow(&rect);
                }
            }
            x = windows[i].x;
            y = windows[i].y;
            if (buffer != 0) {
                y += 8;
            } else {
                y += 240;
            }
            SetDefDrawEnv(&env, x, y, windows[i].width, windows[i].height);
            env.isbg = 0;
            env.dfe = 1;
            env.tpage = MENU_TPAGE(2);
            SetDrawEnv(g_PolyPtr.dr_env, &env);
            AddPrim(ot, g_PolyPtr.dr_env);
            g_MenuWindowSemiTrans = 0;
            g_PolyPtr.dr_env++;
            windows[i].stringByteLength = s_DialogBytesRead;
            windows[i].currentRow = s_DialogRow;
        }
    }
    return 0;
}
