//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"

// International omits the debugger, including its page buffers.
#ifndef NO_EVENT_DEBUGGER

// FieldDebugPage.state
enum { PAGE_SHOWN, PAGE_FREE, PAGE_HIDDEN };

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
    s16 nextRow;   // where AddStrNextDebugRow writes
    s16 cursorRow; // from 1; 0 = none, the row written last is marked
    char text[24][14];
    u8 rowColor[24];
    u8 state;
} FieldDebugPage; /* size = 0x17A */

static void FieldDebugPageSetCursorRow(s16 pageId, s16 row);
static void FieldDebugPageHide(s16 pageId);

// Next free primitives of the buffer being filled.
#define CUR_CHAR (&g_FieldDebugChars[g_FieldDebugRb][g_FieldDebugRChars])
#define CUR_LINE (&g_FieldDebugLines[g_FieldDebugRb][g_FieldDebugRLines])
#define CUR_TILE (&g_FieldDebugTiles[g_FieldDebugRb][g_FieldDebugRTiles])

char g_FieldDebugDigits[32];
char g_FieldDebugWordLabel[8];
FieldDebugPage g_FieldDebugPages[NUM_DEBUG_PAGES];
s16 g_FieldDebugRb;
SPRT_8 g_FieldDebugChars[2][344];
LINE_F3 g_FieldDebugLines[2][24];
TILE g_FieldDebugTiles[2][12];
DR_MODE g_FieldDebugModes[2][NUM_DEBUG_PAGES];
s16 g_FieldDebugRChars;
s16 g_FieldDebugRLines;
s16 g_FieldDebugRTiles;
s16 g_FieldDebugRDm;
OT_TYPE g_FieldDebugOt[2][NUM_DEBUG_PAGES + 1];
u16 g_FieldDebugCluts[8];
s16 g_FieldDebugTransp; // background of the pages: 1 = semi-transparent, 2 = opaque, 0 and 3 = none

void FieldDebugInitBuffers(void) {
    s32 unused[8]; // room in the stack frame
    s32 i;
    u16 tpage;

    for (i = 0; i < LEN(g_FieldDebugPages); i++) {
        g_FieldDebugPages[i].state = PAGE_FREE;
    }

    g_FieldDebugRedraw = 1;
    g_FieldDebugRb = 0;
    g_FieldDebugCurPage = DEBUG_PAGE_ERROR;
    g_FieldDebugTransp = 0;

    for (i = 0; i < LEN(g_FieldDebugChars[0]); i++) {
        setSprt8(&g_FieldDebugChars[0][i]);
        setSprt8(&g_FieldDebugChars[1][i]);
        setShadeTex(&g_FieldDebugChars[0][i], 1);
        setShadeTex(&g_FieldDebugChars[1][i], 1);
    }

    for (i = 0; i < LEN(g_FieldDebugCluts); i++) {
        g_FieldDebugCluts[i] = getClut(MENU_CLUT_X, MENU_CLUT_Y + 7 - i);
    }

    for (i = 0; i < LEN(g_FieldDebugTiles[0]); i++) {
        setTile(&g_FieldDebugTiles[0][i]);
        setTile(&g_FieldDebugTiles[1][i]);
        setSemiTrans(&g_FieldDebugTiles[0][i], 1);
        setSemiTrans(&g_FieldDebugTiles[1][i], 1);
    }

    for (i = 0; i < LEN(g_FieldDebugLines[0]); i++) {
        setLineF3(&g_FieldDebugLines[0][i]);
        setLineF3(&g_FieldDebugLines[1][i]);
    }

    tpage = getTPage(0, 0, MENU_TPAGE_X, MENU_TPAGE_Y);

    for (i = 0; i < LEN(g_FieldDebugModes[0]); i++) {
        SetDrawMode(&g_FieldDebugModes[0][i], 0, 0, tpage, NULL);
        SetDrawMode(&g_FieldDebugModes[1][i], 0, 0, tpage, NULL);
    }
}

void InitFieldDebugPages(void) {
    FieldDebugPageInit(DEBUG_PAGE_MENU, 108, 0, 108, 82);
    FieldDebugStringCopy(g_DebugText, "Authr:");
    FieldDebugStringConcat(g_DebugText, g_FieldScripts->author);
    AddStrNextDebugRow(DEBUG_PAGE_MENU, g_DebugText);
    FieldDebugStringCopy(g_DebugText, "Event:");
    FieldDebugStringConcat(g_DebugText, g_FieldScripts->name);
    AddStrNextDebugRow(DEBUG_PAGE_MENU, g_DebugText);
    AddStrNextDebugRow(DEBUG_PAGE_MENU, "  Go");
    AddStrNextDebugRow(DEBUG_PAGE_MENU, "  Stop");
    AddStrNextDebugRow(DEBUG_PAGE_MENU, "  Step");
    SetStrToDebugRow(DEBUG_PAGE_MENU, 5, "  Actor OFF");
    SetStrToDebugRow(DEBUG_PAGE_MENU, 6, "  Info  OFF");
    FieldDebugPageHide(DEBUG_PAGE_MENU);
    FieldDebugPageInit(DEBUG_PAGE_ACTOR, 108, 82, 108, 82);
    AddStrNextDebugRow(DEBUG_PAGE_ACTOR, g_FieldDebugActorLabel);
    FieldDebugPageHide(DEBUG_PAGE_ACTOR);
    FieldDebugPageInit(DEBUG_PAGE_WORD, 108, 164, 108, 92);
    AddStrNextDebugRow(DEBUG_PAGE_WORD, g_FieldDebugWordLabel);
    FieldDebugPageHide(DEBUG_PAGE_WORD);
    FieldDebugPageInit(DEBUG_PAGE_CTRL, 0, 0, 108, 202);
    AddStrNextDebugRow(DEBUG_PAGE_CTRL, g_FieldDebugActorLabel);
    FieldDebugPageHide(DEBUG_PAGE_CTRL);
    g_FieldDebugRunMode = DEBUG_RUN_GO;
    g_FieldDebugMenuCursor = 4;
    g_FieldDebugRowCount = 8;
    g_DebugActorFlags = 0;
    g_DebugLevel = 0;
    g_DebugStepRequest = 0;
    g_FieldDebugCurPage = DEBUG_PAGE_MENU;
    FieldDebugPageSetCursorRow(DEBUG_PAGE_MENU, 4);
}

// Nothing calls this function, nor FieldDebugPageAddPos, FieldDebugPageAddSize, FieldDebugPageIsRender,
// FieldDebugRender, AddColorStrNextDebugRow, FieldDebugPageFree, FieldDebugTranspSwitch, FieldDebugStringSize,
// FieldDebugStringPartCopy and FieldDebugIntToString. So the pages are never drawn.
s16 FieldDebugPageOpenFree(s16 x, s16 y, s16 width, s16 height) {
    s16 i;

    for (i = 0; i < LEN(g_FieldDebugPages); i++) {
        if (g_FieldDebugPages[i].state == PAGE_SHOWN) {
            continue;
        }
        FieldDebugPageSetPosSize(i, x, y, width, height);
        FieldDebugPageResetStrings(i);
        return i;
    }
    FieldDebugPageSetPosSize(0, x, y, width, height);
    FieldDebugPageResetStrings(0);
    return 0;
}

void FieldDebugPageInit(s16 pageId, s16 x, s16 y, s16 width, s16 height) {
    FieldDebugPageSetPosSize(pageId, x, y, width, height);
    if (g_FieldDebugPages[pageId].state != PAGE_HIDDEN) {
        FieldDebugPageResetStrings(pageId);
        return;
    }
    g_FieldDebugPages[pageId].state = PAGE_SHOWN;
    g_FieldDebugRedraw = 1;
}

void FieldDebugPageSetPosSize(s16 pageId, s16 x, s16 y, s16 width, s16 height) {
    g_FieldDebugPages[pageId].x = x;
    g_FieldDebugPages[pageId].y = y;
    g_FieldDebugPages[pageId].width = width;
    g_FieldDebugPages[pageId].height = height;
    g_FieldDebugRedraw = 1;
}

void FieldDebugPageAddPos(s16 pageId, s16 dx, s16 dy) {
    g_FieldDebugPages[pageId].x += dx;
    g_FieldDebugPages[pageId].y += dy;
    g_FieldDebugRedraw = 1;
}

void FieldDebugPageAddSize(s16 pageId, s16 dw, s16 dh) {
    g_FieldDebugPages[pageId].width += dw;
    g_FieldDebugPages[pageId].height += dh;
    g_FieldDebugRedraw = 1;
}

s32 FieldDebugPageIsRender(s16 pageId) { return g_FieldDebugPages[pageId].state == PAGE_SHOWN; }

void FieldDebugPageResetStrings(s16 pageId) {
    s32 i;

    for (i = 0; i < LEN(g_FieldDebugPages[pageId].rowColor); i++) {
        g_FieldDebugPages[pageId].text[i][0] = 0;
        g_FieldDebugPages[pageId].rowColor[i] = 0;
    }
    g_FieldDebugPages[pageId].r = 7;
    g_FieldDebugPages[pageId].g = 15;
    g_FieldDebugPages[pageId].b = 31;
    g_FieldDebugPages[pageId].cursorRow = 0;
    g_FieldDebugPages[pageId].nextRow = 0;
    g_FieldDebugPages[pageId].state = PAGE_SHOWN;
    g_FieldDebugRedraw = 1;
}

static void FieldDebugRenderClear(void) {
    g_FieldDebugRChars = 0;
    g_FieldDebugRTiles = 0;
    g_FieldDebugRLines = 0;
    g_FieldDebugRDm = 0;
    g_FieldDebugRb ^= 1;
}

void FieldDebugRender(OT_TYPE* ot) {
    s32 i;

    if (g_FieldDebugRedraw) {
        FieldDebugRenderClear();
        ClearOTag(g_FieldDebugOt[g_FieldDebugRb], LEN(g_FieldDebugOt[0]));
        for (i = 0; i < LEN(g_FieldDebugPages); i++) {
            if (g_FieldDebugPages[i].state == PAGE_SHOWN) {
                FieldDebugRenderPage(i);
            }
        }
        g_FieldDebugRedraw = 0;
    }
    addPrims(ot, &g_FieldDebugOt[g_FieldDebugRb][0], &g_FieldDebugOt[g_FieldDebugRb][NUM_DEBUG_PAGES]);
}

void FieldDebugRenderPage(s16 pageId) {
    s16 y;
    s16 i;

    if (g_FieldDebugRLines >= LEN(g_FieldDebugLines[0])) {
        return;
    }
    for (i = 0, y = g_FieldDebugPages[pageId].y + 2;
         y < g_FieldDebugPages[pageId].y + g_FieldDebugPages[pageId].height - 8; i++, y += 10) {
        FieldDebugRenderString(pageId, i, g_FieldDebugPages[pageId].text[i], g_FieldDebugPages[pageId].x + 2, y);
    }
    if (g_FieldDebugPages[pageId].cursorRow) {
        CUR_LINE->x0 = g_FieldDebugPages[pageId].x + 2;
        CUR_LINE->y0 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10 + 10;
        CUR_LINE->x1 = g_FieldDebugPages[pageId].x - 2 + g_FieldDebugPages[pageId].width;
        CUR_LINE->y1 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10 + 10;
        CUR_LINE->x2 = g_FieldDebugPages[pageId].x - 2 + g_FieldDebugPages[pageId].width;
        CUR_LINE->y2 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10;
        CUR_LINE->r0 = g_FieldDebugPages[pageId].r | 0x3F;
        CUR_LINE->g0 = g_FieldDebugPages[pageId].g >> 1;
        CUR_LINE->b0 = g_FieldDebugPages[pageId].b;
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_LINE);
        g_FieldDebugRLines++;

        CUR_LINE->x0 = g_FieldDebugPages[pageId].x + 2;
        CUR_LINE->y0 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10 + 10;
        CUR_LINE->x1 = g_FieldDebugPages[pageId].x + 2;
        CUR_LINE->y1 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10;
        CUR_LINE->x2 = g_FieldDebugPages[pageId].x - 2 + g_FieldDebugPages[pageId].width;
        CUR_LINE->y2 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10;
        CUR_LINE->r0 = (g_FieldDebugPages[pageId].r * 4) | 0x7F;
        CUR_LINE->g0 = g_FieldDebugPages[pageId].g | 0x3F;
        CUR_LINE->b0 = (g_FieldDebugPages[pageId].b * 2) | 0x3F;
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_LINE);
        g_FieldDebugRLines++;

        CUR_TILE->x0 = g_FieldDebugPages[pageId].x + 2;
        CUR_TILE->y0 = g_FieldDebugPages[pageId].y + (g_FieldDebugPages[pageId].cursorRow - 1) * 10;
        CUR_TILE->w = g_FieldDebugPages[pageId].width - 4;
        CUR_TILE->h = 10;
        CUR_TILE->r0 = (g_FieldDebugPages[pageId].r * 2) | 0x7F;
        CUR_TILE->g0 = g_FieldDebugPages[pageId].g >> 1;
        CUR_TILE->b0 = g_FieldDebugPages[pageId].b | 0x3F;
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_TILE);
        g_FieldDebugRTiles++;
    } else {
        if (g_FieldDebugPages[pageId].nextRow) {
            i = g_FieldDebugPages[pageId].nextRow - 1;
        } else {
            i = (g_FieldDebugPages[pageId].height + 2) / 10 - 1;
        }
        CUR_LINE->x0 = g_FieldDebugPages[pageId].x + 2;
        CUR_LINE->y0 = g_FieldDebugPages[pageId].y + i * 10 + 10;
        CUR_LINE->x1 = g_FieldDebugPages[pageId].x - 2 + g_FieldDebugPages[pageId].width;
        CUR_LINE->y1 = g_FieldDebugPages[pageId].y + i * 10 + 10;
        CUR_LINE->x2 = g_FieldDebugPages[pageId].x - 2 + g_FieldDebugPages[pageId].width;
        CUR_LINE->y2 = g_FieldDebugPages[pageId].y + i * 10;
        CUR_LINE->r0 = (g_FieldDebugPages[pageId].r >> 1) | 0x3F;
        CUR_LINE->g0 = (g_FieldDebugPages[pageId].g * 4) | 0x7F;
        CUR_LINE->b0 = g_FieldDebugPages[pageId].b | 0x3F;
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_LINE);
        g_FieldDebugRLines++;
    }
    CUR_LINE->x0 = g_FieldDebugPages[pageId].x;
    CUR_LINE->y0 = g_FieldDebugPages[pageId].y + g_FieldDebugPages[pageId].height;
    CUR_LINE->x1 = g_FieldDebugPages[pageId].x + g_FieldDebugPages[pageId].width;
    CUR_LINE->y1 = g_FieldDebugPages[pageId].y + g_FieldDebugPages[pageId].height;
    CUR_LINE->x2 = g_FieldDebugPages[pageId].x + g_FieldDebugPages[pageId].width;
    CUR_LINE->y2 = g_FieldDebugPages[pageId].y;
    if (pageId == g_FieldDebugCurPage) {
        CUR_LINE->r0 = g_FieldDebugPages[pageId].r >> 1;
        CUR_LINE->g0 = g_FieldDebugPages[pageId].g >> 1;
        CUR_LINE->b0 = g_FieldDebugPages[pageId].b >> 1;
    } else {
        CUR_LINE->r0 = g_FieldDebugPages[pageId].r;
        CUR_LINE->g0 = g_FieldDebugPages[pageId].g;
        CUR_LINE->b0 = g_FieldDebugPages[pageId].b;
    }
    addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_LINE);
    g_FieldDebugRLines++;

    CUR_LINE->x0 = g_FieldDebugPages[pageId].x;
    CUR_LINE->y0 = g_FieldDebugPages[pageId].y + g_FieldDebugPages[pageId].height;
    CUR_LINE->x1 = g_FieldDebugPages[pageId].x;
    CUR_LINE->y1 = g_FieldDebugPages[pageId].y;
    CUR_LINE->x2 = g_FieldDebugPages[pageId].x + g_FieldDebugPages[pageId].width;
    CUR_LINE->y2 = g_FieldDebugPages[pageId].y;
    if (pageId == g_FieldDebugCurPage) {
        CUR_LINE->r0 = (g_FieldDebugPages[pageId].r * 4) | 0x7F;
        CUR_LINE->g0 = (g_FieldDebugPages[pageId].g * 4) | 0x7F;
        CUR_LINE->b0 = (g_FieldDebugPages[pageId].b * 4) | 0x7F;
    } else {
        CUR_LINE->r0 = (g_FieldDebugPages[pageId].r * 2) | 0x3F;
        CUR_LINE->g0 = (g_FieldDebugPages[pageId].g * 2) | 0x3F;
        CUR_LINE->b0 = (g_FieldDebugPages[pageId].b * 2) | 0x3F;
    }
    addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_LINE);
    g_FieldDebugRLines++;

    CUR_TILE->x0 = g_FieldDebugPages[pageId].x;
    CUR_TILE->y0 = g_FieldDebugPages[pageId].y;
    CUR_TILE->w = g_FieldDebugPages[pageId].width;
    CUR_TILE->h = g_FieldDebugPages[pageId].height;
    if (pageId == g_FieldDebugCurPage) {
        CUR_TILE->r0 = g_FieldDebugPages[pageId].r * 2;
        CUR_TILE->g0 = g_FieldDebugPages[pageId].g * 2;
        CUR_TILE->b0 = g_FieldDebugPages[pageId].b * 2;
    } else {
        CUR_TILE->r0 = g_FieldDebugPages[pageId].r;
        CUR_TILE->g0 = g_FieldDebugPages[pageId].g;
        CUR_TILE->b0 = g_FieldDebugPages[pageId].b;
    }
    switch (g_FieldDebugTransp) {
    case 1:
        setSemiTrans(CUR_TILE, 1);
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_TILE);
        g_FieldDebugRTiles++;
        break;
    case 2:
        setSemiTrans(CUR_TILE, 0);
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_TILE);
        g_FieldDebugRTiles++;
        break;
    case 3:
        break;
    }
    addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], &g_FieldDebugModes[g_FieldDebugRb][g_FieldDebugRDm]);
    g_FieldDebugRDm++;
}

void FieldDebugRenderString(s16 pageId, s16 row, char* str, s32 x, s32 y) {
    s16 code;

    while (*str) {
        if (x > g_FieldDebugPages[pageId].x + g_FieldDebugPages[pageId].width - 8) {
            break;
        }
        if (g_FieldDebugRChars >= LEN(g_FieldDebugChars[0])) {
            break;
        }
        switch (*str) {
        case ' ':
            code = 0x3F;
            break;
        case ':':
            code = FONT_COLON;
            break;
        case '.':
            code = 0xB2;
            break;
        case '+':
            code = FONT_PLUS;
            break;
        case '/':
            code = 0xD4;
            break;
        case '-':
            code = 0xD0;
            break;
        case '*':
            code = 0xCF;
            break;
        case '!':
            code = 0xAE;
            break;
        case '?':
            code = 0xAF;
            break;
        case '=':
            code = 0xDA;
            break;
        case '#':
            code = 0xD6;
            break;
        case '>':
            code = 0xD9;
            break;
        default:
            if (*str < ':') {
                code = *str + 3;
            } else if (*str >= 'a') {
                code = *str + 0x53;
            } else {
                code = *str + 0x73;
            }
            break;
        }
        str++;
        setUV0(CUR_CHAR, (code & 0xF) * 8 - 128, ((code >> 1) & 0x78) - 128);
        setXY0(CUR_CHAR, x, y);
        g_FieldDebugChars[g_FieldDebugRb][g_FieldDebugRChars].clut =
            g_FieldDebugCluts[g_FieldDebugPages[pageId].rowColor[row]];
        addPrim(&g_FieldDebugOt[g_FieldDebugRb][pageId], CUR_CHAR);
        g_FieldDebugRChars++;
        x += 8;
    }
}

s32 AddStrNextDebugRow(s16 pageId, const char* msg) {
    FieldDebugStringCopy(g_FieldDebugPages[pageId].text[g_FieldDebugPages[pageId].nextRow], msg);
    g_FieldDebugPages[pageId].nextRow++;
    if (g_FieldDebugPages[pageId].nextRow > (g_FieldDebugPages[pageId].height - 8) / 10) {
        g_FieldDebugPages[pageId].nextRow = 0;
    }
    g_FieldDebugRedraw = 1;
    return 1;
}

s32 AddColorStrNextDebugRow(s32 pageId, const char* msg, u8 color) {
    s16 page;

    page = pageId;
    FieldDebugStringCopy(g_FieldDebugPages[page].text[g_FieldDebugPages[page].nextRow], msg);
    g_FieldDebugPages[page].rowColor[g_FieldDebugPages[page].nextRow] = color;
    g_FieldDebugPages[page].nextRow++;
    if (g_FieldDebugPages[page].nextRow > (g_FieldDebugPages[page].height - 8) / 10) {
        g_FieldDebugPages[page].nextRow = 0;
    }
    g_FieldDebugRedraw = 1;
    return 1;
}

s32 SetStrToDebugRow(s16 pageId, s16 row, const char* str) {
    FieldDebugStringCopy(g_FieldDebugPages[pageId].text[row], str);
    g_FieldDebugRedraw = 1;
    return 1;
}

s32 SetDebugStrRowColor(s16 pageId, s16 row, u8 color) {
    g_FieldDebugPages[pageId].rowColor[row] = color;
    return 1;
}

static void FieldDebugPageSetCursorRow(s16 pageId, s16 row) {
    g_FieldDebugPages[pageId].cursorRow = row;
    g_FieldDebugRedraw = 1;
}

void FieldDebugPageSetColor(s16 pageId, u8 r, u8 g, u8 b) {
    if (g_FieldDebugPages[pageId].state == PAGE_SHOWN) {
        g_FieldDebugPages[pageId].r = r;
        g_FieldDebugPages[pageId].g = g;
        g_FieldDebugPages[pageId].b = b;
        g_FieldDebugRedraw = 1;
    }
}

void FieldDebugPageFree(s16 pageId) {
    g_FieldDebugPages[pageId].state = PAGE_FREE;
    g_FieldDebugRedraw = 1;
}

static void FieldDebugPageHide(s16 pageId) {
    g_FieldDebugPages[pageId].state = PAGE_HIDDEN;
    g_FieldDebugRedraw = 1;
}

void FieldDebugTranspSwitch(void) { g_FieldDebugTransp = (g_FieldDebugTransp + 1) & 3; }

void FieldDebugStringCopy(char* dst, const char* src) {
    if (*src) {
        do {
            *dst++ = *src++;
        } while (*src != '\0');
    }
    *dst = '\0';
}

void FieldDebugStringConcat(char* dest, const char* src) {
    if (*dest != '\0') {
        while (*++dest != '\0') {
        }
    }
    if (*src != '\0') {
        do {
            *dest++ = *src++;
        } while (*src != '\0');
    }
    *dest = '\0';
}

s32 FieldDebugStringSize(char* src) {
    s32 len = 0;

    while (*src != '\0') {
        src++;
        len++;
    }
    return len;
}

void FieldDebugStringPartCopy(char* dst, char* src, s32 len) {
    s32 i;
    for (i = len - 1; i != -1; i--) {
        *dst = *src;
        src++;
        dst++;
    }
}

void FieldDebugStringHex1(s32 value, char* msgOut) {
    msgOut[1] = '\0';
    msgOut[0] = g_FieldDebugDigits[value & 0xF];
}

void FieldDebugStringHex2(s32 value, char* msgOut) {
    msgOut[2] = '\0';
    msgOut[0] = g_FieldDebugDigits[(value & 0xF0) >> 4];
    msgOut[1] = g_FieldDebugDigits[value & 0xF];
}

void FieldDebugStringHex4(s32 value, char* msgOut) {
    msgOut[4] = '\0';
    msgOut[0] = g_FieldDebugDigits[(value & 0xF000) >> 12];
    msgOut[1] = g_FieldDebugDigits[(value & 0xF00) >> 8];
    msgOut[2] = g_FieldDebugDigits[(value & 0xF0) >> 4];
    msgOut[3] = g_FieldDebugDigits[value & 0xF];
}

// Decimal, up to five digits, without leading zeroes.
void FieldDebugIntToString(s32 value, char* msgOut) {
    s32 started;
    s32 len;
    s32 div;
    s32 digit;

    started = 0;
    div = 10000;
    len = 0;
    for (; div > 1; div /= 10) {
        digit = value / div;
        if (started || digit) {
            started = 1;
            msgOut[len++] = g_FieldDebugDigits[digit];
        }
        value -= digit * div;
    }
    msgOut[len] = g_FieldDebugDigits[value];
    msgOut[len + 1] = '\0';
}

#endif // NO_EVENT_DEBUGGER
