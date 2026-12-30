//! PSYQ=3.3 CC1=2.6.3

#include <game.h>
#include <libcd.h>
#include <akao.h>
#include "main/cd.h"
#include "disc_files.h"
#include <host/disc.h>

#define PAD_ANY_BUTTON (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define IMAGE_BUFFER PSX_RAM(0x800B0000)
#ifdef DSCHANGE_LOCALIZED
#define HINT_BUFFER PSX_RAM(0x800D8000)
#define GAMEOVER_RECT_Y 0
#define GAMEOVER_FADE_HEIGHT 460
#else
#define HINT_BUFFER PSX_RAM(0x800C8000)
#define GAMEOVER_RECT_Y GAMEOVER_Y
#define GAMEOVER_FADE_HEIGHT (GAMEOVER_END_Y - GAMEOVER_Y)
#endif
#define NUM_DISKS 3
#define NUM_HINTS 9
#define FADE_STEP 4
#define FADE_OUT_FRAMES 64

// The port changes the disc by itself when it has the image. Then the picture is there for a second, fades included.
#define QUICK_FADE_STEP 36
#define QUICK_FADE_OUT_FRAMES 8
#define QUICK_FADE_OUT_LEVEL 64 // of half the lines in each frame
#define QUICK_HOLD_FRAMES 41    // SysCdromStop waits for 3 more

// Pictures are 16 bit and interlaced: every frame sends the lines of one field.
#define IMAGE_STRIDE(w) ((w) * 2)

// "Insert disk" picture below, one of the hints above it.
#define PIC_X 120
#define PIC_WIDTH 400
#ifdef RETAIL_PAL_DE
#define DISK_Y 330
#define DISK_END_Y 470
#else
#define DISK_Y 340
#define DISK_END_Y 460
#endif
#define HINT_Y 32
#define HINT_END_Y 332

#define GAMEOVER_X 32
#define GAMEOVER_Y 32
#define GAMEOVER_WIDTH 576
#define GAMEOVER_END_Y 448

#ifndef DSCHANGE_FILE
#define DSCHANGE_FILE(name) DISC_FILE(name)
#define GAMEOVER_PICTURE DISC_FILE_SECTORS(MOVIE_OVER)
#define GAMEOVER_MUSIC DISC_FILE_SECTORS(MOVIE_OVER2)
#endif

// sector and size of each
s32 g_DsChangePictures[(NUM_DISKS + NUM_HINTS) * 2] = {
    DSCHANGE_FILE(MOVIE_DISK1),
    DSCHANGE_FILE(MOVIE_DISK2),
    DSCHANGE_FILE(MOVIE_DISK3),
    DSCHANGE_FILE(MOVIE_CHANGE0),
    DSCHANGE_FILE(MOVIE_CHANGE1),
    DSCHANGE_FILE(MOVIE_CHANGE2),
    DSCHANGE_FILE(MOVIE_CHANGE3),
    DSCHANGE_FILE(MOVIE_CHANGE4),
    DSCHANGE_FILE(MOVIE_CHANGE5),
    DSCHANGE_FILE(MOVIE_CHANGE6),
    DSCHANGE_FILE(MOVIE_CHANGE7),
    DSCHANGE_FILE(MOVIE_CHANGE8),
};
s32 g_DsChangeBuffer;
DRAWENV g_DsChangeDrawEnvs[2];
DISPENV g_DsChangeDispEnvs[2];
DISPENV* g_DsChangeCurDispEnv; // only written, like the next one
DRAWENV* g_DsChangeCurDrawEnv;
u32 g_DsChangePad0Released;
u32 g_DsChangePad1Released;
u32 g_DsChangePad0Raw;
u32 g_DsChangePad1Raw; // only written
u32 g_DsChangePad0Pressed;
u32 g_DsChangePad1Pressed; // only written
OT_TYPE g_DsChangeOt[2];
TILE g_DsChangeFadeTiles[2];
DR_MODE g_DsChangeDrModes[2];

static inline s32 DsChangeStartFrame(void) {
    u32 pad0;
    u32 pad1;
    u32 old0;
    u32 old1;

    DrawSync(0);
    VSync(0);
    g_DsChangeBuffer = g_DsChangeBuffer == 0;
    PutDispEnv(&g_DsChangeDispEnvs[g_DsChangeBuffer]);
    PutDrawEnv(&g_DsChangeDrawEnvs[g_DsChangeBuffer]);
    g_DsChangeCurDispEnv = &g_DsChangeDispEnvs[g_DsChangeBuffer];
    g_DsChangeCurDrawEnv = &g_DsChangeDrawEnvs[g_DsChangeBuffer];

    pad0 = InputReadPadsRaw();
    old0 = g_DsChangePad0Released;
    old1 = g_DsChangePad1Released;
    pad1 = pad0 >> 16;

    g_DsChangePad0Raw = pad0;
    g_DsChangePad1Raw = pad1;
    g_DsChangePad0Released = ~pad0;
    g_DsChangePad1Released = ~pad1;
    g_DsChangePad0Pressed = old0 & pad0;
    g_DsChangePad1Pressed = old1 & pad1;

    return g_DsChangeBuffer;
}

static inline void DsChangeInitGraph(s32 h) {
    RECT rect; // never used, but it is still part of the stack frame
    s32 y;
    OT_TYPE* res;

    y = (h != SCREEN_HEIGHT) ? 240 : 0;
    while ((res = BreakDraw()) == BREAK_DRAW_BUSY) {
        VSync(0);
    }
    if (res != NULL) {
        while (IsIdleGPU(1) != 0) {
        }
    }
    ResetGraph(1);
    SetDefDrawEnv(&g_DsChangeDrawEnvs[0], 0, 0, SCREEN_WIDTH, h);
    SetDefDispEnv(&g_DsChangeDispEnvs[0], 0, y, SCREEN_WIDTH, h);
    SetDefDrawEnv(&g_DsChangeDrawEnvs[1], 0, y, SCREEN_WIDTH, h);
    SetDefDispEnv(&g_DsChangeDispEnvs[1], 0, 0, SCREEN_WIDTH, h);
    g_DsChangeDispEnvs[1].isrgb24 = 0;
    g_DsChangeDispEnvs[0].isrgb24 = 0;
    g_DsChangeDispEnvs[0].isinter = g_DsChangeDispEnvs[1].isinter = 1;
#ifdef DSCHANGE_PAL
    g_DsChangeDispEnvs[0].screen.y = g_DsChangeDispEnvs[1].screen.y = 24;
#endif
    g_DsChangeDrawEnvs[1].isbg = 0;
    g_DsChangeDrawEnvs[0].isbg = 0;
    g_DsChangeDrawEnvs[1].dfe = 0;
    g_DsChangeDrawEnvs[0].dfe = 0;
    g_DsChangeDrawEnvs[1].dtd = 0;
    g_DsChangeDrawEnvs[0].dtd = 0;
    g_DsChangeDrawEnvs[1].tpage = 0;
    g_DsChangeDrawEnvs[0].tpage = 0;
    g_DsChangeDrawEnvs[0].r0 = 0;
    g_DsChangeDrawEnvs[0].g0 = 0;
    g_DsChangeDrawEnvs[0].b0 = 0;
    g_DsChangeDrawEnvs[1].r0 = 0;
    g_DsChangeDrawEnvs[1].g0 = 0;
    g_DsChangeDrawEnvs[1].b0 = 0;
    g_DsChangeBuffer = 0;
}

// Sends the lines of one field from top to bottom. initialY is overwritten at once; for the French and Spanish disk
// picture and for the game over picture of the German, French and Spanish release it is not top.
#define LOAD_FIELD(buffer, x, initialY, width, top, bottom) \
    src = (u8*)(field * IMAGE_STRIDE(width) + (buffer)); \
    setRECT(&rect, x, initialY, width, 1); \
    rect.y = field + (top); \
    while (rect.y < (bottom)) { \
        LoadImage(&rect, (u32*)src); \
        rect.y += 2; \
        src += 2 * IMAGE_STRIDE(width); \
    }

// Shows the "insert disk" picture for a second and changes the disk. Without its image it stays until a button is
// pressed, then looks for the disk again. Returns 0 with the right disk, 1 on a soft reset.
s32 DSCHANGE_WaitDiskLoop(s32 diskNo) {
    RECT rect;
    u8 cdResult[8];
    s32 field;
    s32 buf;
    s32 skip;
    s32 quick;
    s16 fade;
    s32 i;
    s16 n;
    u8* src;

    i = (diskNo - 1) * 2;
    SysCdromLoadLzs(g_DsChangePictures[i], g_DsChangePictures[i + 1], (u32*)IMAGE_BUFFER, NULL);
    i = VSync(-1) % NUM_HINTS * 2 + NUM_DISKS * 2;
    SysCdromStartLoadLzs(g_DsChangePictures[i], g_DsChangePictures[i + 1], (u32*)HINT_BUFFER, NULL);

    SetDispMask(0);
    DsChangeInitGraph(SCREEN_HEIGHT);
    rect.x = 0;
    rect.y = 0;
    rect.w = SCREEN_WIDTH;
    rect.h = SCREEN_HEIGHT;
    ClearImage(&rect, 0, 0, 0);
    DsChangeStartFrame();
    while (SystemCdromReadChain() != 0) {
    }
    DsChangeStartFrame();
    SetDispMask(1);

    while (1) {
        quick = HostDiscFind(diskNo);
        for (fade = 255; fade >= 0; fade -= quick ? QUICK_FADE_STEP : FADE_STEP) {
            buf = DsChangeStartFrame();
            field = GetODE() ^ 1;
#ifdef DSCHANGE_LOCALIZED
            LOAD_FIELD(HINT_BUFFER, PIC_X, HINT_Y, PIC_WIDTH, HINT_Y, HINT_END_Y);
            LOAD_FIELD(IMAGE_BUFFER, PIC_X, 330, PIC_WIDTH, DISK_Y, DISK_END_Y);
#else
            LOAD_FIELD(IMAGE_BUFFER, PIC_X, DISK_Y, PIC_WIDTH, DISK_Y, DISK_END_Y);
            LOAD_FIELD(HINT_BUFFER, PIC_X, HINT_Y, PIC_WIDTH, HINT_Y, HINT_END_Y);
#endif
            ClearOTagR(&g_DsChangeOt[buf], 1);
            SetTile(&g_DsChangeFadeTiles[buf]);
            SetSemiTrans(&g_DsChangeFadeTiles[buf], 1);
            setRGB0(&g_DsChangeFadeTiles[buf], fade, fade, fade);
            setXY0(&g_DsChangeFadeTiles[buf], PIC_X, HINT_Y);
            setWH(&g_DsChangeFadeTiles[buf], PIC_WIDTH, SCREEN_HEIGHT - HINT_Y);
            AddPrim(&g_DsChangeOt[buf], &g_DsChangeFadeTiles[buf]);
            SetDrawMode(&g_DsChangeDrModes[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
            AddPrim(&g_DsChangeOt[buf], &g_DsChangeDrModes[buf]);
            DrawOTag(&g_DsChangeOt[buf]);
        }

        skip = 0;
        SysCdromStop();
        if (quick) {
            quick = HostDiscInsert(diskNo);
            for (n = QUICK_HOLD_FRAMES; n != 0; n--) {
                DsChangeStartFrame();
            }
        }
        while (!quick) {
            DsChangeStartFrame();
            if (g_DsChangePad0Raw == SOFT_RESET_BUTTONS) {
                skip = 1;
                break;
            }
            if (g_DsChangePad0Pressed & PAD_ANY_BUTTON) {
                break;
            }
            CdControlB(CdlNop, NULL, cdResult);
            if (cdResult[0] & CdlStatShellOpen) {
                do {
                    DsChangeStartFrame();
                    if (g_DsChangePad0Raw == SOFT_RESET_BUTTONS) {
                        skip = 1;
                        break;
                    }
                    if (g_DsChangePad0Pressed & PAD_ANY_BUTTON) {
                        break;
                    }
                    CdControlB(CdlNop, NULL, cdResult);
                } while (cdResult[0] & CdlStatShellOpen);
                break;
            }
        }
        for (n = quick ? QUICK_FADE_OUT_FRAMES : FADE_OUT_FRAMES; n != 0; n--) {
            buf = DsChangeStartFrame();
            ClearOTagR(&g_DsChangeOt[buf], 1);
            SetTile(&g_DsChangeFadeTiles[buf]);
            SetSemiTrans(&g_DsChangeFadeTiles[buf], 1);
            i = quick ? QUICK_FADE_OUT_LEVEL : 8;
            setRGB0(&g_DsChangeFadeTiles[buf], i, i, i);
            setXY0(&g_DsChangeFadeTiles[buf], 0, 0);
            setWH(&g_DsChangeFadeTiles[buf], SCREEN_WIDTH, SCREEN_HEIGHT);
            AddPrim(&g_DsChangeOt[buf], &g_DsChangeFadeTiles[buf]);
            SetDrawMode(&g_DsChangeDrModes[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
            AddPrim(&g_DsChangeOt[buf], &g_DsChangeDrModes[buf]);
            DrawOTag(&g_DsChangeOt[buf]);
        }

        if (SysCdromRecover() != 0) {
            continue;
        }
        if (skip == 1) {
            return 1;
        }
        if (SYS_GetDiskNo() == diskNo) {
            return 0;
        }
    }
}

void DSCHANGE_GameOver(void) {
    RECT rect;
    s32 field;
    s32 buf;
    s16 fade;
    u8* src;

    SetDispMask(0);
    DsChangeInitGraph(SCREEN_HEIGHT);
    SysCdromLoadFile(GAMEOVER_MUSIC, (u32*)IMAGE_BUFFER, NULL);
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (uintptr_t)IMAGE_BUFFER;
    AkaoExec();
    SysCdromLoadLzs(GAMEOVER_PICTURE, (u32*)IMAGE_BUFFER, NULL);
    rect.w = SCREEN_WIDTH;
    rect.x = 0;
    rect.y = 0;
    rect.h = SCREEN_HEIGHT;
    ClearImage(&rect, 0, 0, 0);
    DsChangeStartFrame();
    while (SystemCdromReadChain() != 0) {
    }
    SetDispMask(1);

    for (fade = 255; fade >= 0; fade -= FADE_STEP) {
        buf = DsChangeStartFrame();
        field = GetODE() ^ 1;
        LOAD_FIELD(IMAGE_BUFFER, GAMEOVER_X, GAMEOVER_RECT_Y, GAMEOVER_WIDTH, GAMEOVER_Y, GAMEOVER_END_Y);
        ClearOTagR(&g_DsChangeOt[buf], 1);
        SetTile(&g_DsChangeFadeTiles[buf]);
        SetSemiTrans(&g_DsChangeFadeTiles[buf], 1);
        setRGB0(&g_DsChangeFadeTiles[buf], fade, fade, fade);
        setXY0(&g_DsChangeFadeTiles[buf], GAMEOVER_X, GAMEOVER_Y);
        setWH(&g_DsChangeFadeTiles[buf], GAMEOVER_WIDTH, GAMEOVER_FADE_HEIGHT);
        AddPrim(&g_DsChangeOt[buf], &g_DsChangeFadeTiles[buf]);
        SetDrawMode(&g_DsChangeDrModes[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
        AddPrim(&g_DsChangeOt[buf], &g_DsChangeDrModes[buf]);
        DrawOTag(&g_DsChangeOt[buf]);
        if (g_DsChangePad0Pressed & (PAD_ANY_BUTTON | PAD_SELECT | PAD_START)) {
            break;
        }
    }
    while (!(g_DsChangePad0Pressed & (PAD_ANY_BUTTON | PAD_SELECT | PAD_START))) {
        DsChangeStartFrame();
    }

    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 60;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    for (fade = FADE_OUT_FRAMES; fade != 0; fade--) {
        buf = DsChangeStartFrame();
        ClearOTagR(&g_DsChangeOt[buf], 1);
        SetTile(&g_DsChangeFadeTiles[buf]);
        SetSemiTrans(&g_DsChangeFadeTiles[buf], 1);
        setRGB0(&g_DsChangeFadeTiles[buf], 8, 8, 8);
        setXY0(&g_DsChangeFadeTiles[buf], 0, 0);
        setWH(&g_DsChangeFadeTiles[buf], SCREEN_WIDTH, SCREEN_HEIGHT);
        AddPrim(&g_DsChangeOt[buf], &g_DsChangeFadeTiles[buf]);
        SetDrawMode(&g_DsChangeDrModes[buf], 0, 0, GetTPage(2, 2, 0, 0), NULL);
        AddPrim(&g_DsChangeOt[buf], &g_DsChangeDrModes[buf]);
        DrawOTag(&g_DsChangeOt[buf]);
    }
}
