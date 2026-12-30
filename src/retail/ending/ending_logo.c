//! PSYQ=3.3 CC1=2.6.3
#include <game.h>
#include <libgpu.h>
#include <libcd.h>
#include "ending.h"

#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT)

#ifndef RETAIL_USA
#define LOGO_PAL
#endif

#define FILE_BUFFER PSX_RAM(0x80180000)
#define PICTURE_BUFFER PSX_RAM(0x80100000)
#define PICTURE_LINE (640 * 2)
#define PICTURE_FRAMES 300
#define FADE_STEP 2
#define FADE_MAX 254

#ifdef LOGO_PAL
#define LOGO_FILE "\\STARTUP\\SCEEP2.LZS;1"
#define LOGO_Y 8
#else
#define LOGO_FILE "\\STARTUP\\SCEAP.LZS;1"
#define LOGO_Y 0
#endif

static OT_TYPE g_LogoOT[2] = {{0}, {0}};
static DR_MODE g_LogoDrMode[2] = {{0}, {0}};
static TILE g_LogoTile[2] = {{0}, {0}};

// Every frame shows the lines of one field of the picture
#define DRAW_LOGO()                                                                                                    \
    field = GetODE() ^ 1;                                                                                              \
    src = (u8*)(field * PICTURE_LINE + PICTURE_BUFFER);                                                                \
    rect.x = 0;                                                                                                        \
    rect.y = 0;                                                                                                        \
    rect.w = 640;                                                                                                      \
    rect.h = 1;                                                                                                        \
    rect.y = field + LOGO_Y;                                                                                           \
    while (rect.y < 480 + LOGO_Y) {                                                                                    \
        LoadImage(&rect, (u32*)src);                                                                                \
        DrawSync(0);                                                                                                   \
        rect.y += 2;                                                                                                   \
        src += PICTURE_LINE * 2;                                                                                       \
    }

// Darkens a part of the screen
#define DRAW_SHADE(left, top, width, height)                                                                           \
    ClearOTagR(&g_LogoOT[buf], 1);                                                                                     \
    SetTile(&g_LogoTile[buf]);                                                                                         \
    SetSemiTrans(&g_LogoTile[buf], 1);                                                                                 \
    (&g_LogoTile[buf])->x0 = left;                                                                                     \
    (&g_LogoTile[buf])->y0 = top;                                                                                      \
    (&g_LogoTile[buf])->w = width;                                                                                     \
    (&g_LogoTile[buf])->h = height;                                                                                    \
    (&g_LogoTile[buf])->r0 = r;                                                                                        \
    (&g_LogoTile[buf])->g0 = g;                                                                                        \
    (&g_LogoTile[buf])->b0 = b;                                                                                        \
    AddPrim(&g_LogoOT[buf], &g_LogoTile[buf]);                                                                         \
    tpage = GetTPage(2, 2, 0, 0);                                                                                      \
    SetDrawMode(&g_LogoDrMode[buf], 1, 1, tpage, NULL);                                                                \
    AddPrim(&g_LogoOT[buf], &g_LogoDrMode[buf]);                                                                       \
    DrawOTag(&g_LogoOT[buf])

#ifdef LOGO_PAL
#define NEXT_FRAME()                                                                                                   \
    buf = buf == 0;                                                                                                    \
    g_CurrentDispEnv->screen.y = ENDING_SCREEN_Y;                                                                      \
    StartFrame(0)
#else
#define NEXT_FRAME()                                                                                                   \
    buf = buf == 0;                                                                                                    \
    StartFrame(0)
#endif

// CdSearchFile returns NULL when there is no such file. As a signed number a valid pointer (0x80...) is below -1, so
// the test finds NULL, and -1, which it never returns.
#define READ_FILE(name)                                                                                                \
    do {                                                                                                               \
        res = CdSearchFile(&file, name) != NULL;                                                                          \
        if (res <= 0) {                                                                                                \
            if (res >= -1) {                                                                                           \
                printf(s_EndingReadError);                                                                             \
                return;                                                                                                \
            }                                                                                                          \
        }                                                                                                              \
        CdControlB(CdlSetloc, (u_char*)&file.pos, NULL);                                                               \
        CdRead((file.size + 0x7FF) >> 11, (void*)FILE_BUFFER, CdlModeSpeed);                                           \
        do {                                                                                                           \
            res = CdReadSync(1, 0);                                                                                    \
        } while (res > 0);                                                                                             \
    } while (res != 0)

static const char s_EndingReadError[] = "scea file read error\n";

// Shows the logo of the publisher when the game starts. The European releases show a warning before it.
void ENDING_SceaLoop(void) {
    RECT rect;
    CdlFILE file;
    s32 buf;
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    s32 res;
    s32 field;
    s32 tpage;
    u8* src;

#ifdef LOGO_PAL
    SetGameResolution(640, 240, 512, 0, 0, 0);
    setRECT(&rect, 0, 0, 1024, 512);
    ClearImage(&rect, 0, 0, 0);
    StartFrame(0);
    SetDispMask(1);
    READ_FILE("\\STARTUP\\WARNING.TIM;1");

    b = FADE_MAX;
    g = FADE_MAX;
    r = FADE_MAX;
    while (r > 0) {
        NEXT_FRAME();
        LoadImage(&g_CurrentDrawEnv->clip, (u32*)FILE_BUFFER);
        DrawSync(0);
        DRAW_SHADE(0, 0, 640, 240);
        r -= FADE_STEP;
        g -= FADE_STEP;
        b -= FADE_STEP;
    }
    for (i = 0; i < PICTURE_FRAMES; i++) {
        NEXT_FRAME();
        LoadImage(&g_CurrentDrawEnv->clip, (u32*)FILE_BUFFER);
        DrawSync(0);
    }
    while (r < FADE_MAX) {
        NEXT_FRAME();
        LoadImage(&g_CurrentDrawEnv->clip, (u32*)FILE_BUFFER);
        DrawSync(0);
        DRAW_SHADE(0, 0, 640, 240);
        r += FADE_STEP;
        g += FADE_STEP;
        b += FADE_STEP;
    }

    SetGameResolution(640, 480, 512, 0, 0, 0);
    setRECT(&rect, 0, 0, 1024, 512);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
#else
    SetGameResolution(640, 480, 512, 0, 0, 0);
#endif
    READ_FILE(LOGO_FILE);
    SystemLzsDecompress((u8*)FILE_BUFFER, (u8*)PICTURE_BUFFER);
#ifdef LOGO_PAL
    StartFrame(0);
#endif
    SetDispMask(1);

    b = FADE_MAX;
    g = FADE_MAX;
    r = FADE_MAX;
    while (r > 0) {
        NEXT_FRAME();
        DRAW_LOGO();
        DRAW_SHADE(30, 200 + LOGO_Y, 580, 74);
        r -= FADE_STEP;
        g -= FADE_STEP;
        b -= FADE_STEP;
    }
    for (i = 0; i < PICTURE_FRAMES; i++) {
        NEXT_FRAME();
        DRAW_LOGO();
    }
    while (r < FADE_MAX) {
        NEXT_FRAME();
        DRAW_LOGO();
        DRAW_SHADE(30, 200 + LOGO_Y, 580, 74);
        r += FADE_STEP;
        g += FADE_STEP;
        b += FADE_STEP;
    }

    SetDispMask(0);
}
#endif
