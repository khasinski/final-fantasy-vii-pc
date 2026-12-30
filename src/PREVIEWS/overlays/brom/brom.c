//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include <game.h>
#include <libetc.h>
#include "battle/battle_menu.h"
#include "main/main_private.h"
#include "main/overlay.h"
#include "unzip.h"

// The battle ROM: a debug screen that picks a battle scene by number.

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define SCREEN_Y 232 // of the displayed page in VRAM
#define SCENE_ID_MAX 1023
#define SCENE_ID_DIGITS 4
#define KEY_REPEAT_DELAY 9

#define SWAP16(x) (((x) >> 8) | ((x) << 8))

// A big-endian 15 bit image.
typedef struct {
    u16 magic[4]; // "RAW RGB "
    u16 width;
    u16 height;
    u16 pixels[1];
} RawImage;

static void ScenePickerMain(void);
static void RawImageConvert(RawImage* img);
static u16 RawImageLoad(RawImage* img, s32 x, s32 y);

u8 g_BromSceneText[8] = {0xC6, 0xB6, 0xB8, 0xC1, 0xB8, 0x3F, 0xFF, 0xFF} /* 8, "ＳＣＥＮＥ　" */;
u8 g_BromIdText[8] = {0x33, 0x33, 0x33, 0x33, 0xFF, 0xFF, 0xFF, 0xFF} /* 8, "００００" */;
RECT g_BromTextBox = {115, 410, 90, 16};

DRAWENV g_BromDrawEnv;
DISPENV g_BromDispEnv;
_Alignas(16) u8 g_BromPrimBuffer[2][HOST_PACKETS(0x2000)];
OT_TYPE g_BromOt[2];

static void ScenePickerInit(void) {
    ResetGraph(0);
    SetGraphDebug(0);
    SetDispMask(1);
    SetDefDispEnv(&g_BromDispEnv, 0, SCREEN_Y, SCREEN_WIDTH, SCREEN_HEIGHT);
    SetDefDrawEnv(&g_BromDrawEnv, 0, 240, SCREEN_WIDTH, 224);
    g_BromDispEnv.isrgb24 = 0;
    g_BromDrawEnv.dfe = 1;
    g_BromDrawEnv.dtd = 0;
    g_BromDrawEnv.isbg = 0;
    g_BromDrawEnv.tpage = 0;
    VSync(0);
    PutDispEnv(&g_BromDispEnv);
    PutDrawEnv(&g_BromDrawEnv);
}

void BROM_Main(void) {
    while (g_VSyncRenderMode) {
        VSync(0); // the callback clears it
    }
    g_RenderBufferIndex = 1;
    ScenePickerInit();
    ScenePickerMain();
    if (g_BattleParams.mode) {
        g_GameState = GAMESTATE_BATTLE;
    } else {
        g_GameState = GAMESTATE_FIELD;
        SysLoadNextModule();
    }
}

// Called once the file is at PACK_ADDR.
static void LoadBackground(void) {
    if (Unzip(PACK_ADDR, IMAGE_ADDR) > 0) {
        RawImageConvert((RawImage*)IMAGE_ADDR);
        RawImageLoad((RawImage*)IMAGE_ADDR, -1, -1);
    }
}

static void ScenePickerMain(void) {
#ifdef RETAIL
    u8 text[0x60];
#else
    u8 text[0x30];
#endif
    s32 i;
    u32 j;
    u32 prev;
    u32 pad;
    u32 pressed;
    s32 repeat;
    s32 done;
    s32 sceneId;
    s32 buf;
    s32 n;

    sceneId = g_BattleParams.sceneId;
    done = 0;
    g_BattleParams.mode = 0;
    InputUpdateBattleKeyStates();
    InputUpdateBattleKeyStates();
    for (i = 0; i < NUM_PARTY; i++) {
        SysInitPlayerStatFromEquip(i);
        SysInitPlayerStatFromMateria((u8)i);
    }
    SysCalcTotalLureGilPreempVal();
    while (!done) {
        repeat = 0;
        prev = 0;
        SysLoadYamadaFile(BATTLE_TITLE, PACK_ADDR, LoadBackground);
        SystemCdWaitCallback(NULL);
        buf = 0;
        for (;;) {
            pad = InputReadPadsRaw();
            pressed = (prev ^ pad) & pad;
            ClearOTag(&g_BromOt[buf], 1);
            SysMenuSetOtag(&g_BromOt[buf]);
            SysMenuSetPoly(g_BromPrimBuffer[buf]);
            if (prev == pad) {
                if (repeat++ >= KEY_REPEAT_DELAY) {
                    pressed = prev;
                }
            } else {
                repeat = 0;
            }
            prev = pad;
            if (pressed & PAD_SELECT) {
                done = 1;
                break;
            }
            if (pressed & (PAD_START | PAD_CIRCLE)) {
                g_BattleParams.mode = 0x8000; // no BattleEventType, only not 0: go to the battle
                done = 1;
                break;
            }
            if (!(pressed & PAD_CIRCLE)) { // always true here, the original tests it again
                if (pressed & PAD_TRIANGLE) {
                    SysInitPlayerStatFromEquip(0);
                    SysInitPlayerStatFromMateria(0);
                    SysInitPlayerStatFromEquip(1);
                    SysInitPlayerStatFromMateria(1);
                    SysInitPlayerStatFromEquip(2);
                    SysInitPlayerStatFromMateria(2);
                    SysCalcTotalLureGilPreempVal();
                    SysMenuTestLauncher();
                    SysMenuLoadPartyLimits();
                    SysInitPlayerStatFromEquip(0);
                    SysInitPlayerStatFromMateria(0);
                    SysInitPlayerStatFromEquip(1);
                    SysInitPlayerStatFromMateria(1);
                    SysInitPlayerStatFromEquip(2);
                    SysInitPlayerStatFromMateria(2);
                    SysCalcTotalLureGilPreempVal();
                    break;
                }
                if (pressed & PAD_UP) {
                    sceneId++;
                } else if (pressed & PAD_DOWN) {
                    sceneId--;
                } else if (pressed & PAD_LEFT) {
                    if (sceneId >= 0) {
                        sceneId += 10;
                    } else {
                        sceneId = 0;
                    }
                } else if (pressed & PAD_RIGHT) {
                    sceneId -= 10;
                }
            }
            if (sceneId < 0) {
                sceneId = 0;
            } else if (sceneId > SCENE_ID_MAX) {
                sceneId = SCENE_ID_MAX;
            }
            n = sceneId;
            for (j = 0; j < LEN(g_BromIdText); j++) {
                text[j] = g_BromIdText[j];
            }
            i = SCENE_ID_DIGITS;
            while (n != 0) {
                text[--i] += n % 10;
                n /= 10;
            }
            SysMenuDraw8widthFont(g_BromTextBox.x, 178, g_BromSceneText, TEXT_GREY);
            SysMenuDraw8widthFont(g_BromTextBox.x + 48, 178, text, TEXT_GREY);
            ClearImage(&g_BromTextBox, 255, 255, 255);
            DrawOTag(&g_BromOt[buf]);
            buf ^= 1;
            DrawSync(0);
            VSync(2);
        }
    }
    g_BattleParams.sceneId = sceneId;
}

static s32 SwapRGB(u16 color) {
    u32 g = color & 0x3E0;
    u32 r = color & 0x1F;
    u32 b = (color & 0x7C00) >> 10;
    return (r << 10) | (b | g);
}

static void RawImageConvert(RawImage* img) {
    s32 i;
    u16 w, h;

    w = SWAP16(img->width);
    h = SWAP16(img->height);
    for (i = 0; i < w * h; i++) {
        img->pixels[i] = SwapRGB(SWAP16(img->pixels[i]));
    }
}

// Copies the image into the displayed page; -1 centres it. Returns the
// offending word if this is no image, else 0.
static u16 RawImageLoad(RawImage* img, s32 x, s32 y) {
    RECT rect;
    s32 w, h;
    s32 vramY;
    u16 magic;

    if ((magic = img->magic[0]) != 0x4152) { // "RA"
        return magic;
    }
    if ((magic = img->magic[1]) != 0x2057) { // "W "
        return magic;
    }
    if ((magic = img->magic[2]) != 0x4752) { // "RG"
        return magic;
    }
    if ((magic = img->magic[3]) != 0x2042) { // "B "
        return magic;
    }

    w = SWAP16(img->width);
    h = SWAP16(img->height);
    if (x == -1) {
        x = (SCREEN_WIDTH - (w & 0xFFFF)) / 2;
    }
    vramY = y + SCREEN_Y;
    if (y == -1) {
        y = (SCREEN_HEIGHT - (h & 0xFFFF)) / 2;
        vramY = y + SCREEN_Y;
    }
    rect.x = x;
    rect.y = vramY;
    rect.w = w;
    rect.h = h;
    LoadImage(&rect, (u32*)img->pixels);
    return 0;
}
