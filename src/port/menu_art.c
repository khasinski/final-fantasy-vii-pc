#include "menu_art.h"
#include <game.h>
#include <host/disc.h>
#include <host/engine.h>
#include <main/sysmenu.h>
#include <stdlib.h>
#include <string.h>

#define VRAM_WIDTH 1024
#define VRAM_HEIGHT 512
#define NUM_FONT_WIDTHS 1304
#define BLOCK_HEADER 6 // of an archive: packed size, size, type
#define SHADE 0x99000000u

u32 g_MenuPicture[(MENU_HEIGHT + MENU_DIM_ROWS) * MENU_WIDTH];
static u16 s_Vram[VRAM_HEIGHT][VRAM_WIDTH]; // where the game has these pictures too
static u8 s_FontWidths[NUM_FONT_WIDTHS];

static u32 ReadU32(const u8* p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

// A block of a TIM: size, x, y, w, h and the pixels. Returns what follows it.
static const u8* LoadBlock(const u8* block) {
    u32 place = ReadU32(block + 4);
    u32 extent = ReadU32(block + 8);
    u32 x = place & 0xFFFF, y = place >> 16, w = extent & 0xFFFF, h = extent >> 16;
    u32 row;

    if (x + w <= VRAM_WIDTH && y + h <= VRAM_HEIGHT) {
        for (row = 0; row < h; row++) {
            memcpy(&s_Vram[y + row][x], block + 12 + row * w * 2, w * 2);
        }
    }
    return block + ReadU32(block);
}

static void LoadTim(const u8* tim) {
    const u8* block = tim + 8;

    if (tim[4] & 8) { // has a CLUT
        block = LoadBlock(block);
    }
    LoadBlock(block);
}

s32 MenuArtLoad(void) {
    u32 winSize = 0;
    s32 winLba = HostDiscFindFile("INIT/WINDOW.BIN;1", &winSize);
    u32 sectors;
    u8* file;
    u8* data;
    u8 raw[DISC_SECTOR_SIZE];
    u8* block;
    u32 i;
    s32 blocks = 0;

    if (winLba < 0 || winSize == 0 || g_GameEngine == NULL) {
        return 0;
    }
    sectors = (winSize + 2047) / 2048;
    file = calloc(sectors + 1, 2048);
    data = calloc(1, 0x40000);
    block = file;
    for (i = 0; i < sectors; i++) {
        if (!HostDiscReadSector(winLba + (s32)i, raw)) {
            break;
        }
        memcpy(file + i * 2048, raw + DISC_DATA_OFFSET, 2048);
    }
    while (i == sectors && block < file + winSize) {
        u32 packed = block[0] | block[1] << 8;
        s32 type = block[4] | block[5] << 8;

        if (packed == 0) {
            break;
        }
        g_GameEngine->unzip(block + BLOCK_HEADER, data);
        if (type == 0) {
            LoadTim(data);
        } else if (type == 1) {
            memcpy(s_FontWidths, data, sizeof(s_FontWidths));
        }
        block += packed + BLOCK_HEADER;
        blocks++;
    }
    free(file);
    free(data);
    return blocks > 1;
}

void MenuArtClear(void) {
    s32 i;

    memset(g_MenuPicture, 0, sizeof(g_MenuPicture));
    for (i = (MENU_HEIGHT + 1) * MENU_WIDTH; i < LEN(g_MenuPicture); i++) {
        g_MenuPicture[i] = SHADE;
    }
}

static void Plot(s32 x, s32 y, u32 r, u32 g, u32 b) {
    if (x >= 0 && x < MENU_WIDTH && y >= 0 && y < MENU_HEIGHT) {
        g_MenuPicture[y * MENU_WIDTH + x] = 0xFF000000 | b << 16 | g << 8 | r;
    }
}

static void Fill(s32 x, s32 y, s32 w, s32 h, u32 grey) {
    s32 i;
    s32 k;

    for (k = 0; k < h; k++) {
        for (i = 0; i < w; i++) {
            Plot(x + i, y + k, grey, grey, grey);
        }
    }
}

static u32 Expand(u32 five) { return five << 3 | five >> 2; }

static u32 Subtract(u32 back, u32 front) { return back > front ? back - front : 0; }

// Texels of 4 bits. The texture repeats after wrapW and wrapH.
static void Sprite(s32 x, s32 y, s32 w, s32 h, s32 pageX, s32 u, s32 v, s32 wrapW, s32 wrapH, s32 clutY, s32 shadow) {
    s32 i;
    s32 k;

    for (k = 0; k < h; k++) {
        for (i = 0; i < w; i++) {
            s32 tu = u + i % wrapW;
            u16 word = s_Vram[MENU_TPAGE_Y + v + k % wrapH][pageX + tu / 4];
            u16 color = s_Vram[clutY & 0xFFFF][(clutY >> 16) + (word >> (tu % 4) * 4 & 0xF)];
            u32 r = Expand(color & 31), g = Expand(color >> 5 & 31), b = Expand(color >> 10 & 31);

            if (color == 0) {
                continue;
            }
            if (shadow && color & 0x8000 && x + i >= 0 && x + i < MENU_WIDTH && y + k >= 0 && y + k < MENU_HEIGHT) {
                u32 back = g_MenuPicture[(y + k) * MENU_WIDTH + x + i];

                r = Subtract(back & 0xFF, r);
                g = Subtract(back >> 8 & 0xFF, g);
                b = Subtract(back >> 16 & 0xFF, b);
            }
            Plot(x + i, y + k, r, g, b);
        }
    }
}

#define CLUT_AT(x, y) ((x) << 16 | (y))
#define FRAME(x, y, w, h, u, v, wrapW, wrapH)                                                                         \
    Sprite(x, y, w, h, MENU_TPAGE_X, u, v, wrapW, wrapH, CLUT_AT(MENU_CLUT_X, MENU_CLUT_Y), 0)

// As the GPU shades a rectangle: two triangles.
static u32 Shade(s32 part, s32 x, s32 y, s32 w, s32 h) {
    const u8* colors = g_GameEngine != NULL ? g_GameEngine->menuColors : NULL;
    s32 a = colors != NULL ? colors[part] : 0;
    s32 b = colors != NULL ? colors[part + 3] : 0;
    s32 c = colors != NULL ? colors[part + 6] : 0;
    s32 d = colors != NULL ? colors[part + 9] : 0;

    if (x * h + y * w <= w * h) {
        return a + (b - a) * x / w + (c - a) * y / h;
    }
    return d + (c - d) * (w - x) / w + (b - d) * (h - y) / h;
}

// The places of the frame are those of SysMenuDrawWindow.
void MenuArtWindow(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 k;

    for (k = 0; k < h - 6; k++) {
        for (i = 0; i < w - 6; i++) {
            Plot(x + 3 + i, y + 3 + k, Shade(0, i, k, w - 6, h - 6), Shade(1, i, k, w - 6, h - 6),
                 Shade(2, i, k, w - 6, h - 6));
        }
    }
    FRAME(x + w - 4, y + h - 4, 4, 4, 28, 228, 4, 4);
    FRAME(x, y + h - 4, 4, 4, 16, 228, 4, 4);
    FRAME(x + w - 4, y, 4, 4, 12, 232, 4, 4);
    FRAME(x, y, 4, 4, 0, 232, 4, 4);
    FRAME(x, y + 4, 4, h - 8, 0, 240, 16, 16);
    FRAME(x + w - 4, y + 4, 4, h - 8, 28, 240, 16, 16);
    FRAME(x + 4, y + h - 4, w - 8, 4, 16, 236, 16, 16);
    FRAME(x + 4, y, w - 8, 4, 0, 224, 16, 16);
}

static s32 GetGlyph(char letter) { return letter >= ' ' && letter <= '~' ? letter - ' ' : 0; }

s32 MenuArtTextWidth(const char* text) {
    s32 width = 0;

    for (; *text; text++) {
        u8 glyph = s_FontWidths[GetGlyph(*text)];

        width += FONT_LEFT(glyph) + FONT_ADVANCE(glyph);
    }
    return width;
}

s32 MenuArtText(s32 x, s32 y, const char* text, s32 color) {
    for (; *text; text++) {
        s32 glyph = GetGlyph(*text);

        x += FONT_LEFT(s_FontWidths[glyph]);
        Sprite(x, y, FONT_GLYPH_SIZE, FONT_GLYPH_SIZE, FONT_TPAGE_X, glyph % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE,
               glyph / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE, 256, 256, CLUT_AT(MENU_CLUT_X, FONT_CLUT_Y + color), 0);
        x += FONT_ADVANCE(s_FontWidths[glyph]);
    }
    return x;
}

void MenuArtHand(s32 x, s32 y) {
    Sprite(x, y, 24, 16, MENU_TPAGE_X, 224, 8, 256, 256, CLUT_AT(MENU_CLUT_X, MENU_CLUT_Y + 1), 1);
}

// SysMenuDrawScrollbarTrack halves what is behind it.
static void Track(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 k;

    for (k = 0; k < h; k++) {
        for (i = 0; i < w; i++) {
            u32* pixel = &g_MenuPicture[(y + k) * MENU_WIDTH + x + i];

            *pixel = 0xFF000000 | ((*pixel >> 1 & 0x7F7F7F) + 0x282828);
        }
    }
    Fill(x, y, w, 1, 24);
    Fill(x, y, 1, h, 32);
    Fill(x, y + h - 1, w, 1, 112);
    Fill(x + w - 1, y, 1, h, 112);
}

static void Knob(s32 x, s32 y, s32 w, s32 h) {
    Fill(x, y, w, h, 160);
    Fill(x + w - 1, y, 1, h, 112);
    Fill(x, y, 1, h, 200);
    Fill(x, y + h - 1, w, 1, 64);
    Fill(x, y, w, 1, 240);
}

void MenuArtScrollbar(s32 x, s32 y, s32 h, s32 first, s32 visible, s32 total) {
    Track(x, y, 8, h);
    Knob(x, y + h * first / total, 7, h * visible / total + 1);
}

void MenuArtSlider(s32 x, s32 y, s32 w, s32 value, s32 max) {
    Track(x, y, w, 11);
    Knob(x + (w - 8) * value / max, y, 8, 11);
}
