// The localized renderer switches texture pages per string, except for button glyphs.
static s16 SysMenuDrawDialogString(x, y, maxX, str)
s16 x;
s16 y;
s16 maxX;
u8* str;
{
    RECT rect;
    u8 c;
    s32 clutX;
    s16 ch;
    s16 clutY;
    s16 i;
    s16 page;
    s16 v;
    u16 pos;
    s16 u;

    pos = 0;
    for (i = 0; i < 1024; i++, pos++) {
        c = *str;
        if (s_DialogCharsLeft == 0 || c == TEXT_END || c == TEXT_PAGE_END || c == TEXT_PAGE_END2) {
            break;
        }

        if (c == TEXT_NEWLINE) {
            x = DIALOG_TEXT_X;
            y += DIALOG_LINE_HEIGHT;
            str++;
            s_DialogRow++;
            s_DialogBytesRead++;
        } else {
            clutX = 0;
            switch (c) {
            case TEXT_FONT_PAGE1:
                s_DialogBytesRead++;
                str++;
                v = FONT_PAGE_V;
                page = FONT_PAGE1_GLYPHS;
                break;
            case TEXT_FONT_PAGE2:
                s_DialogBytesRead++;
                str++;
                v = 0;
                clutX = 16;
                page = FONT_PAGE2_GLYPHS;
                break;
            case TEXT_FONT_PAGE3:
                s_DialogBytesRead++;
                str++;
                v = FONT_PAGE_V;
                clutX = 16;
                page = FONT_PAGE3_GLYPHS;
                break;
            case TEXT_FONT_PAGE4:
                s_DialogBytesRead++;
                str++;
                v = FONT_PAGE_V;
                page = FONT_PAGE4_GLYPHS;
                break;
            case TEXT_FONT_PAGE5:
                s_DialogBytesRead++;
                str++;
                if (*str < TEXT_ATTR_COLOR) {
                    v = FONT_PAGE_V;
                    clutX = 16;
                    page = FONT_PAGE5_GLYPHS;
                    break;
                }
                s_DialogBytesRead++;
                if (*str < TEXT_ATTR_BLINK) {
                    s_DialogColor = *str++ - TEXT_ATTR_COLOR;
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
                    setRECT(&rect, 0, 0, 256, 256);
                    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, FONT_TPAGE_X, MENU_TPAGE_Y), &rect);

                    setSprt(g_PolyPtr.sprt);
                    SetShadeTex(g_PolyPtr.sprt, 1);
                    if (s_DialogSemiTrans != 0) {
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
                    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
                    str++;

                    setRECT(&rect, 0, 0, 256, 256);
                    s_DialogCharsLeft--;
                    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
                    s_DialogBytesRead++;
                    x += 16;
                    continue;
                }
                page = 0;
                v = 0;
                break;
            }

            if (s_DialogBlink == 0) {
                if (s_DialogRainbow == 0) {
                    clutY = s_DialogColor + FONT_CLUT_Y;
                } else {
                    clutY = (((s_DialogFrame >> 2) - pos) & 7) | FONT_CLUT_Y;
                }
            } else {
                if (s_DialogRainbow) {
                    clutY = (((s_DialogFrame >> 2) - pos) & 7) | FONT_CLUT_Y;
                } else if (((s_DialogFrame >> 2) & 1) != 0) {
                    clutY = s_DialogColor + FONT_CLUT_Y;
                } else {
                    if (s_DialogColor == 0) {
                        // Bug: str does not advance, so the rest of the text is missing in the dark phase.
                        x += clutX;
                        continue;
                    }
                    clutY = FONT_CLUT_Y;
                }
            }

            ch = *str;
            u = FONT_GLYPH_SIZE * (ch % FONT_GLYPHS_PER_ROW);
            v += FONT_GLYPH_SIZE * (ch / FONT_GLYPHS_PER_ROW);
            if (x + (FONT_LEFT(g_FontWidths[ch + page]) + FONT_ADVANCE(g_FontWidths[ch + page])) > maxX) {
                x = DIALOG_TEXT_X;
                y += DIALOG_LINE_HEIGHT;
                s_DialogRow++;
            }
            if (s_DialogFixedPitch == 0) {
                x += FONT_LEFT(g_FontWidths[ch + page]);
            }

            setSprt(g_PolyPtr.sprt);
            SetShadeTex(g_PolyPtr.sprt, 1);
            if (s_DialogSemiTrans != 0) {
                SetSemiTrans(g_PolyPtr.sprt, 1);
            }
            g_PolyPtr.sprt->x0 = x;
            g_PolyPtr.sprt->y0 = y;
            g_PolyPtr.sprt->u0 = u;
            g_PolyPtr.sprt->v0 = v;
            g_PolyPtr.sprt->w = FONT_GLYPH_SIZE;
            g_PolyPtr.sprt->h = FONT_GLYPH_SIZE;
            // A cast alone lets GCC fold away the signed halfword extension.
            g_PolyPtr.sprt->clut = GetClut((clutX << 16 >> 16) | MENU_CLUT_X, clutY);
            AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
            if (page == 0 && clutX == 0 && clutY == FONT_CLUT_Y + TEXT_WHITE) {
                HostHdFontTagGlyph(g_CurrentOT, ch);
            }

            if (s_DialogFixedPitch == 0) {
                x += FONT_ADVANCE(g_FontWidths[ch + page]);
            } else {
                x += 13;
            }
            str++;
            s_DialogCharsLeft--;
            s_DialogBytesRead++;
        }
    }

    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, FONT_TPAGE_X, MENU_TPAGE_Y), &rect);
    return y;
}
