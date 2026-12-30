//! PSYQ=3.3 CC1=2.7.2

#include <game.h>
#include <libapi.h>
#include <libgpu.h>
#include <kernel.h>
#include <romio.h>

#include "menu/savemenu.h"
#include <libetc.h>
#include "savemenu_private.h"

// The states are also the indices of their cursor tables.
typedef enum {
    SAVE_STATE_SLOT = 0,
    SAVE_STATE_FILE = 1,
    SAVE_STATE_CHECKING = 2,
    SAVE_STATE_CHECKING_WAIT = 3,
    SAVE_STATE_SAVING = 4,
    SAVE_STATE_FORMAT = 6,
    SAVE_STATE_CONFIRM = 7,
} SaveMenuState;

#ifdef MENU_LOCALIZED
#define SHIFT_JIS_DIGITS 0x20
#else
#define SHIFT_JIS_DIGITS 0x66
#endif

static s16 SaveGameToCard(s32 saveId);

s32 g_SaveFadeBrightness = 255;
MenuRect g_SaveSlotWindow = {150, 93, 64, 32};
#if defined(RETAIL_PAL_ES)
MenuRect g_SaveConfirmWindow = {72, 86, 221, 47};
#elif defined(MENU_LOCALIZED)
MenuRect g_SaveConfirmWindow = {82, 86, 201, 47};
#else
MenuRect g_SaveConfirmWindow = {104, 86, 156, 47};
#endif
u8 g_SaveFlags[4] = {0, 0, 0, 0}; // unused in the original
u8 g_BusterTim[40960]; // from the disc
#if defined(RETAIL_PAL_FR)
u8 g_SaveTitle[20] = {0x25, 0x4E, 0x52, 0x45, 0x47, 0x49, 0x53, 0x54, 0x52, 0x45, 0x52, 0xFF} /* "Enregistrer" */;
#elif defined(RETAIL_PAL_DE)
u8 g_SaveTitle[12] = {0x33, 0x50, 0x45, 0x49, 0x43, 0x48, 0x45, 0x52, 0x4E, 0xFF} /* "Speichern" */;
#elif defined(RETAIL_PAL_ES)
u8 g_SaveTitle[8] = {0x27, 0x55, 0x41, 0x52, 0x44, 0x41, 0x52, 0xFF} /* "Guardar" */;
#elif defined(MENU_LOCALIZED)
u8 g_SaveTitle[8] = {0x33, 0x41, 0x56, 0x45, 0xFF} /* "Save" */;
#else
u8 g_SaveTitle[8] = {0x5A, 0xD0, 0x04, 0xFF} /* "セーブ" */;
#endif
MenuRect g_SaveFileWindows[3] = {
    {278, 4, 86, 36},
    {184, 40, 180, 24},
    {0, 0, 364, 64},
};
MenuRect g_SaveTitleWindow = {278, 5, 86, 24};
u8 g_SaveSjisStar[] = "＊"; // unused in the original
// The Shift-JIS character for each character code of the game, two bytes each. Only the digits are used.
#ifdef MENU_LOCALIZED
u8 g_ShiftJisTable[] = "　！”＃＄％＆’（）＊＋，－．／０１２３４５６７８９：；＜＝＞？"
                       "＠ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ［￥］＾＿"
                       "※ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ｛｜｝～※"
                       "※※※※※※※※※※※※※※※※※※※※※※※※※※※※※※※※"
                       "※※※※※※※※スススススス※※※※※※※※※※※※※※※※※※"
                       "※※※※※※※※※…※※※※※※※※「」『』※※※…※※※※※※"
                       "※※※※※※※※※…※※※※※※※※※※※※※※※…※※※※※※"
                       "※※※※※※\x85\xAB※※…※※※※※※※※※※※※※※※…※※※※※※";
#else
u8 g_ShiftJisTable[] = "バばビびブぶベべボぼガがギぎグぐゲげゴごザざジじズずゼぜゾぞダだヂぢヅづデでドどヴパ"
                       "ぱピぴプぷペぺポぽ０１２３４５６７８９、。　ハはヒひフふヘへホほカかキきクくケけコこ"
                       "サさシしスすセせソそタたチちツつテてトとウうアあイいエえオおナなニにヌぬネねノのマま"
                       "ミみムむメめモもラらリりルるレれロろヤやユゆヨよワわンんヲをッっャゃュゅョょァぁィぃ"
                       "ゥぅェぇォぉ！？『』．＋ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ・＊ー～"
                       "…％／：＆【】\x86\xA5→αβ「」（）－＝＊＊＊\x85\xAB"
#ifndef RETAIL_JP_INT
                       "\0\0必殺技地獄火炎裁雷大怒斬鉄剣槍海衝"
                       "聖審判転生改暗黒釜天崩壊零式自爆使放射臭息死宣告凶破晄撃画龍晴点睛超究武神覇癒風邪気"
                       "封印吹烙星守護命鼓動福音掌打水面蹴乱闘合体疾迅明鏡止抜山蓋世血祭鎧袖一触者滅森羅万象"
                       "装備器攻魔法召喚獣呼出持相手物確率弱投付与変化片方行決定分直前真似覚列後位置防御発回"
                       "連続敵全即効果尾毒消金針乙女興奮剤鎮静能薬英雄榴弾右腕砂時計糸戦惑草牙南極冷結晶電鳥"
                       "角有害質爪光月反巨目砲重力球空双野菜実兵単毛茶色髪\0\0\0\0安香花会員蜂蜜館下着入先不"
                       "子供屋商品景交換階模型部離場所仲間無制限殿様秘氷河図何材料雪上進事古代種鍵娘紙町住奥"
                       "眠楽最初村雨釘陸吉揮叢雲軍異常通威父蛇矛青偃刀戟十字裏車円輪卍折鶴倶戴螺貝突銀玉正宗"
                       "具甲烈属性吸収半減土高級状態縁闇睡石徐々的指混呪開始歩復盗小治理同速遅逃去視複味沈黙"
                       "還倍数瀕取返人今差誰当拡散飛以外暴避振身中旋津波育機械擲炉新両本君洞内作警特殊板強穴"
                       "隊族亡霊鎖足刃頭怪奇虫跳侍左首潜長親衛塔宝条像忍謎般見報充填完了銃元経験値終獲得名悲"
                       "蛙操成費背切替割\0\0由閉記憶選番街底忘都過艇路運搬船墓心港末宿西道艦家乗竜巻迷宮絶壁"
                       "支社久件想秒予多落受組余系標起迫日勝形引現解除磁互口廃棄汚染液活令副隠主斉登温泉百段"
                       "熱走急降奪響嵐移危戻遠吠軟骨言葉震叫噴舞狩粉失敗眼激盤逆鱗踏喰盾叩食凍退木吐線魅押潰"
                       "曲翼教皇太陽界案挑援赤往殴意東北参知聞来仕別集信用思毎悪枯考然張好伍早各独配腐話帰永"
                       "救感故売浮市加流約宇礼束母男年待宙立残俺少精士私険関倒休我許郷助要問係旧固荒稼良議導"
                       "夢追説声任柱満未顔旅"
#endif
    ;
#endif
// The memory card icons, a TIM for each save file
u8 g_SaveIconTims[15212]; // from the disc
s32 g_TitleResult;
u8 g_SaveWork[4];    // unused in the original
s32 g_SaveScanCount; // write-only, unused in the original
s32 g_SaveTimer;
s32 g_SaveScanInitial;
s32 g_SaveScanFileIndex;
s32 g_SaveFadeState;
s32 g_SaveBufferIndex;
s32 g_SaveStandalone; // opened by the field script, not from the main menu
DRAWENV g_SaveDrawEnv[2];
DISPENV g_SaveDispEnv[2];
MenuTable g_SaveMenuTables[10];
s32 g_SaveState;
OT_TYPE* g_SaveActiveOT;
OT_TYPE g_SaveOrderingTable[2][1];
s32 g_SaveCardWait; // frames in which a missing card may still be found
SaveHeader g_SaveHeaders[NUM_SAVE_FILES_PER_CARD];
s32 g_SaveFileIndex;

#include "../menu_sound.inc"

#define MenuDoFade SaveMenuDoFade
#define g_MenuFadeLevel g_SaveFadeBrightness
#include "../menu_fade.inc"
#undef g_MenuFadeLevel
#undef MenuDoFade

void SAVEMENU_Init(u8 standalone) {
    g_SaveCardWait = 240;
    g_SaveStandalone = standalone;
    g_SaveState = SAVE_STATE_SLOT;
    SysMenuSetCursorMovement(&g_SaveMenuTables[SAVE_STATE_SLOT], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, WRAP_NONE, WRAP_SAME,
                             SCROLL_NONE);
    SysMenuStoreFontPageVram(g_SaveFontVramBackup);
    SysMenuStoreAvatarClutVram(g_SaveAvatarClutVramBackup);
    SysMenuLoadAvatars();
    SaveInitCardEvents();
}

static void SaveMenuClose(void) {
    SysMenuRestoreFontPageVram(g_SaveFontVramBackup);
    SysMenuRestoreAvatarClutVram(g_SaveAvatarClutVramBackup);
    SaveCleanupCardEvents();
}

// Draws and runs the menu for one frame. Nothing sets the result, which SAVEMENU_Main hands on.
int SAVEMENU_HandleSave(s32 frame) {
    MenuRect win;
    RECT rect;
    s32 width;
    s32 promptWidth;
    s32 formatStatus;
    s32 i; // row on screen, then previous scroll offset or the result of reading a header
    s32 green;
    s32 blue;
    s32 red;
    s32 rowsToDraw;
    s32 saveId;
#if defined(MENU_LOCALIZED) || defined(RETAIL_JP_INT)
    s32 dimension; // width of a window or label, or cursor y
#endif

    if (g_SaveStandalone == 0) {
        SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    } else if (g_SaveFadeState == MENU_FADE_IN) {
        if (SaveMenuDoFade(-SAVE_FADE_STEP) == 0) {
            g_SaveFadeState = MENU_FADE_ACTIVE;
        }
    } else if (g_SaveFadeState == MENU_FADE_OUT) {
        if (SaveMenuDoFade(SAVE_FADE_STEP) == 255) {
            g_SaveFadeState = MENU_FADE_DONE;
        }
    }
    if (SysMenuGetMenuListState() == MENU_LIST_CLOSED || (g_SaveStandalone && g_SaveFadeState == MENU_FADE_ACTIVE)) {
        if (!SysMenuIsWindowActive()) {
            if (g_SaveState >= SAVE_STATE_SLOT && g_SaveState < SAVE_STATE_CHECKING) {
                SaveFetchAllCardStatus(frame);
            }
            if (g_SaveCardWait) {
                g_SaveCardWait--;
            }
        }
    }
    // Draw the current screen before processing a button press or advancing the card scan.
    SysMenuDebugMark(0x80);
    switch (g_SaveState) {
    case SAVE_STATE_SLOT:
#ifdef SAVE_FIT_SLOTS
        dimension = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_SLOT_2]) + 16;
        g_SaveSlotWindow.x = 182 - dimension / 2;
        g_SaveSlotWindow.w = dimension;
#endif
        SysMenuDrawCursor(g_SaveSlotWindow.x - 18,
                          g_SaveSlotWindow.y + 6 + (g_SaveMenuTables[SAVE_STATE_SLOT].row * 12));
        SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_SELECT_SLOT], TEXT_WHITE);
#ifdef MENU_LOCALIZED
        DRAW_CARD_SLOTS(g_SaveSlotWindow, rect);
#else
        SysMenuDraw8widthFont(g_SaveSlotWindow.x + 8, g_SaveSlotWindow.y + 6, g_SaveLabels[SAVE_STR_SLOT_1],
                              g_MemCardSlotStatus[CARD_SLOT_1][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);
        SysMenuDraw8widthFont(g_SaveSlotWindow.x + 8, g_SaveSlotWindow.y + 18, g_SaveLabels[SAVE_STR_SLOT_2],
                              g_MemCardSlotStatus[CARD_SLOT_2][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        SysMenuDrawWindow(&g_SaveSlotWindow);
#endif
        break;
    case SAVE_STATE_CONFIRM:
#ifdef SAVE_FIT_CONFIRM
        dimension = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_CONFIRM_SAVE]) + 16;
        g_SaveConfirmWindow.x = 182 - dimension / 2;
#ifdef RETAIL_JP_INT
        g_SaveConfirmWindow.y = 86;
#endif
        g_SaveConfirmWindow.w = dimension;
#ifdef RETAIL_JP_INT
        g_SaveConfirmWindow.h = 47;
#endif
#endif
        SysMenuDrawCursor(g_SaveConfirmWindow.x + 22,
                          21 + g_SaveConfirmWindow.y + g_SaveMenuTables[SAVE_STATE_CONFIRM].row * 12);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        SysMenuDrawString(g_SaveConfirmWindow.x + 10, g_SaveConfirmWindow.y + 6, g_SaveLabels[SAVE_STR_CONFIRM_SAVE],
                          TEXT_WHITE);
        SysMenuDrawString(g_SaveConfirmWindow.x + 48, g_SaveConfirmWindow.y + 19, g_SaveLabels[SAVE_STR_YES],
                          TEXT_WHITE);
        SysMenuDrawString(g_SaveConfirmWindow.x + 48, g_SaveConfirmWindow.y + 31, g_SaveLabels[SAVE_STR_NO],
                          TEXT_WHITE);
        SysMenuDrawWindow(&g_SaveConfirmWindow);
        // Keep the selected file visible behind the confirmation window.
        /* fallthrough */
    case SAVE_STATE_FILE:
        if (!g_MemCardSlotStatus[g_SaveMenuTables[SAVE_STATE_SLOT].row][CARD_STATUS_INSERTED]) {
            g_SaveState = SAVE_STATE_SLOT;
        } else {
            SysMenuSavePoly();
            if (g_SaveStandalone == 0) {
                SysMenuSetPoly(g_SavePolys[g_MenuRenderBufferIndex]);
            } else {
                SysMenuSetPoly(g_SavePolys[g_SaveBufferIndex]);
            }
            if (g_SaveState != SAVE_STATE_CONFIRM || (frame & 2)) {
#ifdef RETAIL_JP_INT
                dimension = (g_SaveMenuTables[SAVE_STATE_FILE].row * SAVE_ROW_HEIGHT) + SAVE_CURSOR_Y;
                SysMenuDrawCursor(8, dimension);
#else
                SysMenuDrawCursor(8, (g_SaveMenuTables[SAVE_STATE_FILE].row * SAVE_ROW_HEIGHT) + SAVE_CURSOR_Y);
#endif
            }
            rowsToDraw = !g_SaveMenuTables[SAVE_STATE_FILE].scrolling ? SAVE_VISIBLE_ROWS : SAVE_VISIBLE_ROWS + 1;
            for (i = 0; i < rowsToDraw; i++) {
#ifdef RETAIL_JP_INT
                // Loading accepts either release, but the save screen shows International files only.
                if ((g_SaveFileMask >> ((i + g_SaveMenuTables[SAVE_STATE_FILE].rowOffset) * 2)) & SAVE_INTERNATIONAL) {
#else
                if (SaveFilePresent(i + g_SaveMenuTables[SAVE_STATE_FILE].rowOffset)) {
#endif
                    SysMenuStoreWindowColor();
                    SaveDrawSlot(0, SAVE_ROW_Y(g_SaveMenuTables[SAVE_STATE_FILE], i, SAVE_LIST_TOP),
                                 i + g_SaveMenuTables[SAVE_STATE_FILE].rowOffset);
                    SysMenuRestoreWindowColor();
                } else {
                    SysMenuDrawString(50, SAVE_ROW_Y(g_SaveMenuTables[SAVE_STATE_FILE], i, SAVE_EMPTY_LABEL_Y),
                                      g_SaveLabels[SAVE_STR_EMPTY], TEXT_YELLOW);
                    SysMenuCopyWindowRect(&win, &g_SaveFileWindows[2]);
                    SysMenuMoveWindowRect(&win, 0, SAVE_ROW_Y(g_SaveMenuTables[SAVE_STATE_FILE], i, SAVE_LIST_TOP));
                    SysMenuDrawWindow(&win);
                }
            }
            SysMenuDebugMark(0x80);
            setRECT(&rect, 0, SAVE_LIST_TOP, 364, 195);
            if (g_SaveStandalone == 0) {
                SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
            } else {
                SysMenuSetDrawenv(&g_SaveDrawEnv[g_SaveBufferIndex], &rect);
            }
            SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_SELECT_FILE], TEXT_WHITE);
#ifdef MENU_LOCALIZED
            SysMenuDrawString(206, 11, g_SaveLabels[SAVE_STR_FILE], TEXT_YELLOW);
            dimension = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_FILE]);
            SysMenuDrawString(208 + dimension, 11,
#else
            SysMenuDrawString(210, 11, g_SaveLabels[SAVE_STR_FILE], TEXT_YELLOW);
            SysMenuDrawString(252, 11,
#endif
                              g_SaveLabels[SAVE_STR_NUMBERS + g_SaveMenuTables[SAVE_STATE_FILE].row +
                                           g_SaveMenuTables[SAVE_STATE_FILE].rowOffset],
                              TEXT_WHITE);
            SysMenuSetWindowRect(&win, 200, 5, 78, 24);
            SysMenuDrawWindow(&win);
            SysMenuRestorePoly();
        }
        break;
    case SAVE_STATE_CHECKING:
    case SAVE_STATE_CHECKING_WAIT:
        if (g_SaveState == SAVE_STATE_CHECKING) {
            red = 64;
            green = 32;
            blue = 160;
        } else {
            red = 224;
            green = 128;
            blue = 0;
        }
        SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_CHECKING_CARD], TEXT_WHITE);
        if (g_SaveScanInitial == 0) {
            SysMenuDrawProgressBar(122, 117, (g_SaveScanFileIndex + 1) * 8, 8, red, green, blue);
            setRECT(&rect, 0, 0, 255, 255);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
        }
        SysMenuSetWindowRect(&win, 112, 109, 140, 24);
        SysMenuDrawWindow(&win);
        break;
    case SAVE_STATE_SAVING:
        width = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_SAVING]) + 16;
        SysMenuDrawString(190 - width / 2, 115, g_SaveLabels[SAVE_STR_SAVING], TEXT_WHITE);
        SysMenuSetWindowRect(&win, 182 - width / 2, 109, width, 24);
        SysMenuDrawWindow(&win);
        break;
    case SAVE_STATE_FORMAT:
#ifdef MENU_LOCALIZED
        if (frame & 2) {
            SysMenuDrawCursor(g_SaveSlotWindow.x - 18,
                              g_SaveSlotWindow.y + 6 + g_SaveMenuTables[SAVE_STATE_SLOT].row * 12);
        }
        DRAW_CARD_SLOTS(g_SaveSlotWindow, rect);
#endif
        SysMenuDrawString(10, 11, g_SaveFormatStrings[SAVE_FORMAT_STR_UNFORMATTED], TEXT_WHITE);
        promptWidth = SysGetSingleStringWidth(g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT]) + 16;
#ifdef MENU_LOCALIZED
        SysMenuDrawString(190 - promptWidth / 2, g_SaveSlotWindow.h + 99, g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT],
                          TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, g_SaveSlotWindow.h + 112, g_SaveLabels[SAVE_STR_YES], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, g_SaveSlotWindow.h + 124, g_SaveLabels[SAVE_STR_NO], TEXT_WHITE);
        SysMenuDrawCursor(200 - promptWidth / 2,
                          (g_SaveMenuTables[SAVE_STATE_FORMAT].row * 12 + 115) + g_SaveSlotWindow.h);
        SysMenuSetWindowRect(&win, 182 - promptWidth / 2, g_SaveSlotWindow.h + 93, promptWidth, 48);
#else
        SysMenuDrawString(190 - promptWidth / 2, 91, g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, 104, g_SaveLabels[SAVE_STR_YES], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, 116, g_SaveLabels[SAVE_STR_NO], TEXT_WHITE);
        SysMenuDrawCursor(200 - promptWidth / 2, 107 + (g_SaveMenuTables[SAVE_STATE_FORMAT].row * 12));
        SysMenuSetWindowRect(&win, 182 - promptWidth / 2, 85, promptWidth, 48);
#endif
        SysMenuDrawWindow(&win);
        break;
    }
    if (g_SaveStandalone != 0) {
        SysMenuDebugMark(0x80);
        SysMenuDrawString(294, 11, g_SaveTitle, TEXT_WHITE);
        SysMenuDrawWindow(&g_SaveTitleWindow);
    }
    SysMenuSetWindowRect(&win, 0, 5, 364, 24);
    SysMenuDrawWindow(&win);
    if (!(g_SaveStandalone == 0 && SysMenuGetMenuListState() == MENU_LIST_CLOSED) &&
        (g_SaveStandalone == 0 || g_SaveFadeState != MENU_FADE_ACTIVE)) {
        return 0;
    }
    if (SysMenuIsWindowActive()) {
        return 0;
    }
    switch (g_SaveState) {
    case SAVE_STATE_SLOT:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_MemCardSlotStatus[g_SaveMenuTables[SAVE_STATE_SLOT].row][CARD_STATUS_INSERTED]) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                if (g_MemCardSlotStatus[g_SaveMenuTables[SAVE_STATE_SLOT].row][CARD_STATUS_UNFORMATTED]) {
                    g_SaveState = SAVE_STATE_FORMAT;
                    SysMenuSetCursorMovement(&g_SaveMenuTables[SAVE_STATE_FORMAT], 0, PROMPT_NO, 1, 2, 0, 0, 1, 2, 0, 0,
                                             WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                } else {
                    g_SaveState = SAVE_STATE_CHECKING;
                    g_SaveScanFileIndex = 0;
                    g_SaveScanCount = 0;
                    g_SaveFileMask = 0;
                    g_SaveScanInitial = 1;
                    g_SaveTimer = 60;
                    SysMenuSetCursorMovement(&g_SaveMenuTables[SAVE_STATE_FILE], 0, 0, 1, SAVE_VISIBLE_ROWS, 0, 0, 1,
                                             NUM_SAVE_FILES_PER_CARD, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
                }
            } else {
                PlaySfx(SFX_MENU_BAD);
                SysMenuRequestAddWindow(!g_SaveCardWait ? g_SaveErrorStrings[SAVE_ERROR_STR_NO_CARD]
                                                        : g_SaveFormatStrings[SAVE_FORMAT_STR_DETECTING],
                                        TEXT_WHITE);
            }
        } else {
            SysMenuHandleButtons(&g_SaveMenuTables[SAVE_STATE_SLOT]);
            if (g_SaveStandalone != 0) {
                if (g_Pad0KeysPressed & PAD_CROSS) {
                    PlaySfx(SFX_MENU_BACK);
                    g_SaveFadeState = MENU_FADE_OUT;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                SaveMenuClose();
                SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
                SysMenuLoadMenuFileById(YAMA_NONE);
            }
        }
        break;
    case SAVE_STATE_FILE:
        i = g_SaveMenuTables[SAVE_STATE_FILE].scrollAnimY;
        SaveHandleScrollCursor(&g_SaveMenuTables[SAVE_STATE_FILE]);
        if ((g_SaveMenuTables[SAVE_STATE_FILE].scrollAnimY == 0) && (i == 0)) {
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                g_SaveState = SAVE_STATE_CONFIRM;
                SysMenuSetCursorMovement(&g_SaveMenuTables[SAVE_STATE_CONFIRM], 0, PROMPT_YES, 1, 2, 0, 0, 1, 2, 0, 0,
                                         WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                PlaySfx(SFX_MENU_CURSOR_MOVE);
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                g_SaveState = SAVE_STATE_SLOT;
            }
        }
        break;
    case SAVE_STATE_CHECKING:
        if (g_SaveTimer == 0) {
            if (g_SaveScanInitial) {
                g_SaveTimer = 0;
                g_SaveScanInitial = 0;
                g_SaveFileMask = GetSaveFileMask(g_SaveMenuTables[SAVE_STATE_SLOT].row);
            } else {
                if (SaveFilePresent(g_SaveScanFileIndex)) {
                    i = SaveFetchHeader(g_SaveMenuTables[SAVE_STATE_SLOT].row, g_SaveScanFileIndex);
                } else {
                    i = 0;
                }
                g_SaveScanFileIndex++;
                if (i) {
                    g_SaveState = SAVE_STATE_SLOT;
                    SysMenuRequestAddWindow(g_SaveErrorStrings[SAVE_ERROR_STR_UNREADABLE], TEXT_RED);
                }
                // Original bug: goes on to the files even if the last one was unreadable.
                if (g_SaveScanFileIndex == NUM_SAVE_FILES_PER_CARD) {
                    g_SaveScanFileIndex = NUM_SAVE_FILES_PER_CARD - 1;
                    g_SaveState = SAVE_STATE_CHECKING_WAIT;
                    g_SaveTimer = SAVE_TRANSITION_DELAY;
                    PlaySfx(SFX_MENU_CONFIRMED);
                }
            }
        } else {
            g_SaveTimer--;
        }
        break;
    case SAVE_STATE_CHECKING_WAIT:
        if (g_SaveTimer == 0) {
            g_SaveState = SAVE_STATE_FILE;
        }
        g_SaveTimer--;
        break;
    case SAVE_STATE_SAVING:
        if (g_SaveTimer != 0) {
            g_SaveTimer--;
            return 0;
        }
        g_SaveState = SAVE_STATE_FILE;
        saveId = g_SaveMenuTables[SAVE_STATE_FILE].row + g_SaveMenuTables[SAVE_STATE_FILE].rowOffset;
        if (g_SaveMenuTables[SAVE_STATE_SLOT].row != 0) {
            saveId |= CARD_PORT_STRIDE;
        }
        if (!SaveGameToCard(saveId)) {
            PlaySfx(SFX_MENU_SUCCESS);
            SysMenuRequestAddWindow(g_SaveLabels[SAVE_STR_SAVED], TEXT_WHITE);
#ifdef RETAIL_JP_INT
            g_SaveFileMask |= SAVE_INTERNATIONAL << ((g_SaveMenuTables[SAVE_STATE_FILE].row +
                                                      g_SaveMenuTables[SAVE_STATE_FILE].rowOffset) *
                                                     2);
#else
            g_SaveFileMask |=
                1 << (g_SaveMenuTables[SAVE_STATE_FILE].row + g_SaveMenuTables[SAVE_STATE_FILE].rowOffset);
#endif
        } else {
            // All write failures use the same card-full message.
            PlaySfx(SFX_MENU_BAD);
            SysMenuRequestAddWindow(g_SaveErrorStrings[SAVE_ERROR_STR_CARD_FULL], TEXT_WHITE);
        }
        break;
    case SAVE_STATE_FORMAT:
        SysMenuHandleButtons(&g_SaveMenuTables[SAVE_STATE_FORMAT]);
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_SaveMenuTables[SAVE_STATE_FORMAT].row != PROMPT_YES) {
                g_SaveState = SAVE_STATE_SLOT;
                PlaySfx(SFX_MENU_BACK);
            } else {
                if (g_SaveMenuTables[SAVE_STATE_SLOT].row) {
                    formatStatus = format("bu10:");
                } else {
                    formatStatus = format("bu00:");
                }
                g_SaveState = SAVE_STATE_SLOT;
                if (formatStatus == 1) {
                    g_MemCardSlotStatus[g_SaveMenuTables[SAVE_STATE_SLOT].row][CARD_STATUS_UNFORMATTED] = 0;
                    SysMenuRequestAddWindow(g_SaveFormatStrings[SAVE_FORMAT_STR_DONE], TEXT_WHITE);
                    PlaySfx(SFX_MENU_SUCCESS);
                } else {
                    SysMenuRequestAddWindow(g_SaveFormatStrings[SAVE_FORMAT_STR_FAILED], TEXT_WHITE);
                    PlaySfx(SFX_MENU_BAD);
                }
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            g_SaveState = SAVE_STATE_SLOT;
            PlaySfx(SFX_MENU_BACK);
        }
        break;
    case SAVE_STATE_CONFIRM:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            switch (g_SaveMenuTables[SAVE_STATE_CONFIRM].row) {
            case PROMPT_YES:
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                g_SaveState = SAVE_STATE_SAVING;
                g_SaveTimer = SAVE_TRANSITION_DELAY;
                break;
            case PROMPT_NO:
                PlaySfx(SFX_MENU_BACK);
                g_SaveState = SAVE_STATE_FILE;
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            g_SaveState = SAVE_STATE_FILE;
            PlaySfx(SFX_MENU_BACK);
        } else {
            SysMenuHandleButtons(&g_SaveMenuTables[SAVE_STATE_CONFIRM]);
        }
        break;
    }
    return 0;
}

s32 SAVEMENU_Main(void) {
    s32 ret;
    s32 i;

    SysMenuCreateDrawenvDispenv(g_SaveDrawEnv, g_SaveDispEnv);
    i = 0;
    g_SaveFadeState = MENU_FADE_IN;
    SAVEMENU_Init(1);
    g_SaveBufferIndex = 0;
    while (1) {
        InputUpdateKeyStates();
        SysMenuSetPoly(g_MenuPolyBuffers[g_SaveBufferIndex]);
        g_SaveActiveOT = g_SaveOrderingTable[g_SaveBufferIndex];
        ClearOTag(g_SaveActiveOT, 1);
        SysMenuSetOtag(g_SaveActiveOT);
        SysMenuDrawAddWindow();
        ret = SAVEMENU_HandleSave(i);
        if (g_SaveFadeState == MENU_FADE_DONE) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&g_SaveDispEnv[g_SaveBufferIndex]);
        PutDrawEnv(&g_SaveDrawEnv[g_SaveBufferIndex]);
        DrawOTag(g_SaveActiveOT);
        g_SaveBufferIndex ^= 1;
        i++;
    }
    SaveMenuClose();
    VSync(0);
    PutDispEnv(&g_SaveDispEnv[0]);
    PutDrawEnv(&g_SaveDrawEnv[0]);
    VSync(0);
    PutDispEnv(&g_SaveDispEnv[1]);
    PutDrawEnv(&g_SaveDrawEnv[1]);
    return ret;
}

u16 SaveCalcChecksum(u16 len, u8* data) {
    u16 i, j;
    s32 sum = 0xFFFF;
    for (i = 0; i < len; i++) {
        sum ^= data[i] << 8;
        for (j = 0; j < 8; j++) {
            if (sum & 0x8000) {
                sum = (sum * 2) ^ 0x1021;
            } else {
                sum *= 2;
            }
        }
    }
    return ~sum;
}

void SaveInitCardEvents(void) {
    s32 i;

    if (g_MemcardInitialized == 0) {
        EnterCriticalSection();
        g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_SUCCESS] = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_ERROR] = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_TIMEOUT] = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_NEW_CARD] = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_SUCCESS] = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_ERROR] = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_TIMEOUT] = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
        g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_NEW_CARD] = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, NULL);
        InitCARD(1);
        StartCARD();
        ChangeClearPAD(0);
        _bu_init();
        _card_auto(0);
        for (i = 0; i < LEN(g_MemcardEvents); i++) {
            EnableEvent(g_MemcardEvents[i]);
        }
        ExitCriticalSection();
        g_MemcardInitialized = 1;
    }
    for (i = 0; i < NUM_CARD_SLOTS; i++) {
        g_MemCardSlotStatus[i][CARD_STATUS_INSERTED] = 0;
        g_MemCardSlotStatus[i][CARD_STATUS_ERROR] = 0;
        g_MemCardSlotStatus[i][CARD_STATUS_UNFORMATTED] = 0;
    }
}

void SaveCleanupCardEvents(void) {}

// Unused in the original.
static void PollCardEvent(s32 unused, s32 event) { TestEvent(g_MemcardEvents[event]); }

static s32 IsSameString(u8* a, u8* b) {
    while (1) {
        if (*a++ != *b++) {
            return 0;
        }
        if (!*a && !*b) {
            return 1;
        }
    }
}

#if defined(RETAIL_USA)
#define SAVE_PREFIX "BASCUS-94163FF7-S"
#elif defined(RETAIL_PAL)
#define SAVE_PREFIX "BESCES-00867FF7-S"
#elif defined(RETAIL_PAL_FR)
#define SAVE_PREFIX "BESCES-00868FF7-S"
#elif defined(RETAIL_PAL_DE)
#define SAVE_PREFIX "BESCES-00869FF7-S"
#elif defined(RETAIL_PAL_ES)
#define SAVE_PREFIX "BESCES-00900FF7-S"
#else
#define SAVE_PREFIX "BISLPS-00700FF7-S"
#endif
char* g_SaveFileNames[NUM_SAVE_FILES_PER_CARD] = {
    SAVE_PREFIX "01", SAVE_PREFIX "02", SAVE_PREFIX "03", SAVE_PREFIX "04", SAVE_PREFIX "05",
    SAVE_PREFIX "06", SAVE_PREFIX "07", SAVE_PREFIX "08", SAVE_PREFIX "09", SAVE_PREFIX "10",
    SAVE_PREFIX "11", SAVE_PREFIX "12", SAVE_PREFIX "13", SAVE_PREFIX "14", SAVE_PREFIX "15",
};
#ifdef RETAIL_JP_INT
char* g_InternationalFileNames[NUM_SAVE_FILES_PER_CARD] = {
    "BISLPS-01057FF7-S01", "BISLPS-01057FF7-S02", "BISLPS-01057FF7-S03", "BISLPS-01057FF7-S04", "BISLPS-01057FF7-S05",
    "BISLPS-01057FF7-S06", "BISLPS-01057FF7-S07", "BISLPS-01057FF7-S08", "BISLPS-01057FF7-S09", "BISLPS-01057FF7-S10",
    "BISLPS-01057FF7-S11", "BISLPS-01057FF7-S12", "BISLPS-01057FF7-S13", "BISLPS-01057FF7-S14", "BISLPS-01057FF7-S15",
};
#endif
s32 g_SaveNameLength = 0; // limit of CopyName

// "bu10:" is memory card slot 2, "bu00:" slot 1; the wildcard lists every
// file on the card.
static const char s_SaveSearchCard2[] = "bu10:*";
static const char s_SaveSearchCard1[] = "bu00:*";
static const char s_SavePathCard2[] = "bu10:%s";
static const char s_SavePathCard1[] = "bu00:%s";

// Titles the card manager shows, in Shift-JIS. The playing time replaces the digits after the last slash.
#ifdef MENU_LOCALIZED
#define SAVE_TITLE_TIME 0x16
#define SAVE_TITLE_PREFIX "ＦＦ７／ＳＡＶＥ"
#elif defined(RETAIL_JP_INT)
#define SAVE_TITLE_TIME 0x16
#define SAVE_TITLE_PREFIX "ＦＦ７Ｉ／セーブ"
#else
#define SAVE_TITLE_TIME 0x14
#define SAVE_TITLE_PREFIX "ＦＦ７／セーブ"
#endif
u8* g_SaveFileTitles[NUM_SAVE_FILES_PER_CARD] = {
    SAVE_TITLE_PREFIX "０１／００：００", SAVE_TITLE_PREFIX "０２／００：００", SAVE_TITLE_PREFIX "０３／００：００",
    SAVE_TITLE_PREFIX "０４／００：００", SAVE_TITLE_PREFIX "０５／００：００", SAVE_TITLE_PREFIX "０６／００：００",
    SAVE_TITLE_PREFIX "０７／００：００", SAVE_TITLE_PREFIX "０８／００：００", SAVE_TITLE_PREFIX "０９／００：００",
    SAVE_TITLE_PREFIX "１０／１１：１１", SAVE_TITLE_PREFIX "１１／１１：１１", SAVE_TITLE_PREFIX "１２／１１：１１",
    SAVE_TITLE_PREFIX "１３／１１：１１", SAVE_TITLE_PREFIX "１４／１１：１１", SAVE_TITLE_PREFIX "１５／１１：１１",
};

// Returns a bitmask of the save files on the memory card in `cardSlot`, bit N for
// file N + 1. The International release keeps two bits for each file instead,
// SAVE_ORIGINAL and SAVE_INTERNATIONAL. Tries up to 100 times to find a first
// file, and gives up with an empty mask.
#ifdef RETAIL_JP_INT
u32 GetSaveFileMask(s32 cardSlot) {
#else
u16 GetSaveFileMask(s32 cardSlot) {
#endif
    struct DIRENTRY dirEntry;
    s32 i;
    struct DIRENTRY* entry;
#ifdef RETAIL_JP_INT
    u32 fileMask;
#else
    u16 fileMask;
#endif

    fileMask = 0;
    for (i = 0; i < 100; i++) {
        if (cardSlot) {
            entry = firstfile((char*)s_SaveSearchCard2, &dirEntry);
        } else {
            entry = firstfile((char*)s_SaveSearchCard1, &dirEntry);
        }
        if (entry) {
            break;
        }
    }

    if (entry) {
        while (entry) {
            for (i = 0; i < NUM_SAVE_FILES_PER_CARD; i++) {
                if (IsSameString(entry->name, g_SaveFileNames[i]) != 0) {
#ifdef RETAIL_JP_INT
                    fileMask |= SAVE_ORIGINAL << (i * 2);
                } else if (IsSameString(entry->name, g_InternationalFileNames[i]) != 0) {
                    fileMask |= SAVE_INTERNATIONAL << (i * 2);
#else
                    fileMask |= 1 << i;
#endif
                }
            }
            entry = nextfile(entry);
        }
    } else {
        fileMask = 0;
    }
    return fileMask;
}

// Save IDs pack the card in bit 4 and the zero-based file index in the low nibble.
// The displayed numbers and file names start at 01. The index ranges from 0 to 14.
#define SAVE_FILE_INDEX(saveId) ((saveId) & (CARD_PORT_STRIDE - 1))
#define CARD_IO_RETRIES 30
#define CARD_DELETE_ATTEMPTS 10
#define CARD_PREVIEW_BYTES 0x80 // first transfer unit of the save after the card header

// The same result number denotes different failures on reads and writes.
typedef enum {
    CARD_IO_OK,
    CARD_IO_OPEN_FAILED,
    CARD_IO_TRANSFER_FAILED,
} CardReadResult;

typedef enum {
    CARD_WRITE_OK,
    CARD_CREATE_FAILED,
    CARD_WRITE_OPEN_FAILED,
    CARD_WRITE_FAILED,
} CardWriteResult;

SaveHeader* SaveGetHeader(s32 file) { return &g_SaveHeaders[file]; }

#ifdef RETAIL_JP_INT
#define SAVE_FILE_KIND(saveId)                                                                                         \
    ((g_SaveFileMask >> (SAVE_FILE_INDEX(saveId) * 2)) & (SAVE_ORIGINAL | SAVE_INTERNATIONAL))

// When both releases use the same file number, prefer the International save.
static inline void FormatLoadPath(char* path, s32 saveId, u8 kind) {
    if (saveId & CARD_PORT_STRIDE) {
        if (kind == SAVE_ORIGINAL) {
            sprintf(path, s_SavePathCard2, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
        } else {
            sprintf(path, s_SavePathCard2, g_InternationalFileNames[SAVE_FILE_INDEX(saveId)]);
        }
    } else {
        if (kind == SAVE_ORIGINAL) {
            sprintf(path, s_SavePathCard1, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
        } else {
            sprintf(path, s_SavePathCard1, g_InternationalFileNames[SAVE_FILE_INDEX(saveId)]);
        }
    }
}
#endif

s32 LoadSaveHeader(s32 saveId) {
    struct DIRENTRY unused; // stack space of the original
#ifdef RETAIL_JP_INT
    u8 kind = SAVE_FILE_KIND(saveId);
#endif
    char path[32];
    s32 fd;
    s32 readCount;
    s32 readRetry;
    u8* headerSrc;
    u8* headerDst;
    SaveHeader* headers;
    s32 file;

    // The slot preview needs only the SaveHeader, which is in the first 0x80 bytes of the save.
    g_SaveBytesRemaining = sizeof(MemcardFileHeader) + CARD_PREVIEW_BYTES;
#ifdef RETAIL_JP_INT
    FormatLoadPath(path, saveId, kind);
#else
    if (saveId & CARD_PORT_STRIDE) {
        sprintf(path, s_SavePathCard2, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
    } else {
        sprintf(path, s_SavePathCard1, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
    }
#endif
    fd = open(path, FREAD);
    if (fd == -1) {
        return CARD_IO_OPEN_FAILED;
    }
    readRetry = CARD_IO_RETRIES;
    while ((readCount = read(fd, &g_SaveFile, g_SaveBytesRemaining)) != g_SaveBytesRemaining) {
        readRetry--;
        if (readCount != -1) {
            // Original bug: the rest is then read to the start of g_SaveFile, and so in LoadSaveFile.
            g_SaveBytesRemaining -= readCount;
        }
        if (readRetry == 0) {
            close(fd);
            return CARD_IO_TRANSFER_FAILED;
        }
    }
    close(fd);
    file = SAVE_FILE_INDEX(saveId);
    headers = g_SaveHeaders;
    headerDst = (u8*)&headers[file];
    headerSrc = (u8*)&g_SaveFile.save;
    memcpy(headerDst, headerSrc, sizeof(SaveHeader));
    return CARD_IO_OK;
}

s16 LoadSaveFile(s32 saveId) {
    struct DIRENTRY unused; // stack space of the original
#ifdef RETAIL_JP_INT
    u8 kind;
#endif
    char path[32];
    s32 fd;
    s32 readCount;
    s32 readRetry;
#ifndef RETAIL_JP_INT
    s32 i;
#endif
    u8* saveSrc;
    u8* saveDst;

    // The path lookup shares its temporaries with the read loop. Using saveId and kind directly
    // changes register allocation for fd and readRetry in the loop.
#ifndef RETAIL_JP_INT
    readCount = saveId;
#endif
    g_SaveBytesRemaining = sizeof(MemcardSaveFile);
#ifdef RETAIL_JP_INT
    fd = SAVE_FILE_KIND(saveId);
    kind = fd;
    FormatLoadPath(path, saveId, kind);
#else
    if (readCount & CARD_PORT_STRIDE) {
        fd = readCount;
        sprintf(path, s_SavePathCard2, g_SaveFileNames[SAVE_FILE_INDEX(fd)]);
    } else {
        sprintf(path, s_SavePathCard1, g_SaveFileNames[SAVE_FILE_INDEX(readCount)]);
    }
#endif
    fd = open(path, FREAD);
    if (fd == -1) {
        return CARD_IO_OPEN_FAILED;
    }
    readRetry = CARD_IO_RETRIES;
    while ((readCount = read(fd, &g_SaveFile, g_SaveBytesRemaining)) != g_SaveBytesRemaining) {
        // Original bug: counts up, so that it never gives up.
        readRetry++;
        if (readCount != -1) {
            g_SaveBytesRemaining -= readCount;
        }
        if (readRetry == 0) {
            close(fd);
            return CARD_IO_TRANSFER_FAILED;
        }
    }
    close(fd);
    saveDst = (u8*)&Savemap;
    saveSrc = (u8*)&g_SaveFile.save;
    memcpy(saveDst, saveSrc, sizeof(SaveWork));
#ifdef RETAIL_JP_INT
    for (readCount = 0; readCount < NUM_MENU_COLOR; readCount++) {
        g_MenuColors[readCount] = Savemap.header.menu_color[readCount];
    }
#else
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        g_MenuColors[i] = Savemap.header.menu_color[i];
    }
#endif
    return CARD_IO_OK;
}

// Lead byte of a level 2 Shift-JIS kanji, except for 0x98 and 0xE0; unused in the original.
static s32 IsShiftJisKanji(s8 c) {
    if (c > (s8)0x98 && c < (s8)0xA0 || c > (s8)0xE0 && c < (s8)0xFD) {
        return 1;
    }
    return 0;
}

// Lead byte of any two-byte Shift-JIS character.
static s32 IsShiftJisLead(u8 c) {
    if ((s8)c > (s8)0x80 && (s8)c < (s8)0xA0 || (s8)c > (s8)0xDF && (s8)c < (s8)0xFD) {
        return 1;
    }
    return 0;
}

#ifdef MENU_LOCALIZED
static void CopyCardTitle(u8* dst, u8* src) {
    s32 i;
    for (i = 0; i < (s32)sizeof(g_SaveFileHeader.title); i++) {
        *dst++ = *src++;
    }
}
#else
static void CopyShiftJisString(u8* dst, u8* src) {
    while (1) {
        if (IsShiftJisLead(*src)) {
            *dst = *src;
            src++;
            dst++;
            *dst = *src;
        } else {
            *dst = *src;
        }
        dst++;
        if (*src == 0) {
            break;
        }
        src++;
    }
}
#endif

static void SetNameLength(s32 length) { g_SaveNameLength = length; }

static void CopyName(u8* dst, u8* src) {
    s32 i;

    for (i = 0; i < g_SaveNameLength; i++) {
        *dst++ = *src;
        if (*src == TEXT_END) {
            break;
        }
        src++;
    }
}

static void UpdateSaveHeader(void) {
    s32 i;
    u8 id;

    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.header.party_portraits[i] = Savemap.partyID[i];
    }
    SetNameLength(sizeof(Savemap.header.leader_name));
    for (i = 0; i < NUM_PARTY; i++) {
        id = Savemap.partyID[i];
        if (id != CHAR_EMPTY) {
            CopyName(Savemap.header.leader_name, Savemap.party[id].name);
            Savemap.header.leader_level = Savemap.party[id].level;
            Savemap.header.leader_hp = g_ActiveCharacters[i].hp;
            Savemap.header.leader_hp_max = g_ActiveCharacters[i].maxHp;
            Savemap.header.leader_mp = g_ActiveCharacters[i].mp;
            Savemap.header.leader_mp_max = g_ActiveCharacters[i].maxMp;
            break;
        }
    }
    for (i = 0; i < NUM_MENU_COLOR; i++) {
        Savemap.header.menu_color[i] = g_MenuColors[i];
    }
    Savemap.header.gil = Savemap.gil;
    Savemap.header.time = Savemap.time;
    SetNameLength(PLACE_NAME_LENGTH);
    CopyName(Savemap.header.place_name, &Savemap.memory_bank_4[BANK4_PLACE_NAME]);
}

// The card title stores each digit as a two-byte Shift JIS glyph.
// Leave the separator between the hours and minutes in the title template.
#define WRITE_TITLE_DIGIT(digit, offset, value) {                                                                      \
    digit = (value) * 2 + SHIFT_JIS_DIGITS;                                                                            \
    g_SaveFileHeader.title[offset] = g_ShiftJisTable[digit];                                                           \
    g_SaveFileHeader.title[(offset) + 1] = g_ShiftJisTable[digit + 1];                                                 \
}

#ifdef RETAIL_JP_INT
// Both paths are built, but only the International file is replaced.
static s16 WriteSaveFile(s8* originalPath, s8* path, u8* title) {
#else
static s16 WriteSaveFile(s8* path, u8* title) {
#endif
    u8 hour;
    u8 minute;
    u8 digit;
    s32 existingFd;
    s32 createdFd;
    s32 fd;
    s32 written;
    s32 deleteRetry;
    s32 createRetry;
    s32 openRetry;
    s32 writeRetry;
#ifdef MENU_LOCALIZED
    s32 i;
    u8* reserved;
#endif
    u8* savemapSrc;
    MemcardFileHeader unused; // stack space of the original

    UpdateSaveHeader();
    g_SaveBytesRemaining = sizeof(MemcardSaveFile);
    g_SaveFileHeader.magic[0] = 'S';
    g_SaveFileHeader.magic[1] = 'C';
    g_SaveFileHeader.iconFlag = 0x11;
    g_SaveFileHeader.blockCount = 1;
#ifdef MENU_LOCALIZED
    CopyCardTitle(g_SaveFileHeader.title, title);
    i = sizeof(g_SaveFileHeader.reserved) - 1;
    reserved = &g_SaveFileHeader.reserved[i];
    for (; i >= 0; i--) {
        *reserved-- = 0;
    }
#else
    CopyShiftJisString(g_SaveFileHeader.title, title);
#endif
    hour = SysGetHoursFromSeconds(Savemap.header.time);
    WRITE_TITLE_DIGIT(digit, SAVE_TITLE_TIME, hour / 10);
    WRITE_TITLE_DIGIT(digit, SAVE_TITLE_TIME + 2, hour % 10);
    minute = SysGetMinutesFromSeconds(Savemap.header.time);
    WRITE_TITLE_DIGIT(digit, SAVE_TITLE_TIME + 6, minute / 10);
    WRITE_TITLE_DIGIT(digit, SAVE_TITLE_TIME + 8, minute % 10);
    memcpy(g_SaveFileHeader.iconPalette, &g_SaveIcons[g_SaveFileIndex * SAVE_ICON_SIZE],
           sizeof(g_SaveFileHeader.iconPalette));
    memcpy(g_SaveFileHeader.iconFrame[0], &g_SaveIcons[(g_SaveFileIndex * SAVE_ICON_SIZE) + SAVE_ICON_BITMAP],
           sizeof(g_SaveFileHeader.iconFrame[0]));
    memcpy(&g_SaveFile.header, &g_SaveFileHeader, sizeof(MemcardFileHeader));
    g_SavemapBusy = 1;
    Savemap.header.checksum = SaveCalcChecksum(sizeof(SaveWork) - 4, &Savemap.header.leader_level);
    savemapSrc = (u8*)&Savemap;
    memcpy(&g_SaveFile.save, savemapSrc, sizeof(SaveWork));
    g_SavemapBusy = 0;

    for (deleteRetry = 0; deleteRetry < CARD_DELETE_ATTEMPTS; deleteRetry++) {
        existingFd = fd = open(path, FREAD);
        if (existingFd != -1) {
            erase(path);
            close(existingFd);
            break;
        }
    }
    createRetry = CARD_IO_RETRIES;
    while ((createdFd = open(path, (g_SaveFileHeader.blockCount << 16) | FCREAT)) == -1) {
        if (--createRetry == 0) {
            return CARD_CREATE_FAILED;
        }
    }
    close(createdFd);
    openRetry = CARD_IO_RETRIES;
    while ((fd = open(path, FWRITE)) == -1) {
        if (--openRetry == 0) {
            return CARD_WRITE_OPEN_FAILED;
        }
    }
    writeRetry = CARD_IO_RETRIES;
    while (1) {
        createdFd = fd;
        written = write(createdFd, (char*)&g_SaveFile, g_SaveBytesRemaining);
        if (written == g_SaveBytesRemaining) {
            break;
        }
        writeRetry--;
        if (written != -1) {
            // Original bug: the rest is then written from the start of g_SaveFile.
            g_SaveBytesRemaining -= written;
        }
        if (writeRetry == 0) {
            close(createdFd);
            return CARD_WRITE_FAILED;
        }
    }
    close(createdFd);
    return CARD_WRITE_OK;
}

#undef WRITE_TITLE_DIGIT

static s16 SaveGameToCard(s32 saveId) {
#ifdef RETAIL_JP_INT
    char originalPath[64];
    char path[64];
    s16 ret;
    s32 file;

    if (saveId & CARD_PORT_STRIDE) {
        sprintf(originalPath, s_SavePathCard2, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
        sprintf(path, s_SavePathCard2, g_InternationalFileNames[SAVE_FILE_INDEX(saveId)]);
    } else {
        sprintf(originalPath, s_SavePathCard1, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
        sprintf(path, s_SavePathCard1, g_InternationalFileNames[SAVE_FILE_INDEX(saveId)]);
    }
    file = SAVE_FILE_INDEX(saveId);
    g_SaveFileIndex = file;
    ret = WriteSaveFile(originalPath, path, g_SaveFileTitles[file]);
#else
    char path[64];
    s16 ret;
    s32 file;

    if (saveId & CARD_PORT_STRIDE) {
        sprintf(path, s_SavePathCard2, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
    } else {
        sprintf(path, s_SavePathCard1, g_SaveFileNames[SAVE_FILE_INDEX(saveId)]);
    }
    file = SAVE_FILE_INDEX(saveId);
    g_SaveFileIndex = file;
    ret = WriteSaveFile(path, g_SaveFileTitles[file]);
#endif
    if (!ret) {
        g_SaveHeaders[file] = Savemap.header;
    }
    return ret;
}
