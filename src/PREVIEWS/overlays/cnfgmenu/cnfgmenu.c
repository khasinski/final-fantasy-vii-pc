//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

#define NUM_BUTTONS 12
#define NUM_CONFIG_BUTTONS 10 // buttons shown on the controller page
#define LABEL_LEN 28

// The states are also the indices of their cursor tables.
typedef enum {
    CONFIG_STATE_LIST,
    CONFIG_STATE_CORNER, // picks a corner of the window colour
    CONFIG_STATE_COLOR,  // mixes its colour
    CONFIG_STATE_BUTTONS,
    CONFIG_STATE_4, // never entered
} ConfigState;

typedef enum {
    CONFIG_ROW_WINDOW_COLOR,
    CONFIG_ROW_SOUND,
    CONFIG_ROW_CONTROLLER,
    CONFIG_ROW_CURSOR,
    CONFIG_ROW_ATB,
    CONFIG_ROW_BATTLE_SPEED,
    CONFIG_ROW_BATTLE_MESSAGE,
    CONFIG_ROW_FIELD_MESSAGE,
    CONFIG_ROW_CAMERA,
    CONFIG_ROW_MAGIC_ORDER,
    NUM_CONFIG_ROWS,
} ConfigRow;

// g_ConfigLabels, after the names of the first nine rows and six unused texts. The name of the last row
// is entry 11 of g_ConfigValueLabels, which the index reaches past two other tables.
#define LABEL_SOUND_MODES 15
#define LABEL_MAGIC_ORDER 33

// g_ConfigValueLabels
#define LABEL_ATB_MODES 0
#define LABEL_CAMERA_MODES 3
#define LABEL_SLOW 6
#define LABEL_FAST 7
#define LABEL_RED 8
#define LABEL_GREEN 9
#define LABEL_BLUE 10
#define LABEL_MAGIC_KINDS 12
#define LABEL_NUMBER 16

// g_ButtonFunctionLabels: the two slots no button has hold the help texts
#define LABEL_CUSTOMIZE_START 9
#define LABEL_CUSTOMIZE_END 10

typedef struct {
    u8 cell; // in the 4 cells wide sheet of 16x16 icons
    u8 clut;
} ButtonIcon;

typedef struct {
    u16 held;
    u16 prevHeld;
} ConfigPad;

#ifndef CONFIG_LABEL_SIZE
#define BUTTON_WINDOW_WIDTH 120
#define CONFIG_FAST_X 157
#define DrawConfigLabel SysMenuDraw8widthFont
#endif

s32 g_ConfigState = -1;
// by pad bit
ButtonIcon g_ButtonIcons[NUM_BUTTONS] = {
    {7, 7},
    {5, 7},
    {6, 7},
    {4, 7},
    {3, 10},
    {0, 10},
    {1, 10},
    {2, 10},
    {8, 7},
    {0, 0},
    {0, 0},
    {9, 7},
};
// Pad masks by pad bit; unused in the original.
u16 g_ButtonMasks[NUM_BUTTONS] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0, 0, 0x800};
// pad bit of each row of the controller page
u8 g_ConfigButtons[NUM_CONFIG_BUTTONS] = {5, 6, 4, 7, 2, 3, 0, 1, 8, 11};
#ifdef CONFIG_LABEL_SIZE
#include "../../../retail/cnfgmenu/labels.inc"
// Only the first character of each colour is displayed.
u8 g_ConfigColorLabels[3][6] = {
#if defined(RETAIL_PAL_ES)
    {0xC5, 0xFF}, {0xC9, 0xFF}, {0xB4, 0xFF},
#else
    {0xC5, 0xB8, 0xB7, 0xFF},
#ifdef RETAIL_PAL_FR
    {0xC9, 0xC5, 0xB8, 0xB8, 0xC1, 0xFF},
#else
    {0xBA, 0xC5, 0xB8, 0xB8, 0xC1, 0xFF},
#endif
    {0xB5, 0xBF, 0xC8, 0xB8, 0xFF},
#endif
};
#else
u8 g_ConfigLabels[18][LABEL_LEN] = {
    {0x68, 0xA6, 0x98, 0x26, 0x68, 0x4A, 0x86, 0xD0, 0xFF} /* "ウィンドウカラー" */, {0x54, 0x68, 0x98, 0x26, 0xFF} /* "サウンド" */,       {0x52, 0x98, 0x66, 0x8E, 0xD0, 0x86, 0xFF} /* "コントローラ" */,     {0x4A, 0xD0, 0x5C, 0x8A, 0xFF} /* "カーソル" */,
    {0xB4, 0xC7, 0xB5, 0xFF} /* "ＡＴＢ" */,           {0x00, 0x66, 0x8A, 0x58, 0x2B, 0xD0, 0x26, 0xFF} /* "バトルスピード" */, {0x00, 0x66, 0x8A, 0x82, 0x9C, 0x5A, 0xD0, 0x16, 0xFF} /* "バトルメッセージ" */, {0x44, 0xA6, 0xD0, 0x8A, 0x26, 0x82, 0x9C, 0x5A, 0xD0, 0x16, 0xFF} /* "フィールドメッセージ" */,
    {0x4A, 0x82, 0x86, 0x6A, 0x98, 0x0E, 0x8A, 0xFF} /* "カメラアングル" */,   {0x51, 0x9D, 0x65, 0x6D, 0xFF} /* "けってい" */,       {0x4C, 0x9E, 0x98, 0x5A, 0x8A, 0xFF} /* "キャンセル" */,       {0x82, 0x74, 0xA0, 0xD0, 0xFF} /* "メニュー" */,
    {0x68, 0xA6, 0x98, 0x26, 0x68, 0xC2, 0xB9, 0xB9, 0xFF} /* "ウィンドウＯＦＦ" */, {0x31, 0xD0, 0x18, 0xFF} /* "ポーズ" */,         {0x00, 0x66, 0x8A, 0x46, 0x8A, 0x2D, 0xFF} /* "バトルヘルプ" */,     {0x84, 0x7A, 0x86, 0x8A, 0xFF} /* "モノラル" */,
    {0x58, 0x64, 0x8C, 0x70, 0xFF} /* "ステレオ" */,         {0x96, 0x6C, 0x26, 0xFF} /* "ワイド" */,
};
u8 g_ConfigControllerLabels[2][LABEL_LEN] = {
    {0x7A, 0xD0, 0x7C, 0x8A, 0xFF} /* "ノーマル" */,
    {0x4A, 0x58, 0x5E, 0x80, 0xFF} /* "カスタム" */,
};
u8 g_ConfigCursorLabels[2][LABEL_LEN] = {
    {0x57, 0xA3, 0x4D, 0xFF} /* "しょき" */,
    {0x4D, 0x71, 0x4F, 0xFF} /* "きおく" */,
};
u8 g_ConfigValueLabels[17][LABEL_LEN] = {
    {0x6A, 0x4E, 0x64, 0xA6, 0x04, 0xFF} /* "アクティブ" */, {0x71, 0x59, 0x59, 0x83, 0xFF} /* "おすすめ" */, {0x68, 0xAA, 0x6C, 0x66, 0xFF} /* "ウェイト" */, {0x70, 0xD0, 0x66, 0xFF} /* "オート" */,     {0x53, 0x65, 0x6D, 0xFF} /* "こてい" */,   {0x11, 0x4D, 0x57, 0x9F, 0xFF} /* "げきしゃ" */,
    {0x71, 0x5D, 0x6D, 0xFF} /* "おそい" */,     {0x41, 0x91, 0x6D, 0xFF} /* "はやい" */,   {0xC5, 0xB8, 0xB7, 0xFF} /* "ＲＥＤ" */,   {0xBA, 0xC5, 0xB8, 0xB8, 0xC1, 0xFF} /* "ＧＲＥＥＮ" */, {0xB5, 0xBF, 0xC8, 0xB8, 0xFF} /* "ＢＬＵＥ" */, {0x7D, 0x49, 0x69, 0x7B, 0x73, 0x87, 0x03, 0x4B, 0x5F, 0xFF} /* "まほうのならびかた" */,
    {0x4B, 0x6D, 0x45, 0x4F, 0xFF} /* "かいふく" */,   {0x53, 0x69, 0x11, 0x4D, 0xFF} /* "こうげき" */, {0x4B, 0x99, 0x5B, 0x63, 0xFF} /* "かんせつ" */, {0x4D, 0x99, 0x1F, 0x99, 0xFF} /* "きんだん" */,   {0xC1, 0xC2, 0xB2, 0xFF} /* "ＮＯ．" */,
};
u8 g_ButtonFunctionLabels[NUM_BUTTONS][LABEL_LEN] = {
    {0x43, 0x1F, 0x89, 0x35, 0xFF} /* "ひだり２" */,
    {0x7F, 0x0D, 0x35, 0xFF} /* "みぎ２" */,
    {0x43, 0x1F, 0x89, 0x34, 0xFF} /* "ひだり１" */,
    {0x7F, 0x0D, 0x34, 0xFF} /* "みぎ１" */,
    {0x82, 0x74, 0xA0, 0xD0, 0xFF} /* "メニュー" */,
    {0x51, 0x9D, 0x65, 0x6D, 0xFF} /* "けってい" */,
    {0x4C, 0x9E, 0x98, 0x5A, 0x8A, 0xFF} /* "キャンセル" */,
    {0xB8, 0xCB, 0xC7, 0xFF} /* "ＥＸＴ" */,
    {0x46, 0x8A, 0x2D, 0xFF} /* "ヘルプ" */,
    {0xC6, 0xC7, 0xB4, 0xC5, 0xC7, 0x08, 0x5E, 0x98, 0x25, 0x4A, 0x58, 0x5E, 0x7C, 0x6C, 0x18, 0x9B, 0x41, 0x17, 0x83, 0x8B, 0x3E, 0xFF} /* "ＳＴＡＲＴボタンでカスタマイズをはじめる。" */,
    {0x49, 0x69, 0x53, 0x69, 0x4C, 0xD0, 0x7B, 0xDD, 0x7F, 0x0D, 0xDE, 0xDD, 0x43, 0x1F, 0x89, 0xDE, 0x25, 0x71, 0x97, 0x8B, 0x3E, 0xFF} /* "ほうこうキーの「みぎ」「ひだり」でおわる。" */,
    {0x31, 0xD0, 0x18, 0xFF} /* "ポーズ" */,
};
#endif
// Kind of magic (from LABEL_MAGIC_KINDS on) in each place of the list, by CONFIG_MAGIC_ORDER. g_MagicGroupOrders of
// main/magicsort.c is the inverse: the place of each kind.
u8 g_MagicOrders[6][3] = {
    {0, 1, 2}, {0, 2, 1}, {1, 2}, {1, 0, 2}, {2, 0, 1}, {2, 1},
};
MenuRect g_ConfigWindows[2] = {
    {0, 5, 364, 24},
    {0, 29, 364, 195},
};
// Unused "under construction" string.
u8 g_ConfigUnfinishedText[8] = {0x53, 0x69, 0x17, 0x61, 0xA1, 0x69, 0xFF} /* "こうじちゅう" */;
ConfigPad g_ConfigPad = {0, 0}; // buttons before the remapping by Savemap.button_config
u16 g_ConfigPadPressed = 0;
s32 g_RequiredButtonFunctions[3] = {4, 5, 6}; // menu, OK and cancel need a button
MenuTable g_ConfigMenuTables[5];
s32 g_ConfigButtonRow; // controller page row, 0 before START
#ifdef CONFIG_OWN_POLYS
_Alignas(16) u8 g_ConfigPolys[2][HOST_PACKETS(0x3500)];
#endif
u8 g_ConfigColors[NUM_MENU_COLOR];

#include "../menu_sound.inc"

#include "../sound_mode.inc"

// Lowest pad bit set, 255 for none. The directions do not count.
static u8 GetPressedButton(u16 pad) {
    s32 i;

    for (i = 0; i < NUM_BUTTONS; i++) {
        if ((pad >> i) & 1) {
            return i;
        }
    }
    return 255;
}

static void DrawButtonIcon(s32 x, s32 y, s32 button) {
    s32 unused[2]; // stack space of the original
    u8 cell = g_ButtonIcons[button].cell;
    u8 clut = g_ButtonIcons[button].clut;

    SysMenuDrawTexturedRect(x, y, (cell & 3) * 16 + 96, (cell >> 2) * 16 + 64, 16, 16, clut, 0);
}

static void DrawSettings(void) {
    RECT rect;
    s32 y;
    s32 i;

#ifdef CONFIG_LABEL_SIZE
    s32 atbY;
    s32 firstWidth;
#endif
#ifdef CONFIG_OWN_POLYS
    SysMenuSavePoly();
    SysMenuSetPoly(g_ConfigPolys[g_MenuRenderBufferIndex]);
#endif
    y = g_ConfigWindows[1].y + 33;
    DrawConfigLabel(40, g_ConfigWindows[1].y + 14, g_ConfigLabels[CONFIG_ROW_WINDOW_COLOR], TEXT_CYAN);
    for (i = CONFIG_ROW_SOUND; i < CONFIG_ROW_MAGIC_ORDER; i++) {
        DrawConfigLabel(40, y + (i - 1) * 18, g_ConfigLabels[i], TEXT_CYAN);
    }
    DrawConfigLabel(40, y + (i - 1) * 18, g_ConfigLabels[LABEL_MAGIC_ORDER], TEXT_CYAN);
    for (i = 0; i < 2; i++) {
        DrawConfigLabel(165 + i * 65, y, g_ConfigLabels[LABEL_SOUND_MODES + i],
                        CONFIG_SOUND(Savemap.config) == i ? TEXT_WHITE : TEXT_GREY);
    }
    for (i = 0; i < 2; i++) {
        DrawConfigLabel(165 + i * 65, y + 18, g_ConfigControllerLabels[i],
                        CONFIG_CONTROLLER(Savemap.config) == i ? TEXT_WHITE : TEXT_GREY);
    }
    for (i = 0; i < 2; i++) {
        DrawConfigLabel(165 + i * 65, y + 36, g_ConfigCursorLabels[i],
                        CONFIG_CURSOR(Savemap.config) == i ? TEXT_WHITE : TEXT_GREY);
    }
#ifdef CONFIG_LABEL_SIZE
    // Keep ten pixels between the variable-width ATB options.
    atbY = y + 54;
    SysMenuDrawString(165, atbY, g_ConfigValueLabels[LABEL_ATB_MODES],
                      CONFIG_ATB(Savemap.config) == 0 ? TEXT_WHITE : TEXT_GREY);
    firstWidth = SysGetSingleStringWidth(g_ConfigValueLabels[LABEL_ATB_MODES]);
    SysMenuDrawString(firstWidth + 175, atbY, g_ConfigValueLabels[LABEL_ATB_MODES + 1],
                      CONFIG_ATB(Savemap.config) == 1 ? TEXT_WHITE : TEXT_GREY);
    SysMenuDrawString(firstWidth + SysGetSingleStringWidth(g_ConfigValueLabels[LABEL_ATB_MODES + 1]) + 185, atbY,
                      g_ConfigValueLabels[LABEL_ATB_MODES + 2],
                      CONFIG_ATB(Savemap.config) == 2 ? TEXT_WHITE : TEXT_GREY);
#else
    for (i = 0; i < 3; i++) {
        DrawConfigLabel(165 + i * 65, y + 54, g_ConfigValueLabels[LABEL_ATB_MODES + i],
                        CONFIG_ATB(Savemap.config) == i ? TEXT_WHITE : TEXT_GREY);
    }
#endif
    for (i = 0; i < 2; i++) {
        DrawConfigLabel(165 + i * 65, y + 126, g_ConfigValueLabels[LABEL_CAMERA_MODES + i],
                        CONFIG_CAMERA(Savemap.config) == i ? TEXT_WHITE : TEXT_GREY);
    }
    for (i = 0; i < 3; i++) {
        DrawConfigLabel(
#ifdef CONFIG_LABEL_SIZE
            189 + i * 52, y + 144,
#else
            213 + i * 40, y + 144,
#endif
            g_ConfigValueLabels[LABEL_MAGIC_KINDS + g_MagicOrders[CONFIG_MAGIC_ORDER(Savemap.config)][i]], TEXT_WHITE);
    }
#ifdef CONFIG_LABEL_SIZE
    SysMenuDrawString(CONFIG_NUMBER_X, y + 144, g_ConfigValueLabels[LABEL_NUMBER], TEXT_WHITE);
#else
    DrawConfigLabel(165, y + 144, g_ConfigValueLabels[LABEL_NUMBER], TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(189, y + 144, CONFIG_MAGIC_ORDER(Savemap.config) + 1, 1, TEXT_WHITE);

#endif
    rect.y = y + 72;
    rect.w = 8;
    rect.h = 11;
    rect.x = (Savemap.battle_speed >> 1) + 184;
    SysMenuDrawScrollbarSlider(&rect);

    rect.y = y + 90;
    rect.w = 8;
    rect.h = 11;
    rect.x = (Savemap.battle_msg_speed >> 1) + 184;
    SysMenuDrawScrollbarSlider(&rect);

    rect.y = y + 108;
    rect.w = 8;
    rect.h = 11;
    rect.x = (Savemap.field_msg_speed >> 1) + 184;
    SysMenuDrawScrollbarSlider(&rect);

    for (i = 0; i < 3; i++) {
        DrawConfigLabel(CONFIG_FAST_X, y + 72 + i * 18 + 2, g_ConfigValueLabels[LABEL_FAST], TEXT_WHITE);
        DrawConfigLabel(324, y + 72 + i * 18 + 2, g_ConfigValueLabels[LABEL_SLOW], TEXT_WHITE);
#ifndef CONFIG_LABEL_SIZE
        setRECT(&rect, 184, y + 72 + i * 18, 136, 11);
        SysMenuDrawScrollbarTrack(&rect);
#endif
    }
#ifdef CONFIG_LABEL_SIZE
    // The localized renderer submits all labels before their tracks.
    for (i = 0; i < 3; i++) {
        setRECT(&rect, 184, y + 72 + i * 18, 136, 11);
        SysMenuDrawScrollbarTrack(&rect);
    }
#endif

#ifdef CONFIG_LABEL_SIZE
    SysMenuDrawDigitsWithLeadingZeroes(173, y + 146, CONFIG_MAGIC_ORDER(Savemap.config) + 1, 1, TEXT_WHITE);
#endif
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &rect);
#ifdef CONFIG_OWN_POLYS
    SysMenuRestorePoly();
#endif
}

void CNFGMENU_Init(void) {
    s32 unused[2]; // stack space of the original
    s32 i;

    SysMenuSetCursorMovement(&g_ConfigMenuTables[CONFIG_STATE_LIST], 0, 0, 1, NUM_CONFIG_ROWS, 0, 0, 1, NUM_CONFIG_ROWS,
                             0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ConfigMenuTables[CONFIG_STATE_CORNER], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, WRAP_SAME,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ConfigMenuTables[CONFIG_STATE_COLOR], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ConfigMenuTables[CONFIG_STATE_BUTTONS], 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, WRAP_NONE,
                             WRAP_NONE, SCROLL_NONE);
    g_ConfigState = CONFIG_STATE_LIST;
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        g_ConfigColors[i] = g_MenuColors[i];
    }
}

void CNFGMENU_Main(s32 frame) {
    MenuRect win;
    RECT rect;
    s32 i, k, x, y, mask;
    u16 v;

    g_ConfigPad.held = InputReadPadsRaw();
    g_ConfigPadPressed = g_ConfigPad.held & (g_ConfigPad.prevHeld ^ g_ConfigPad.held);
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    switch (g_ConfigState) {
    case CONFIG_STATE_LIST:
        SysMenuDrawString(16, 11,
                          SysKernGetString(STRING_BATTLE_MESSAGE,
                                           g_ConfigMenuTables[CONFIG_STATE_LIST].row + MENU_TEXT_CONFIG_HELP,
                                           KERNEL_NAME),
                          TEXT_WHITE);
        if (g_ConfigMenuTables[CONFIG_STATE_LIST].row == CONFIG_ROW_WINDOW_COLOR) {
            SysMenuDrawCursor(12, g_ConfigWindows[1].y + 16);
        } else {
            SysMenuDrawCursor(12, g_ConfigWindows[1].y + 35 + (g_ConfigMenuTables[CONFIG_STATE_LIST].row - 1) * 18);
        }
        break;
    case CONFIG_STATE_CORNER:
        if (frame & 2) {
            if (g_ConfigMenuTables[CONFIG_STATE_LIST].row == CONFIG_ROW_WINDOW_COLOR) {
                SysMenuDrawCursor(12, g_ConfigWindows[1].y + 16);
            } else {
                SysMenuDrawCursor(12, g_ConfigWindows[1].y + 37 + (g_ConfigMenuTables[CONFIG_STATE_LIST].row - 1) * 18);
            }
        }
        SysMenuDrawCursor(g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 61 + 141,
                          g_ConfigWindows[1].y + 4 + g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 18);
        break;
    case CONFIG_STATE_COLOR:
        if (frame & 2) {
            SysMenuDrawCursor(12, g_ConfigWindows[1].y + 16 + g_ConfigMenuTables[CONFIG_STATE_LIST].row * 18);
            SysMenuDrawCursor(g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 61 + 141,
                              g_ConfigWindows[1].y + 4 + g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 19);
        }
        SysMenuDrawCursor(147, g_ConfigWindows[1].y + 36 + g_ConfigMenuTables[CONFIG_STATE_COLOR].row * 12);
        x = g_ConfigWindows[1].x + 173;
        y = g_ConfigWindows[1].y + 35;
#ifdef CONFIG_LABEL_SIZE
        SysMenuDrawSingleFontLetter(x, y, g_ConfigColorLabels[0][0], TEXT_RED);
        SysMenuDrawSingleFontLetter(x, y + 12, g_ConfigColorLabels[1][0], TEXT_GREEN);
        SysMenuDrawSingleFontLetter(x, y + 24, g_ConfigColorLabels[2][0], TEXT_BLUE);
#else
        SysMenuDrawSingleFontLetter(x, y, g_ConfigValueLabels[LABEL_RED][0], TEXT_RED);
        SysMenuDrawSingleFontLetter(x, y + 12, g_ConfigValueLabels[LABEL_GREEN][0], TEXT_GREEN);
        SysMenuDrawSingleFontLetter(x, y + 24, g_ConfigValueLabels[LABEL_BLUE][0], TEXT_BLUE);
#endif
        for (i = 0; i < 3; i++) {
            SysMenuDrawDigitsWithLeadingZeroes(x + 16, y + i * 12,
                                               g_ConfigColors[g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 +
                                                              g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6 + i],
                                               3, TEXT_WHITE);
            rect.x = (g_ConfigColors[g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 +
                                     g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6 + i] >>
                      1) +
                     213;
            rect.y = g_ConfigWindows[1].y + 33 + i * 12;
            rect.w = 8;
            rect.h = 11;
            SysMenuDrawScrollbarSlider(&rect);
            setRECT(&rect, 213, g_ConfigWindows[1].y + 33 + i * 12, 136, 11);
            SysMenuDrawScrollbarTrack(&rect);
        }
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &rect);
        SysMenuSetWindowRect(&win, g_ConfigWindows[1].x + 165, g_ConfigWindows[1].y + 29, 192, 43);
        SysMenuDrawWindow(&win);
        SysMenuSetWindowRect(&win, g_ConfigWindows[1].x + 248, g_ConfigWindows[1].y + 7, 26, 18);
        SysMenuDrawColoredRect((RECT*)&win,
                               g_ConfigColors[g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 +
                                              g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6],
                               g_ConfigColors[g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 +
                                              g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6 + 1],
                               g_ConfigColors[g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 +
                                              g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6 + 2]);
        SysMenuSetWindowRect(&win, g_ConfigWindows[1].x + 245, g_ConfigWindows[1].y + 4, 32, 24);
        SysMenuDrawWindow(&win);
        break;
    case CONFIG_STATE_BUTTONS:
        if (frame & 2) {
            SysMenuDrawCursor(12, g_ConfigWindows[1].y + 10 + g_ConfigMenuTables[CONFIG_STATE_LIST].row * 21);
        }
        if (g_ConfigButtonRow == 0) {
            SysMenuDrawString(16, 11, g_ButtonFunctionLabels[LABEL_CUSTOMIZE_START], TEXT_WHITE);
        } else {
            SysMenuDrawString(16, 11, g_ButtonFunctionLabels[LABEL_CUSTOMIZE_END], TEXT_WHITE);
        }
        x = g_ConfigWindows[1].x + 140;
        y = g_ConfigWindows[1].y + 3;
        if (g_ConfigButtonRow != 0) {
            SysMenuDrawCursor(x - 20, y + 10 + (g_ConfigButtonRow - 1) * 18);
        }
        for (i = 0; i < NUM_CONFIG_BUTTONS; i++) {
            SysMenuDrawSingleFontLetter(x + 34, y + 10 + i * 18, FONT_ARROW, TEXT_CYAN);
        }
        SysMenuSetWindowRect(&win, x, y, BUTTON_WINDOW_WIDTH, 187);
        y += 6;
        x += 10;
        for (i = 0; i < NUM_CONFIG_BUTTONS; i++) {
            DrawButtonIcon(x, y + i * 18, g_ConfigButtons[i]);
            DrawButtonIcon(x + 44, y + i * 18, Savemap.button_config[g_ConfigButtons[i]]);
#ifdef CONFIG_LABEL_SIZE
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &rect);
            SysMenuDrawString(x + 62, y + 4 + i * 18 - 2,
                              g_ButtonFunctionLabels[Savemap.button_config[g_ConfigButtons[i]]], TEXT_YELLOW);
        }
#else
            SysMenuDraw8widthFont(x + 62, y + 4 + i * 18,
                                  g_ButtonFunctionLabels[Savemap.button_config[g_ConfigButtons[i]]], TEXT_YELLOW);
        }
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &rect);
#endif
        SysMenuDrawWindow(&win);
        break;
    }
    DrawSettings();
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &rect);
    SysMenuStoreWindowColor();
    MENU_SetWindowColors(g_ConfigColors);
    SysMenuSetWindowRect(&win, g_ConfigWindows[1].x + 165, g_ConfigWindows[1].y + 4, 64, 24);
    SysMenuDrawWindow(&win);
    SysMenuRestoreWindowColor();
    for (i = 0; i < 2; i++) {
        SysMenuDrawWindow(&g_ConfigWindows[i]);
    }
    if (SysMenuGetMenuListState() == MENU_LIST_CLOSED) {
        SysMenuHandleButtons(&g_ConfigMenuTables[g_ConfigState]);
        switch (g_ConfigState) {
        case CONFIG_STATE_LIST:
            if (g_Pad0KeysRepeat & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
                SysMenuLoadMenuFileById(YAMA_NONE);
                break;
            }
            switch (g_ConfigMenuTables[CONFIG_STATE_LIST].row) {
            case CONFIG_ROW_WINDOW_COLOR:
                if (g_Pad0KeysPressed & PAD_CIRCLE) {
                    g_ConfigState = CONFIG_STATE_CORNER;
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                }
                break;
            case CONFIG_ROW_SOUND:
                v = CONFIG_SOUND(Savemap.config);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != SOUND_STEREO) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v++;
                    Savemap.config &= ~3;
                    Savemap.config |= v;
                    SetSoundMode(v);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != SOUND_MONO) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config &= ~3;
                    Savemap.config |= v;
                    SetSoundMode(v);
                }
                break;
            case CONFIG_ROW_CONTROLLER:
                v = CONFIG_CONTROLLER(Savemap.config);
                if (g_Pad0KeysPressed & PAD_CIRCLE) {
                    if (v == 1) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ConfigState = CONFIG_STATE_BUTTONS;
                        g_ConfigButtonRow = 0;
                    }
                    break;
                }
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != 1) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v++;
                    Savemap.config = (Savemap.config & ~(3 << 2)) | (v << 2);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != 0) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config = (Savemap.config & ~(3 << 2)) | (v << 2);
                }
                break;
            case CONFIG_ROW_CURSOR:
                v = CONFIG_CURSOR(Savemap.config);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != 1) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v++;
                    Savemap.config = (Savemap.config & ~(3 << 4)) | (v << 4);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != 0) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config = (Savemap.config & ~(3 << 4)) | (v << 4);
                }
                break;
            case CONFIG_ROW_ATB:
                v = CONFIG_ATB(Savemap.config);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != 2) {
                    v++;
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    Savemap.config = (Savemap.config & ~(3 << 6)) | (v << 6);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != 0) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config = (Savemap.config & ~(3 << 6)) | (v << 6);
                }
                break;
            case CONFIG_ROW_BATTLE_SPEED:
                if ((g_Pad0Keys & PAD_RIGHT) && Savemap.battle_speed != 0xFF) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.battle_speed++;
                }
                if ((g_Pad0Keys & PAD_LEFT) && Savemap.battle_speed != 0) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.battle_speed--;
                }
                break;
            case CONFIG_ROW_BATTLE_MESSAGE:
                if ((g_Pad0Keys & PAD_RIGHT) && Savemap.battle_msg_speed != 0xFF) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.battle_msg_speed++;
                }
                if ((g_Pad0Keys & PAD_LEFT) && Savemap.battle_msg_speed != 0) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.battle_msg_speed--;
                }
                break;
            case CONFIG_ROW_FIELD_MESSAGE:
                if ((g_Pad0Keys & PAD_RIGHT) && Savemap.field_msg_speed != 0xFF) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.field_msg_speed++;
                }
                if ((g_Pad0Keys & PAD_LEFT) && Savemap.field_msg_speed != 0) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    Savemap.field_msg_speed--;
                }
                break;
            case CONFIG_ROW_CAMERA:
                v = CONFIG_CAMERA(Savemap.config);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != 1) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v++;
                    Savemap.config = (Savemap.config & ~(3 << 8)) | (v << 8);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != 0) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config = (Savemap.config & ~(3 << 8)) | (v << 8);
                }
                break;
            case CONFIG_ROW_MAGIC_ORDER:
                v = CONFIG_MAGIC_ORDER(Savemap.config);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && v != LEN(g_MagicOrders) - 1) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v++;
                    Savemap.config = (Savemap.config & ~(7 << 10)) | (v << 10);
                }
                if ((g_Pad0KeysRepeat & PAD_LEFT) && v != 0) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    v--;
                    Savemap.config = (Savemap.config & ~(7 << 10)) | (v << 10);
                }
                break;
            }
            break;
        case CONFIG_STATE_CORNER:
            if (g_Pad0KeysPressed & PAD_CROSS) {
                for (i = 0; i < NUM_MENU_COLOR; i++) {
                    g_MenuColors[i] = g_ConfigColors[i];
                }
                PlaySfx(SFX_MENU_BACK);
                g_ConfigState = CONFIG_STATE_LIST;
            } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
                g_ConfigState = CONFIG_STATE_COLOR;
                PlaySfx(SFX_MENU_CURSOR_MOVE);
            }
            break;
        case CONFIG_STATE_COLOR:
            k = g_ConfigMenuTables[CONFIG_STATE_CORNER].column * 3 + g_ConfigMenuTables[CONFIG_STATE_CORNER].row * 6 +
                g_ConfigMenuTables[CONFIG_STATE_COLOR].row;
            if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                g_ConfigState = CONFIG_STATE_CORNER;
            } else if (g_Pad0Keys & PAD_RIGHT) {
                if (g_ConfigColors[k] != 0xFF) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    g_ConfigColors[k]++;
                }
            } else if (g_Pad0Keys & PAD_LEFT) {
                if (g_ConfigColors[k] != 0) {
                    if (frame & 4) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    g_ConfigColors[k]--;
                }
            }
            break;
        case CONFIG_STATE_BUTTONS:
            if ((g_ConfigPadPressed & PAD_CROSS) && g_ConfigButtonRow == 0) {
                PlaySfx(SFX_MENU_BACK);
                g_ConfigState = CONFIG_STATE_LIST;
            } else if (g_ConfigButtonRow == 0) {
                if (g_ConfigPadPressed & PAD_START) {
                    g_ConfigButtonRow = 1;
                }
            } else if (g_ConfigPadPressed != 0) {
                if (GetPressedButton(g_ConfigPadPressed) != 0xFF) {
                    Savemap.button_config[g_ConfigButtons[g_ConfigButtonRow - 1]] =
                        GetPressedButton(g_ConfigPadPressed);
                } else if ((g_Pad0KeysRepeat & PAD_UP) && g_ConfigButtonRow != 1) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_ConfigButtonRow--;
                } else if ((g_Pad0KeysRepeat & PAD_DOWN) && g_ConfigButtonRow != NUM_CONFIG_BUTTONS) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_ConfigButtonRow++;
                } else if (g_Pad0KeysRepeat & (PAD_LEFT | PAD_RIGHT)) {
                    mask = 0;
                    for (v = 0; v < 3; v++) {
                        for (i = 0; i < LEN(Savemap.button_config); i++) {
                            if (g_RequiredButtonFunctions[v] == Savemap.button_config[i]) {
                                mask |= 1 << v;
                            }
                        }
                    }
                    if (mask == 7) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ConfigButtonRow = 0;
                        g_ConfigState = CONFIG_STATE_LIST;
                    } else {
                        PlaySfx(SFX_MENU_BAD);
                    }
                }
            }
            break;
        case CONFIG_STATE_4:
            break;
        }
    }
    g_ConfigPad.prevHeld = g_ConfigPad.held;
}

void CNFGMENU_Exit(void) {}
