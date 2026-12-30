//! PSYQ=3.3 CC1=2.7.2

#include <libapi.h>
#include "menu/savemenu.h"
#include <libetc.h>
#include "savemenu_private.h"

// Not in the header: savemenu.c lays out its .bss in the order of the first declarations.
extern SaveHeader g_SaveHeaders[NUM_SAVE_FILES_PER_CARD]; // of the card last read

// g_SaveSlotLabels
typedef enum {
    SLOT_LABEL_HP,
    SLOT_LABEL_MP,
    SLOT_LABEL_LEVEL,
} SaveSlotLabel;

s32 g_TitleFadeBrightness = 255;
StartMenuMode g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
#ifdef MENU_LOCALIZED
#include "../../../retail/savemenu/labels.inc"
#else
u8 g_SaveLabels[][SAVE_LABEL_SIZE] = {
    {0x8E, 0xD0, 0x26, 0xFF} /* "ロード" */,
    {0x58, 0x8E, 0x9C, 0x66, 0x9B, 0x6F, 0x87, 0x99, 0x25, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "スロットをえらんでください。" */,
    {0x44, 0xA4, 0x6C, 0x8A, 0x9B, 0x6F, 0x87, 0x99, 0x25, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "ファイルをえらんでください。" */,
    {0xC6, 0xBF, 0xC2, 0xC7, 0x3F, 0x34, 0xFF} /* "ＳＬＯＴ　１" */,
    {0xC6, 0xBF, 0xC2, 0xC7, 0x3F, 0x35, 0xFF} /* "ＳＬＯＴ　２" */,
    {0x53, 0x8D, 0x25, 0x6D, 0x6D, 0x25, 0x59, 0x4B, 0xAF, 0xFF} /* "これでいいですか？" */,
    {0x8E, 0xD0, 0x26, 0x57, 0x65, 0x6D, 0x7D, 0x59, 0x3E, 0x4A, 0xD0, 0x26, 0x9B, 0x77, 0x4B, 0x73, 0x6D, 0x25, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "ロードしています。カードをぬかないでください。" */,
    {0x5A, 0xD0, 0x04, 0x57, 0x65, 0x6D, 0x7D, 0x59, 0x3E, 0x4A, 0xD0, 0x26, 0x9B, 0x77, 0x4B, 0x73, 0x6D, 0x25, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "セーブしています。カードをぬかないでください。" */,
    {0xB8, 0xC0, 0xC3, 0xC7, 0xCC, 0xFF} /* "ＥＭＰＴＹ" */,
    {0x44, 0xA4, 0x6C, 0x8A, 0xFF} /* "ファイル" */,
    {0x63, 0x23, 0x4D, 0x4B, 0x87, 0xFF} /* "つづきから" */,
    {0xD4, 0x34, 0x38, 0xFF} /* "／１５" */,
    {0x44, 0xA4, 0x6C, 0x8A, 0x9B, 0x51, 0x99, 0x55, 0x4F, 0x57, 0x65, 0x6D, 0x7D, 0x59, 0xCE, 0xCE, 0xCE, 0xFF} /* "ファイルをけんさくしています・・・" */,
    {0x33, 0x34, 0xFF} /* "０１" */,
    {0x33, 0x35, 0xFF} /* "０２" */,
    {0x33, 0x36, 0xFF} /* "０３" */,
    {0x33, 0x37, 0xFF} /* "０４" */,
    {0x33, 0x38, 0xFF} /* "０５" */,
    {0x33, 0x39, 0xFF} /* "０６" */,
    {0x33, 0x3A, 0xFF} /* "０７" */,
    {0x33, 0x3B, 0xFF} /* "０８" */,
    {0x33, 0x3C, 0xFF} /* "０９" */,
    {0x34, 0x33, 0xFF} /* "１０" */,
    {0x34, 0x34, 0xFF} /* "１１" */,
    {0x34, 0x35, 0xFF} /* "１２" */,
    {0x34, 0x36, 0xFF} /* "１３" */,
    {0x34, 0x37, 0xFF} /* "１４" */,
    {0x34, 0x38, 0xFF} /* "１５" */,
    {0x5A, 0xD0, 0x04, 0x57, 0x7D, 0x57, 0x5F, 0x3E, 0xFF} /* "セーブしました。" */,
    {0x5A, 0xD0, 0x04, 0x25, 0x4D, 0x7D, 0x5B, 0x99, 0x25, 0x57, 0x5F, 0x3E, 0xFF} /* "セーブできませんでした。" */,
    {0x8E, 0xD0, 0x26, 0x25, 0x4D, 0x7D, 0x5B, 0x99, 0x25, 0x57, 0x5F, 0x3E, 0xFF} /* "ロードできませんでした。" */,
    {0x44, 0xA4, 0x6C, 0x8A, 0x0B, 0x53, 0x97, 0x8D, 0x65, 0x6D, 0x7D, 0x59, 0x3E, 0xFF} /* "ファイルがこわれています。" */,
    {0xC1, 0xB8, 0xCA, 0x3F, 0xBA, 0xB4, 0xC0, 0xB8, 0xFF} /* "ＮＥＷ　ＧＡＭＥ" */,
    {0x49, 0x99, 0x67, 0x69, 0x75, 0x5A, 0xD0, 0x04, 0x57, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "ほんとうにセーブしますか？" */,
    {0x41, 0x6D, 0xFF} /* "はい" */,
    {0x6D, 0x6D, 0x6F, 0xFF} /* "いいえ" */,
#ifdef RETAIL_JP_INT
    // A warning before a file of the first release is overwritten, unused in the original.
    {0x53, 0x7B, 0xFC, 0xC1, 0x44, 0xA4, 0x6C, 0x8A, 0x75, 0xFB, 0x2B, 0xFD, 0x68, 0x59, 0x8B, 0x67, 0xB9, 0xB9, 0x3A, 0x6C, 0x98, 0x5E, 0xD0, 0x72, 0x56, 0xA2, 0x72, 0x8A, 0x25, 0x57, 0x4B, 0xFF} /* "この旧ファイルに上\xFD\x68するとＦＦ７インターナショナルでしか" */,
    {0xFA, 0x21, 0x6F, 0x73, 0x4F, 0x73, 0x89, 0x7D, 0x59, 0x3E, 0x49, 0x99, 0x67, 0x69, 0x75, 0x5A, 0xD0, 0x04, 0x57, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "使えなくなります。ほんとうにセーブしますか？" */,
#else
    {0xFF} /* "" */,
#endif
};
u8 g_SaveFormatStrings[8][SAVE_MESSAGE_SIZE] = {
    {0x57, 0xA3, 0x89, 0x4B, 0x99, 0x89, 0xA3, 0x69, 0xFF} /* "しょりかんりょう" */,
    {0xFF} /* "" */,
    {0xFF} /* "" */,
    {0x44, 0xAC, 0xD0, 0x7C, 0x9C, 0x66, 0x57, 0x7D, 0x57, 0x5F, 0x3E, 0xFF} /* "フォーマットしました。" */,
    {0x44, 0xAC, 0xD0, 0x7C, 0x9C, 0x66, 0x25, 0x4D, 0x7D, 0x5B, 0x99, 0x25, 0x57, 0x5F, 0x3E, 0xFF} /* "フォーマットできませんでした。" */,
    {0x44, 0xAC, 0xD0, 0x7C, 0x9C, 0x66, 0x55, 0x8D, 0x65, 0x6D, 0x7D, 0x5B, 0x99, 0x3E, 0xFF} /* "フォーマットされていません。" */,
    {0x44, 0xAC, 0xD0, 0x7C, 0x9C, 0x66, 0x57, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "フォーマットしますか？" */,
    {0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x75, 0x99, 0x57, 0x4D, 0x61, 0xA1, 0x69, 0x25, 0x59, 0x3E, 0xFF} /* "メモリーカードにんしきちゅうです。" */,
};
u8 g_SaveErrorStrings[13][SAVE_MESSAGE_SIZE] = {
    {0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x0B, 0x6B, 0x89, 0x7D, 0x5B, 0x99, 0x3E, 0xFF} /* "メモリーカードがありません。" */,
    {0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x45, 0x89, 0xA3, 0x69, 0x25, 0x59, 0x3D, 0x53, 0x7B, 0x4A, 0xD0, 0x26, 0x41, 0x63, 0x4B, 0x6F, 0x7D, 0x5B, 0x99, 0x3E, 0xFF} /* "メモリーカードふりょうです、このカードはつかえません。" */,
    {0x07, 0x63, 0x73, 0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x67, 0x53, 0x69, 0x4B, 0x99, 0x57, 0x65, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "べつなメモリーカードとこうかんしてください。" */,
    {0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x7B, 0x6B, 0x4D, 0x04, 0x8E, 0x9C, 0x4E, 0x0B, 0x5F, 0x89, 0x7D, 0x5B, 0x99, 0x3E, 0xFF} /* "メモリーカードのあきブロックがたりません。" */,
    {0x07, 0x63, 0x73, 0x82, 0x84, 0x88, 0xD0, 0x4A, 0xD0, 0x26, 0x67, 0x53, 0x69, 0x4B, 0x99, 0x59, 0x8B, 0x4B, 0xFF} /* "べつなメモリーカードとこうかんするか" */,
    {0x34, 0x04, 0x8E, 0x9C, 0x4E, 0x05, 0x99, 0x7B, 0x5A, 0xD0, 0x04, 0x24, 0xD0, 0x5E, 0x9B, 0x51, 0x57, 0x65, 0x4F, 0x1F, 0x55, 0x6D, 0x3E, 0xFF} /* "１ブロックぶんのセーブデータをけしてください。" */,
    {0xFF} /* "" */,
    {0xFF} /* "" */,
    {0x75, 0x99, 0x57, 0x4D, 0x25, 0x4D, 0x7D, 0x5B, 0x99, 0x25, 0x57, 0x5F, 0x3E, 0xFF} /* "にんしきできませんでした。" */,
    {0x5D, 0x8D, 0x25, 0x85, 0x10, 0xD0, 0x80, 0x9B, 0x41, 0x17, 0x83, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "それでもゲームをはじめますか？" */,
    {0xB0, 0xB1, 0xFF} /* "『』" */,
    {0xB0, 0xB1, 0xFF} /* "『』" */,
    {0xB0, 0xB1, 0xFF} /* "『』" */,
};
#endif
MenuRect g_TitleSlotWindowRects[3] = {
    {278, 4, 86, 36},
    {184, 40, 180, 24},
    {0, 0, 364, 64},
};
MenuRect g_TitleSelectSlotRect = {150, 93, 64, 32};
u8 g_TitleSlotDefault[20] = { // unused in the original
    0, 0, 0, 0, 0, 0, 0, 0, 254, 255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255,
};
#ifdef MENU_LOCALIZED
#if defined(RETAIL_PAL_FR)
u8 g_SaveLevelLabel[8] = {0x2E, 0x49, 0x56, 0x45, 0x41, 0x55, 0xFF} /* "Niveau" */;
#elif defined(RETAIL_PAL_DE)
u8 g_SaveLevelLabel[8] = {0x25, 0x42, 0x45, 0x4E, 0x45, 0xFF} /* "Ebene" */;
#elif defined(RETAIL_PAL_ES)
u8 g_SaveLevelLabel[8] = {0x2E, 0x49, 0x56, 0x45, 0x4C, 0xFF} /* "Nivel" */;
#else
u8 g_SaveLevelLabel[8] = {0x2C, 0x45, 0x56, 0x45, 0x4C, 0xFF} /* "Level" */;
#endif
#else
u8 g_SaveSlotLabels[5][0x20] = {
    {0xBB, 0xC3, 0xFF} /* "ＨＰ" */, {0xC0, 0xC3, 0xFF} /* "ＭＰ" */, {0x8C, 0x06, 0x8A, 0xFF} /* "レベル" */, {0xC7, 0xBC, 0xC0, 0xB8, 0xFF} /* "ＴＩＭＥ" */, {0xBA, 0xBC, 0xBF, 0xFF} /* "ＧＩＬ" */,
};
#endif
u8 g_DefaultWindowColors[NUM_MENU_COLOR] = {0, 0, 176, 0, 0, 128, 0, 0, 80, 0, 0, 32};
s32 g_TitleFadeState;
s32 g_TitleBufferIndex;
OT_TYPE* g_TitleActiveOT;
OT_TYPE g_TitleOrderingTable[2][4];
MenuTable g_TitleMenuTables[10];
DRAWENV g_TitleDrawEnv[2];
DISPENV g_TitleDispEnv[2];
s32 g_TitleScanCount; // write-only, unused in the original
s32 g_TitleTimer;
s32 g_TitleScanInitial;
s32 g_TitleScanFileIndex;
u8 g_TitleWork[8]; // unused in the original

#include "../menu_sound.inc"

#define MenuDoFade TitleDoFade
#define g_MenuFadeLevel g_TitleFadeBrightness
#include "../menu_fade.inc"
#undef g_MenuFadeLevel
#undef MenuDoFade

#ifndef RETAIL_JP
#define SetSoundMode TitleApplySoundMode
#include "../sound_mode.inc"
#undef SetSoundMode
#endif

void SaveHandleScrollCursor(MenuTable* menu) {
    if (menu->scrolling == SCROLL_NONE) {
        if (g_Pad0KeysRepeat & PAD_UP) {
            menu->row--;
            switch (menu->wrapModeY) {
            case WRAP_NONE:
                if (menu->row < 0) {
                    menu->row = 0;
                    if (menu->rowOffset > 0) {
                        menu->rowOffset--;
                        menu->scrollAnimY = -(SAVE_SCROLL_FRAMES - 1);
                        menu->scrolling = SCROLL_UP;
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    return;
                }
                break;
            default:
                menu = 0; // no effect; the compiled code differs without it
                return;
            case WRAP_SAME:
            case WRAP_NEXT:
                if (menu->row < 0) {
                    menu->row = menu->numRowsPerPage - 1;
                }
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_DOWN) {
            menu->row++;
            switch (menu->wrapModeY) {
            case WRAP_NONE:
                if (menu->row >= menu->numRowsPerPage) {
                    menu->row = menu->numRowsPerPage - 1;
                    if (menu->rowOffset < (menu->numTotalRows - menu->numRowsPerPage)) {
                        menu->scrollAnimY = -1;
                        menu->scrolling = SCROLL_DOWN;
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                    }
                    return;
                }
                break;
            default:
                menu = 0; // no effect; the compiled code differs without it
                return;
            case WRAP_SAME:
            case WRAP_NEXT:
                if (menu->row >= menu->numRowsPerPage) {
                    menu->row = 0;
                }
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_LEFT) {
            switch (menu->wrapModeX) {
            case WRAP_NONE:
                menu->column--;
                if (menu->column < 0) {
                    menu->column = 0;
                    return;
                }
                break;
            case WRAP_SAME:
                menu->column--;
                if (menu->column < 0) {
                    menu->column = menu->numColumns - 1;
                }
                break;
            case WRAP_NEXT:
                if (menu->column == 0 && menu->row == 0 && menu->rowOffset == 0) {
                    return;
                }
                menu->column--;
                if (menu->column < 0) {
                    menu->column = menu->numColumns - 1;
                    menu->row--;
                    if (menu->row < 0) {
                        menu->row = 0;
                        if (menu->rowOffset > 0) {
                            menu->rowOffset--;
                            menu->scrollAnimY = -(SAVE_SCROLL_FRAMES - 1);
                            menu->scrolling = SCROLL_UP;
                        }
                    }
                }
                break;
            default:
                return;
            }
        } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
            switch (menu->wrapModeX) {
            case WRAP_NONE:
                menu->column++;
                if (menu->column >= menu->numColumns) {
                    menu->column = menu->numColumns - 1;
                    return;
                }
                break;
            case WRAP_SAME:
                menu->column++;
                if (menu->column >= menu->numColumns) {
                    menu->column = 0;
                }
                break;
            case WRAP_NEXT:
                if (menu->column == menu->numColumns - 1 && menu->row == menu->numRowsPerPage - 1 &&
                    menu->rowOffset == (menu->numTotalRows - menu->numRowsPerPage)) {
                    return;
                }
                menu->column++;
                if (menu->column >= menu->numColumns) {
                    menu->column = 0;
                    if (menu->row >= menu->numColumns) {
                        menu->column = 0;
                    }
                    menu->row++;
                    if (menu->row >= menu->numRowsPerPage) {
                        menu->row = menu->numRowsPerPage - 1;
                        if (menu->rowOffset < (menu->numTotalRows - menu->numRowsPerPage)) {
                            menu->scrollAnimY = -1;
                            menu->scrolling = SCROLL_DOWN;
                        }
                    }
                }
                break;
            default:
                return;
            }
        } else {
            if (g_Pad0KeysRepeat & PAD_R1) {
                menu->rowOffset += menu->numRowsPerPage;
                if (menu->numTotalRows - menu->numRowsPerPage < menu->rowOffset) {
                    menu->rowOffset = menu->numTotalRows - menu->numRowsPerPage;
                    return;
                }
            } else if (g_Pad0KeysRepeat & PAD_L1) {
                menu->rowOffset -= menu->numRowsPerPage;
                if (menu->rowOffset < 0) {
                    menu->rowOffset = 0;
                    return;
                }
            } else {
                return;
            }
        }
        PlaySfx(SFX_MENU_CURSOR_MOVE);
    } else {
        switch (menu->scrolling) {
        case SCROLL_UP:
            menu->scrollAnimY++;
            if (menu->scrollAnimY == 0) {
                menu->scrolling = SCROLL_NONE;
                menu->scrollAnimY = 0;
            }
            break;
        case SCROLL_DOWN:
            menu->scrollAnimY--;
            if (menu->scrollAnimY == -SAVE_SCROLL_FRAMES) {
                menu->scrolling = SCROLL_NONE;
                menu->scrollAnimY = 0;
                menu->rowOffset++;
            }
            break;
        }
    }
}

// Testing an event clears it, so that the waits below see only new ones.
static inline void ClearCardEvents(s32* events) {
    TestEvent(events[CARD_EVENT_SUCCESS]);
    TestEvent(events[CARD_EVENT_ERROR]);
    TestEvent(events[CARD_EVENT_TIMEOUT]);
    TestEvent(events[CARD_EVENT_NEW_CARD]);
}

static void ClearSwCardEvents(void) { ClearCardEvents(&g_MemcardEvents[CARD_SW_BASE]); }

static void ClearHwCardEvents(void) { ClearCardEvents(&g_MemcardEvents[CARD_HW_BASE]); }

static s32 SaveWaitSwCardStatus(void) {
    while (1) {
        if (TestEvent(g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_SUCCESS]) == 1) {
            return CARD_EVENT_SUCCESS;
        }
        if (TestEvent(g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_ERROR]) == 1) {
            return CARD_EVENT_ERROR;
        }
        if (TestEvent(g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_TIMEOUT]) == 1) {
            return CARD_EVENT_TIMEOUT;
        }
        if (TestEvent(g_MemcardEvents[CARD_SW_BASE + CARD_EVENT_NEW_CARD]) == 1) {
            return CARD_EVENT_NEW_CARD;
        }
    }
}

static s32 SaveWaitHwCardStatus(void) {
    while (1) {
        if (TestEvent(g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_SUCCESS]) == 1) {
            return CARD_EVENT_SUCCESS;
        }
        if (TestEvent(g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_ERROR]) == 1) {
            return CARD_EVENT_ERROR;
        }
        if (TestEvent(g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_TIMEOUT]) == 1) {
            return CARD_EVENT_TIMEOUT;
        }
        if (TestEvent(g_MemcardEvents[CARD_HW_BASE + CARD_EVENT_NEW_CARD]) == 1) {
            return CARD_EVENT_NEW_CARD;
        }
    }
}

// Nothing uses the result, but a void function compiles to different code.
static s32 SaveFetchCardStatus(s32 cardSlot) {
    s32 channel;

    channel = (cardSlot != 0) * CARD_PORT_STRIDE;
    // A card already marked present needs no directory reload. A changed card goes through _card_clear first.
    _card_info(channel);
    switch (SaveWaitSwCardStatus()) {
    case CARD_EVENT_ERROR:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_ERROR] = 1;
        return 0;
    case CARD_EVENT_SUCCESS:
        if (g_MemCardSlotStatus[cardSlot][CARD_STATUS_INSERTED]) {
            return 0;
        }
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_INSERTED] = 1;
        break;
    case CARD_EVENT_TIMEOUT:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_INSERTED] = 0;
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_ERROR] = 0;
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_UNFORMATTED] = 0;
        return 0;
    case CARD_EVENT_NEW_CARD:
        ClearHwCardEvents();
        _card_clear(channel);
        SaveWaitHwCardStatus();
        break;
    default:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_ERROR] = 1;
        return 0;
    }

    ClearSwCardEvents();
    _card_load(channel);
    switch (SaveWaitSwCardStatus()) {
    case CARD_EVENT_SUCCESS:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_UNFORMATTED] = 0;
        break;
    case CARD_EVENT_TIMEOUT:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_INSERTED] = 0;
        break;
    case CARD_EVENT_ERROR:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_ERROR] = 1;
        break;
    case CARD_EVENT_NEW_CARD: // here: not formatted
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_UNFORMATTED] = 1;
        break;
    default:
        g_MemCardSlotStatus[cardSlot][CARD_STATUS_ERROR] = 1;
        break;
    }
    return 0;
}

#define CARD_POLL_FRAMES 64

void SaveFetchAllCardStatus(s32 frame) {
    if (!(frame & (CARD_POLL_FRAMES - 1))) {
        SaveFetchCardStatus(CARD_SLOT_1);
        SaveFetchCardStatus(CARD_SLOT_2);
    }
}

s32 SaveFetchHeader(s32 cardSlot, s32 file) {
    s32 saveId;
    s32 i;
    s32 ret;

    for (i = 0; i < SAVE_HEADER_MAX_RETRIES; i++) {
        saveId = file;
        if (cardSlot) {
            saveId |= CARD_PORT_STRIDE;
        }
        if (LoadSaveHeader(saveId) == 0) {
            ret = 0;
            break;
        }
        ret = 1;
    }
    return ret;
}

void SaveDrawSlot(s32 x, s32 y, s32 file) {
    MenuRect slotRect;
    RECT clipRect;
    s32 i;
    s32 j;
    SaveHeader* save;

    save = SaveGetHeader(file);
    SysMenuDrawString(192, y + 46, save->place_name, TEXT_WHITE);
    for (i = 0; i < NUM_PARTY; i++) {
        if (save->party_portraits[i] != CHAR_EMPTY) {
            SysMenuDrawAvatar2(22 + i * 52, y + 6, 48, 48, (save->party_portraits[i] >= 5) ? 48 : 0,
                               (save->party_portraits[i] % 5) * 48, 48, 48, save->party_portraits[i], 0);
        }
    }

    setRECT(&clipRect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &clipRect);
#ifdef MENU_LOCALIZED
    SysMenuDrawDigitsWithoutLeadingZeroes(SysGetSingleStringWidth(g_SaveLevelLabel) + 194, y + 28, save->leader_level,
                                          2, TEXT_WHITE);
    SysMenuDrawSingleFontLetter(338, y + 12, FONT_COLON, TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(324, y + 11, SysGetHoursFromSeconds(save->time), 2, TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(345, y + 11, SysGetMinutesFromSeconds(save->time), 2, TEXT_WHITE);
#ifdef RETAIL_PAL_FR
    SysMenuDrawDigitsWithoutLeadingZeroes(288, y + 25, save->gil, 10, TEXT_WHITE);
#else
    SysMenuDrawDigitsWithoutLeadingZeroes(309, y + 25, save->gil, 7, TEXT_WHITE);
#endif
    setRECT(&clipRect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &clipRect);
    SysMenuDrawString(189, y + 26, g_SaveLevelLabel, TEXT_CYAN);
    SysMenuDrawString(184, y + 8, save->leader_name, TEXT_WHITE);
    SysMenuDrawString(284, y + 9, g_MenuLabels[LABEL_TIME], TEXT_WHITE);
    SysMenuDrawString(284, y + 23, g_MenuLabels[LABEL_GIL], TEXT_WHITE);
#else
    SysMenuDebugMark(6);
    SysMenuDraw8widthFont(184, y + 8, save->leader_name, TEXT_WHITE);
    SysMenuDraw8widthFont(236, y + 8, g_SaveSlotLabels[SLOT_LABEL_LEVEL], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(262, y + 8, save->leader_level, 2, TEXT_WHITE);
    SysMenuDraw8widthFont(188, y + 20, g_SaveSlotLabels[SLOT_LABEL_HP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(212, y + 20, save->leader_hp, 4, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(244, y + 20, save->leader_hp_max, 4, TEXT_WHITE);
    SysMenuDraw8widthFont(188, y + 30, g_SaveSlotLabels[SLOT_LABEL_MP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(219, y + 30, save->leader_mp, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(251, y + 30, save->leader_mp_max, 3, TEXT_WHITE);
    SysMenuDrawTexturedRect(240, y + 20, 216, 0, 4, 8, 1, 0);
    SysMenuDrawTexturedRect(240, y + 30, 216, 0, 4, 8, 1, 0);
    SysMenuDrawSingleFontLetter(338, y + 12, FONT_COLON, TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(324, y + 11, SysGetHoursFromSeconds(save->time), 2, TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(345, y + 11, SysGetMinutesFromSeconds(save->time), 2, TEXT_WHITE);
    SysMenuDraw8widthFont(284, y + 12, g_MenuLabels[LABEL_TIME], TEXT_WHITE);
#ifdef RETAIL_JP_INT
    SysMenuDrawDigitsWithoutLeadingZeroes(288, y + 25, save->gil, 10, TEXT_WHITE);
#else
    SysMenuDrawDigitsWithoutLeadingZeroes(309, y + 25, save->gil, 7, TEXT_WHITE);
#endif
    SysMenuDraw8widthFont(284, y + 26, g_MenuLabels[LABEL_GIL], TEXT_WHITE);

    setRECT(&clipRect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &clipRect);
#endif
    MENU_SetWindowColors(save->menu_color);

    for (j = 0; j < LEN(g_TitleSlotWindowRects); j++) {
        SysMenuCopyWindowRect(&slotRect, &g_TitleSlotWindowRects[j]);
        SysMenuMoveWindowRect(&slotRect, 0, y);
        SysMenuDrawWindow(&slotRect);
    }
}

static void TitleInit(void) {
    g_TitleResult = TITLE_RESULT_CONTINUE;
    g_MenuStartMode = START_MENU_MODE_TITLE;
    MENU_SetWindowColors(g_DefaultWindowColors);
    MENU_LoadTim((u32*)g_BusterTim, 896, 0, 0, 480);
    DrawSync(0);
    SysMenuSetCursorMovement(&g_TitleMenuTables[TITLE_TABLE_TITLE], 0, TITLE_OPTION_CONTINUE, 1, 2, 0, 0, 1, 2, 0, 0,
                             WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    SysMenuStoreCharacterClutToRam(g_SaveCharClutBackup);
    SysMenuStoreFontPageVram(g_SaveFontVramBackup);
    SysMenuStoreAvatarClutVram(g_SaveAvatarClutVramBackup);
    SysMenuLoadAvatars();
    SaveInitCardEvents();
}

#ifdef MENU_LOCALIZED
#define DrawTitleOption SysMenuDrawString
#else
#define DrawTitleOption SysMenuDraw8widthFont
#endif

// The first switch draws the current screen. The second runs input and card I/O only after
// the fade and any message window have finished. The file list and its scan both use the same card.
static s32 TitleUpdate(s32 frame) {
    MenuRect windowRect;
    RECT clipRect;
    s32 cardSlot;
    s32 formatStatus;
    s32 saveId;
    s32 row;
    s32 blue;
    s32 loadingWidth;
    s32 status; // previous scroll offset in the file list, then a card read result
    s32 red;
    s32 green;
    s32 promptWidth;
    s32 rowsToDraw;
#ifdef TITLE_FIT_SLOTS
    s32 dimension; // window width or cursor y
#endif

    if ((g_MenuStartMode < START_MENU_MODE_CHECKING_FILES || g_MenuStartMode == START_MENU_MODE_TITLE) &&
        g_TitleFadeState != MENU_FADE_OUT && g_TitleFadeState != MENU_FADE_IN) {
        SaveFetchAllCardStatus(frame);
    }
    SysMenuDebugMark(0x80);
    if (g_TitleFadeState == MENU_FADE_IN) {
        if (TitleDoFade(-SAVE_FADE_STEP) == 0) {
            g_TitleFadeState = MENU_FADE_ACTIVE;
        }
    } else if (g_TitleFadeState == MENU_FADE_OUT) {
        if (TitleDoFade(SAVE_FADE_STEP) == 255) {
            g_TitleFadeState = MENU_FADE_DONE;
        }
    }
    SysMenuIsWindowActive();
    switch (g_MenuStartMode) {
    case START_MENU_MODE_SELECT_SLOT:
#ifdef TITLE_FIT_SLOTS
        dimension = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_SLOT_2]) + 16;
        g_TitleSelectSlotRect.x = 182 - dimension / 2;
        g_TitleSelectSlotRect.w = dimension;
#endif
        SysMenuDrawCursor(g_TitleSelectSlotRect.x - 18,
                          g_TitleSelectSlotRect.y + 6 + g_TitleMenuTables[TITLE_TABLE_SLOTS].row * 12);
        SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_SELECT_SLOT], TEXT_WHITE);
#ifdef MENU_LOCALIZED
        DRAW_CARD_SLOTS(g_TitleSelectSlotRect, clipRect);
#else
        SysMenuDraw8widthFont(g_TitleSelectSlotRect.x + 8, g_TitleSelectSlotRect.y + 6, g_SaveLabels[SAVE_STR_SLOT_1],
                              g_MemCardSlotStatus[CARD_SLOT_1][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);
        SysMenuDraw8widthFont(g_TitleSelectSlotRect.x + 8, g_TitleSelectSlotRect.y + 18, g_SaveLabels[SAVE_STR_SLOT_2],
                              g_MemCardSlotStatus[CARD_SLOT_2][CARD_STATUS_INSERTED] ? TEXT_WHITE : TEXT_GREY);
        setRECT(&clipRect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &clipRect);
        SysMenuDrawWindow(&g_TitleSelectSlotRect);
#endif
        break;
    case START_MENU_MODE_SELECT_FILE:
        if (!g_MemCardSlotStatus[g_TitleMenuTables[TITLE_TABLE_SLOTS].row][CARD_STATUS_INSERTED]) {
            g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
        } else {
            SysMenuSavePoly();
            SysMenuSetPoly(g_SavePolys[g_TitleBufferIndex]);
#ifdef TITLE_FIT_SLOTS
            dimension = (g_TitleMenuTables[TITLE_TABLE_FILES].row * SAVE_ROW_HEIGHT) + SAVE_CURSOR_Y;
            SysMenuDrawCursor(8, dimension);
#else
            SysMenuDrawCursor(8, (g_TitleMenuTables[TITLE_TABLE_FILES].row * SAVE_ROW_HEIGHT) + SAVE_CURSOR_Y);
#endif
            rowsToDraw = !g_TitleMenuTables[TITLE_TABLE_FILES].scrolling ? SAVE_VISIBLE_ROWS : SAVE_VISIBLE_ROWS + 1;
            for (row = 0; row < rowsToDraw; row++) {
                if (SaveFilePresent(row + g_TitleMenuTables[TITLE_TABLE_FILES].rowOffset)) {
                    SysMenuStoreWindowColor();
                    SaveDrawSlot(0, SAVE_ROW_Y(g_TitleMenuTables[TITLE_TABLE_FILES], row, SAVE_LIST_TOP),
                                 row + g_TitleMenuTables[TITLE_TABLE_FILES].rowOffset);
                    SysMenuRestoreWindowColor();
                } else {
                    SysMenuDrawString(50, SAVE_ROW_Y(g_TitleMenuTables[TITLE_TABLE_FILES], row, SAVE_EMPTY_LABEL_Y),
                                      g_SaveLabels[SAVE_STR_EMPTY], TEXT_YELLOW);
                    SysMenuCopyWindowRect(&windowRect, &g_TitleSlotWindowRects[2]);
                    SysMenuMoveWindowRect(&windowRect, 0,
                                          SAVE_ROW_Y(g_TitleMenuTables[TITLE_TABLE_FILES], row, SAVE_LIST_TOP));
                    SysMenuDrawWindow(&windowRect);
                }
            }
            SysMenuDebugMark(0x80);
            setRECT(&clipRect, 0, SAVE_LIST_TOP, 364, 195);
            SysMenuSetDrawenv(&g_TitleDrawEnv[g_TitleBufferIndex], &clipRect);
            SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_SELECT_FILE], TEXT_WHITE);
#ifdef MENU_LOCALIZED
            SysMenuDrawString(206, 11, g_SaveLabels[SAVE_STR_FILE], TEXT_YELLOW);
            SysMenuDrawString(208 + SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_FILE]), 11,
#else
            SysMenuDrawString(210, 11, g_SaveLabels[SAVE_STR_FILE], TEXT_YELLOW);
            SysMenuDrawString(252, 11,
#endif
                              g_SaveLabels[SAVE_STR_NUMBERS + g_TitleMenuTables[TITLE_TABLE_FILES].row +
                                           g_TitleMenuTables[TITLE_TABLE_FILES].rowOffset],
                              TEXT_WHITE);
            SysMenuSetWindowRect(&windowRect, 200, 5, 78, 24);
            SysMenuDrawWindow(&windowRect);
            SysMenuRestorePoly();
        }
        break;
    case START_MENU_MODE_CHECKING_FILES:
    case START_MENU_MODE_CHECKING_WAIT:
        if (g_MenuStartMode == START_MENU_MODE_CHECKING_FILES) {
            red = 64;
            green = 32;
            blue = 160;
        } else {
            red = 224;
            green = 128;
            blue = 0;
        }
        SysMenuDrawString(10, 11, g_SaveLabels[SAVE_STR_CHECKING_CARD], TEXT_WHITE);
        if (g_TitleScanInitial == 0) {
            SysMenuDrawProgressBar(122, 117, (g_TitleScanFileIndex + 1) * 8, 8, red, green, blue);
            setRECT(&clipRect, 0, 0, 255, 255);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &clipRect);
        }
        SysMenuSetWindowRect(&windowRect, 112, 109, 140, 24);
        SysMenuDrawWindow(&windowRect);
        break;
    case START_MENU_MODE_LOADING:
        if (g_TitleFadeState != MENU_FADE_OUT) {
            loadingWidth = SysGetSingleStringWidth(g_SaveLabels[SAVE_STR_LOADING]) + 16;
            SysMenuDrawString(190 - loadingWidth / 2, 115, g_SaveLabels[SAVE_STR_LOADING], TEXT_WHITE);
            SysMenuSetWindowRect(&windowRect, 182 - loadingWidth / 2, 109, loadingWidth, 24);
            SysMenuDrawWindow(&windowRect);
        }
        break;
    case START_MENU_MODE_FORMAT_PROMPT:
#ifdef MENU_LOCALIZED
        if (frame & 2) {
            SysMenuDrawCursor(g_TitleSelectSlotRect.x - 18,
                              g_TitleSelectSlotRect.y + 6 + g_TitleMenuTables[TITLE_TABLE_SLOTS].row * 12);
        }
        DRAW_CARD_SLOTS(g_TitleSelectSlotRect, clipRect);
        SysMenuDrawString(10, 11, g_SaveFormatStrings[SAVE_FORMAT_STR_UNFORMATTED], TEXT_WHITE);
        promptWidth = SysGetSingleStringWidth(g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT]) + 16;
        SysMenuDrawString(190 - promptWidth / 2, g_TitleSelectSlotRect.h + 99,
                          g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, g_TitleSelectSlotRect.h + 112, g_SaveLabels[SAVE_STR_YES], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, g_TitleSelectSlotRect.h + 124, g_SaveLabels[SAVE_STR_NO], TEXT_WHITE);
        SysMenuDrawCursor(200 - promptWidth / 2,
                          115 + g_TitleMenuTables[TITLE_TABLE_FORMAT].row * 12 + g_TitleSelectSlotRect.h);
        SysMenuSetWindowRect(&windowRect, 182 - promptWidth / 2, g_TitleSelectSlotRect.h + 93, promptWidth, 48);
#else
        SysMenuDrawString(10, 11, g_SaveFormatStrings[SAVE_FORMAT_STR_UNFORMATTED], TEXT_WHITE);
        promptWidth = SysGetSingleStringWidth(g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT]) + 16;
        SysMenuDrawString(190 - promptWidth / 2, 91, g_SaveFormatStrings[SAVE_FORMAT_STR_PROMPT], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, 104, g_SaveLabels[SAVE_STR_YES], TEXT_WHITE);
        SysMenuDrawString(228 - promptWidth / 2, 116, g_SaveLabels[SAVE_STR_NO], TEXT_WHITE);
        SysMenuDrawCursor(200 - promptWidth / 2, 107 + g_TitleMenuTables[TITLE_TABLE_FORMAT].row * 12);
        SysMenuSetWindowRect(&windowRect, 182 - promptWidth / 2, 85, promptWidth, 48);
#endif
        SysMenuDrawWindow(&windowRect);
        break;
    case START_MENU_MODE_TITLE:
        SysMenuDrawCursor(g_TitleSelectSlotRect.x - 18,
                          g_TitleSelectSlotRect.y + 6 + g_TitleMenuTables[TITLE_TABLE_TITLE].row * 12);
        DrawTitleOption(g_TitleSelectSlotRect.x + 8, g_TitleSelectSlotRect.y + 6, g_SaveLabels[SAVE_STR_NEW_GAME],
                        TEXT_WHITE);
        DrawTitleOption(g_TitleSelectSlotRect.x + 8, g_TitleSelectSlotRect.y + 18, g_SaveLabels[SAVE_STR_CONTINUE],
                        g_MemCardSlotStatus[CARD_SLOT_1][CARD_STATUS_INSERTED] ||
                                g_MemCardSlotStatus[CARD_SLOT_2][CARD_STATUS_INSERTED]
                            ? TEXT_WHITE
                            : TEXT_GREY);
        setRECT(&clipRect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &clipRect);
        SetPolyFT4(g_PolyPtr.ft4);
        g_PolyPtr.ft4->r0 = 96;
        g_PolyPtr.ft4->g0 = 96;
        g_PolyPtr.ft4->b0 = 96;
        g_PolyPtr.ft4->x0 = 111;
        g_PolyPtr.ft4->y0 = 84;
        g_PolyPtr.ft4->x1 = 281;
        g_PolyPtr.ft4->y1 = 84;
        g_PolyPtr.ft4->x2 = 111;
        g_PolyPtr.ft4->y2 = 234;
        g_PolyPtr.ft4->x3 = 281;
        g_PolyPtr.ft4->y3 = 234;
        g_PolyPtr.ft4->u0 = 0;
        g_PolyPtr.ft4->v0 = 0;
        g_PolyPtr.ft4->u1 = 150;
        g_PolyPtr.ft4->v1 = 0;
        g_PolyPtr.ft4->u2 = 0;
        g_PolyPtr.ft4->v2 = 150;
        g_PolyPtr.ft4->u3 = 150;
        g_PolyPtr.ft4->v3 = 150;
        g_PolyPtr.ft4->clut = GetClut(0, 480);
        g_PolyPtr.ft4->tpage = GetTPage(1, 0, 896, 0);
        AddPrim(g_CurrentOT, g_PolyPtr.ft4);
        g_PolyPtr.ft4++;
        break;
    }
    if (g_MenuStartMode != START_MENU_MODE_TITLE) {
        SysMenuDrawString(294, 11, g_SaveLabels[SAVE_STR_LOAD], TEXT_WHITE);
        SysMenuSetWindowRect(&windowRect, 278, 5, 86, 24);
        SysMenuDrawWindow(&windowRect);
        SysMenuSetWindowRect(&windowRect, 0, 5, 364, 24);
        SysMenuDrawWindow(&windowRect);
    }
    if (!SysMenuIsWindowActive() && g_TitleFadeState == MENU_FADE_ACTIVE) {
        switch (g_MenuStartMode) {
        case START_MENU_MODE_SELECT_SLOT:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                cardSlot = g_TitleMenuTables[TITLE_TABLE_SLOTS].row;
                if (cardSlot >= NUM_CARD_SLOTS) {
                    break;
                }
                if (cardSlot < 0) {
                    break;
                }
                if (g_MemCardSlotStatus[cardSlot][CARD_STATUS_INSERTED]) {
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    if (g_MemCardSlotStatus[g_TitleMenuTables[TITLE_TABLE_SLOTS].row][CARD_STATUS_UNFORMATTED]) {
                        g_MenuStartMode = START_MENU_MODE_FORMAT_PROMPT;
                        SysMenuSetCursorMovement(&g_TitleMenuTables[TITLE_TABLE_FORMAT], 0, PROMPT_NO, 1, 2, 0, 0, 1, 2,
                                                 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                    } else {
                        g_TitleTimer = SAVE_TRANSITION_DELAY;
                        g_MenuStartMode = START_MENU_MODE_CHECKING_FILES;
                        g_TitleScanFileIndex = 0;
                        g_TitleScanCount = 0;
                        g_SaveFileMask = 0;
                        g_TitleScanInitial = 1;
                        SysMenuSetCursorMovement(&g_TitleMenuTables[TITLE_TABLE_FILES], 0, 0, 1, SAVE_VISIBLE_ROWS, 0,
                                                 0, 1, NUM_SAVE_FILES_PER_CARD, 0, 0, WRAP_NONE, WRAP_NONE,
                                                 SCROLL_NONE);
                    }
                } else {
                    PlaySfx(SFX_MENU_BAD);
                    SysMenuRequestAddWindow(g_SaveErrorStrings[SAVE_ERROR_STR_NO_CARD], TEXT_WHITE);
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                g_MenuStartMode = START_MENU_MODE_TITLE;
            } else {
                SysMenuHandleButtons(&g_TitleMenuTables[TITLE_TABLE_SLOTS]);
            }
            break;
        case START_MENU_MODE_SELECT_FILE:
            // Ignore confirm and cancel on both the first and the last frame of a scroll.
            status = g_TitleMenuTables[TITLE_TABLE_FILES].scrollAnimY;
            SaveHandleScrollCursor(&g_TitleMenuTables[TITLE_TABLE_FILES]);
            if (!g_TitleMenuTables[TITLE_TABLE_FILES].scrollAnimY && !status) {
                if (g_Pad0KeysPressed & PAD_CIRCLE) {
                    if (SaveFilePresent(g_TitleMenuTables[TITLE_TABLE_FILES].row +
                                        g_TitleMenuTables[TITLE_TABLE_FILES].rowOffset)) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_MenuStartMode = START_MENU_MODE_LOADING;
                        g_TitleTimer = SAVE_TRANSITION_DELAY;
                    } else {
                        PlaySfx(SFX_MENU_BAD);
                    }
                } else if (g_Pad0KeysPressed & PAD_CROSS) {
                    PlaySfx(SFX_MENU_BACK);
                    g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                }
            }
            break;
        case START_MENU_MODE_CHECKING_FILES:
            // Fetch the directory once, then inspect one file number per frame, even for empty entries.
            if (g_TitleTimer == 0) {
                if (g_TitleScanInitial) {
                    g_TitleTimer = 0;
                    g_TitleScanInitial = 0;
                    g_SaveFileMask = GetSaveFileMask(g_TitleMenuTables[TITLE_TABLE_SLOTS].row);
                } else {
                    if (SaveFilePresent(g_TitleScanFileIndex)) {
                        status = SaveFetchHeader(g_TitleMenuTables[TITLE_TABLE_SLOTS].row, g_TitleScanFileIndex);
                    } else {
                        status = 0;
                    }
                    g_TitleScanFileIndex++;
                    if (status) {
                        g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                        SysMenuRequestAddWindow(g_SaveErrorStrings[SAVE_ERROR_STR_UNREADABLE], TEXT_RED);
                        PlaySfx(SFX_MENU_BAD);
                    }
                    // Original bug: goes on to the files even if the last one was unreadable.
                    if (g_TitleScanFileIndex == NUM_SAVE_FILES_PER_CARD) {
                        g_TitleScanFileIndex = NUM_SAVE_FILES_PER_CARD - 1;
                        g_MenuStartMode = START_MENU_MODE_CHECKING_WAIT;
                        g_TitleTimer = SAVE_TRANSITION_DELAY;
                        PlaySfx(SFX_MENU_CONFIRMED);
                    }
                }
            } else {
                g_TitleTimer--;
            }
            break;
        case START_MENU_MODE_CHECKING_WAIT:
            if (g_TitleTimer == 0) {
                g_MenuStartMode = START_MENU_MODE_SELECT_FILE;
            }
            g_TitleTimer--;
            break;
        case START_MENU_MODE_LOADING:
            if (g_TitleTimer != 0) {
                g_TitleTimer--;
                break;
            }
            g_SavemapBusy = 1;
            saveId = g_TitleMenuTables[TITLE_TABLE_FILES].row + g_TitleMenuTables[TITLE_TABLE_FILES].rowOffset;
            if (g_TitleMenuTables[TITLE_TABLE_SLOTS].row) {
                saveId |= CARD_PORT_STRIDE;
            }
            status = LoadSaveFile(saveId);
            if (status == 0) {
                if (Savemap.header.checksum != SaveCalcChecksum(sizeof(SaveWork) - 4, &Savemap.header.leader_level)) {
                    g_MenuStartMode = START_MENU_MODE_SELECT_FILE;
                    PlaySfx(SFX_MENU_BAD);
                    SysMenuRequestAddWindow(g_SaveLabels[SAVE_STR_FILE_RUINED], TEXT_GREY);
                } else {
                    PlaySfx(SFX_MENU_SUCCESS);
                    g_TitleFadeState = MENU_FADE_OUT;
#ifndef RETAIL_JP
                    TitleApplySoundMode(CONFIG_SOUND(Savemap.config));
#endif
                }
            } else {
                g_MenuStartMode = START_MENU_MODE_SELECT_FILE;
                PlaySfx(SFX_MENU_BAD);
                // Original bug: shows "/15" instead of SAVE_STR_COULD_NOT_LOAD and passes status (1 or 2) as colour.
                SysMenuRequestAddWindow(g_SaveLabels[SAVE_STR_OF_15], status);
            }
            g_SavemapBusy = 0;
            break;
        case START_MENU_MODE_FORMAT_PROMPT:
            SysMenuHandleButtons(&g_TitleMenuTables[TITLE_TABLE_FORMAT]);
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (g_TitleMenuTables[TITLE_TABLE_FORMAT].row == PROMPT_YES) {
                    if (g_TitleMenuTables[TITLE_TABLE_SLOTS].row) {
                        formatStatus = format("bu10:");
                    } else {
                        formatStatus = format("bu00:");
                    }
                    g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                    if (formatStatus == 1) {
                        g_MemCardSlotStatus[g_TitleMenuTables[TITLE_TABLE_SLOTS].row][CARD_STATUS_UNFORMATTED] = 0;
                        SysMenuRequestAddWindow(g_SaveFormatStrings[SAVE_FORMAT_STR_DONE], TEXT_WHITE);
                        PlaySfx(SFX_MENU_SUCCESS);
                    } else {
                        SysMenuRequestAddWindow(g_SaveFormatStrings[SAVE_FORMAT_STR_FAILED], TEXT_WHITE);
                        PlaySfx(SFX_MENU_BAD);
                    }
                } else {
                    g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                    PlaySfx(SFX_MENU_BACK);
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                PlaySfx(SFX_MENU_BACK);
            }
            break;
        case START_MENU_MODE_TITLE:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                switch (g_TitleMenuTables[TITLE_TABLE_TITLE].row) {
                case TITLE_OPTION_NEW_GAME:
                    PlaySfx(SFX_MENU_SUCCESS);
                    g_TitleResult = TITLE_RESULT_NEW_GAME;
                    g_TitleFadeState = MENU_FADE_OUT;
                    break;
                case TITLE_OPTION_CONTINUE:
                    if (g_MemCardSlotStatus[CARD_SLOT_1][CARD_STATUS_INSERTED] ||
                        g_MemCardSlotStatus[CARD_SLOT_2][CARD_STATUS_INSERTED]) {
                        PlaySfx(SFX_MENU_CURSOR_MOVE);
                        SysMenuSetCursorMovement(&g_TitleMenuTables[TITLE_TABLE_SLOTS], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0,
                                                 WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                        g_MenuStartMode = START_MENU_MODE_SELECT_SLOT;
                    } else {
                        PlaySfx(SFX_MENU_BAD);
                    }
                    break;
                }
            } else {
                SysMenuHandleButtons(&g_TitleMenuTables[TITLE_TABLE_TITLE]);
            }
            break;
        }
    }
    return g_TitleResult;
}

static void TitleCleanup(void) {
    SysMenuLoadPartyPortraits();
    SysMenuStoreCharacterClutToRam(g_PartyPortraitClut);
    SysMenuLoadCharacterClutFromRam(g_SaveCharClutBackup);
    SysMenuRestoreFontPageVram(g_SaveFontVramBackup);
    SysMenuRestoreAvatarClutVram(g_SaveAvatarClutVramBackup);
    SaveCleanupCardEvents();
    PutDispEnv(g_TitleDispEnv);
    PutDrawEnv(g_TitleDrawEnv);
}

s32 SAVEMENU_Title(void) {
    s32 i;
    s32 ret;

    SysMenuCreateDrawenvDispenv(g_TitleDrawEnv, g_TitleDispEnv);
    g_TitleFadeState = MENU_FADE_IN;
    TitleInit();
    g_TitleBufferIndex = 0;
    for (i = 0;; i++) {
        InputUpdateKeyStates();
        SysMenuSetPoly(g_MenuPolyBuffers[g_TitleBufferIndex]);
        g_TitleActiveOT = g_TitleOrderingTable[g_TitleBufferIndex];
        ClearOTag(g_TitleActiveOT, 1);
        SysMenuSetOtag(g_TitleActiveOT);
        SysMenuDrawAddWindow();
        ret = TitleUpdate(i);
        if (g_TitleFadeState == MENU_FADE_DONE) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&g_TitleDispEnv[g_TitleBufferIndex]);
        PutDrawEnv(&g_TitleDrawEnv[g_TitleBufferIndex]);
        DrawOTag(g_TitleActiveOT);
        g_TitleBufferIndex ^= 1;
    }
    TitleCleanup();
    VSync(0);
    PutDispEnv(&g_TitleDispEnv[1]);
    PutDrawEnv(&g_TitleDrawEnv[1]);
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria((u8)i);
        }
    }
    SysCalcTotalLureGilPreempVal();
    return ret;
}
