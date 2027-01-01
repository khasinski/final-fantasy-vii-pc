//! PSYQ=3.3 CC1=2.7.2 COMM=true
// The battle menu: windows, lists, target cursor and banner. See battle_menu.h.

#include "battle_version.h"
#include "battle/battle_private.h"
#include <host/enhancements.h>

// The first Japanese release is close to the demo; the international one adds the enemy markers and the pause
// window of the translations.
// The lists of items and summons have one column in the translations.
#if defined(BATTLE_POST_JP) && !defined(RETAIL_JP_INT)
#define TRANSLATED
#endif
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define JAPANESE
#endif

#define OT_OVERLAY 35          // in front of every widget
#define CHAR_FULL_DIGIT_0 0x10 // the digits of the translated font

// Distance between the columns of the handicap window, which depends on the translation
#ifdef RETAIL_PAL_DE
#define HANDICAP_COLUMN_WIDTH 24
#elif defined(RETAIL_PAL_FR)
#define HANDICAP_COLUMN_WIDTH 68
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define HANDICAP_COLUMN_WIDTH 92
#else
#define HANDICAP_COLUMN_WIDTH 72
#endif

static void BattleMenuWidgetClose(s16 id);

u8 g_BattleItemListDirty;
u8 g_BattleMenuPartySlot;
u8 g_BattleMenuLocked;
u8 g_BattleBannerFrame280[460]; // from the disc
u8 g_BattleBannerFrame120[220] = {
    20, 0,   0,   0, 0,  232, 0,  0, 0,  0,   0,  0, 8,  232, 120, 0, 0,  0,   0,   0, 16, 224, 0,  0, 16, 0,   0,   0,
    24, 224, 120, 0, 16, 0,   2,  0, 0,  224, 8,  0, 0,  0,   16,  0, 8,  0,   2,   0, 0,  224, 24, 0, 0,  0,   16,  0,
    8,  0,   2,   0, 0,  224, 40, 0, 0,  0,   16, 0, 8,  0,   2,   0, 0,  224, 56,  0, 0,  0,   16, 0, 8,  0,   2,   0,
    0,  224, 72,  0, 0,  0,   16, 0, 8,  0,   2,  0, 0,  224, 88,  0, 0,  0,   16,  0, 8,  0,   2,  0, 0,  224, 104, 0,
    0,  0,   16,  0, 8,  0,   2,  0, 16, 232, 8,  0, 16, 0,   16,  0, 8,  0,   2,   0, 16, 232, 24, 0, 16, 0,   16,  0,
    8,  0,   2,   0, 16, 232, 40, 0, 16, 0,   16, 0, 8,  0,   2,   0, 16, 232, 56,  0, 16, 0,   16, 0, 8,  0,   2,   0,
    16, 232, 72,  0, 16, 0,   16, 0, 8,  0,   2,  0, 16, 232, 88,  0, 16, 0,   16,  0, 8,  0,   2,  0, 16, 232, 104, 0,
    16, 0,   16,  0, 8,  0,   0,  0, 0,  248, 0,  0, 8,  0,   0,   0, 24, 248, 120, 0, 8,  0,   0,  0,
};
u8 g_BattleBannerFrame312[508]; // from the disc
u8 g_BattleBannerFrameNone[3] = {0, 0, 0};
u8 g_BattleBannerActive = 0;
u16 g_BattleBannerMessageId = 0;
#ifdef FF7_RETAIL
#include "../../retail/battle/battle_menu_frames.inc"
#else
BattleMenuFrame g_BattleMenuFrames[29] = {
    {
        0,
        0,
        320,
        56,
        0,
        0,
        0,
        0,
        2,
        {
            {0, 0, 137, 56},
            {137, 0, 320, 56},
        },
        g_BattleBannerFrame280,
    },
    {
        72,
        4,
        55,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 56, 56},
        },
        g_BattleBannerFrame280,
    },
    {
        24,
        4,
        56,
        24,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 56, 24},
        },
        g_BattleBannerFrame280,
    },
    {
        24,
        4,
        56,
        24,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 56, 24},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        2,
        {
            {0, 0, 251, 56},
            {251, 0, 320, 56},
        },
        g_BattleBannerFrame120,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 56},
        },
        g_BattleBannerFrame120,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        2,
        {
            {0, 0, 251, 56},
            {251, 0, 320, 56},
        },
        g_BattleBannerFrame120,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        2,
        {
            {0, 0, 251, 56},
            {251, 0, 320, 56},
        },
        g_BattleBannerFrame120,
    },
    {
        0,
        0,
        320,
        60,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        8,
        320,
        60,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 60},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        0,
        320,
        60,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        {
            {0, 0, 0, 0},
        },
        0,
    },
    {
        50,
        4,
        220,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 120, 56},
        },
        g_BattleBannerFrameNone,
    },
    {
        50,
        8,
        164,
        58,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 164, 58},
        },
        g_BattleBannerFrame312,
    },
    {
        80,
        12,
        160,
        56,
        0,
        0,
        16,
        56,
        1,
        {
            {0, 0, 160, 56},
        },
        g_BattleBannerFrame312,
    },
    {
        96,
        16,
        128,
        24,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 128, 24},
        },
        g_BattleBannerFrame120,
    },
    {
        0,
        142,
        320,
        24,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 24},
        },
        g_BattleBannerFrame312,
    },
    {
        80,
        8,
        107,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 107, 56},
        },
        g_BattleBannerFrame312,
    },
    {
        16,
        16,
        288,
        24,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 288, 24},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 56},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 56},
        },
        g_BattleBannerFrame280,
    },
    {
        0,
        8,
        320,
        56,
        0,
        0,
        0,
        0,
        1,
        {
            {0, 0, 320, 56},
        },
        g_BattleBannerFrame280,
    },
};
#endif
void (*g_BattleMenuWidgetInit[NUM_WIDGETS])(void) = {
    BattleMenuStatusInit,       BattleMenuCommandInit,      BattleMenuChangeInit,        BattleMenuDefendInit,
    BattleMenuEnemySkillInit,   BattleMenuItemInit,         BattleMenuMagicInit,         BattleMenuSummonInit,
    BattleMenuNullInit,         BattleMenuOtherPartyPromptInit,  BattleMenuNullInit,          BattleMenuCoinInit,
    BattleMenuTargetStatusInit, BattleMenuNullInit,         BattleMenuNullInit,          BattleMenuLimitInit,
    BattleMenuNullInit,         BattleMenuNullInit,         BattleMenuNullInit,          BattleMenuManipulateInit,
    BattleMenuCoinInit,         BattleMenuTargetStatusInit, BattleMenuNullInit,          BattleMenuNullInit,
    BattleMenuLimitInit,        BattleMenuNullInit,         BattleMenuCaitSithSlotsInit, BattleMenuTifaSlotsInit,
    BattleMenuHandicapInit,     BattleMenuNullInit,         BattleMenuNullInit,          BattleMenuNullInit,
};
void (*g_BattleMenuWidgetUpdate[NUM_WIDGETS])(void) = {
    BattleMenuStatusUpdate,       BattleMenuCommandUpdate,    BattleMenuChangeUpdate,
    BattleMenuDefendUpdate,       BattleMenuEnemySkillUpdate, BattleMenuItemUpdate,
    BattleMenuMagicUpdate,        BattleMenuSummonUpdate,     BattleMenuNullUpdate,
    BattleMenuOtherPartyPromptUpdate,  BattleMenuNullUpdate,       BattleMenuCoinUpdate,
    BattleMenuTargetStatusUpdate, BattleMenuNullUpdate,       BattleMenuNullUpdate,
    BattleMenuLimitUpdate,        BattleMenuNullUpdate,       BattleMenuNullUpdate,
    BattleMenuNullUpdate,         BattleMenuManipulateUpdate, BattleMenuCoinUpdate,
    BattleMenuTargetStatusUpdate, BattleMenuNullUpdate,       BattleMenuNullUpdate,
    BattleMenuLimitUpdate,        BattleMenuNullUpdate,       BattleMenuCaitSithSlotsUpdate,
    BattleMenuTifaSlotsUpdate,    BattleMenuHandicapUpdate,   BattleMenuNullUpdate,
    BattleMenuNullUpdate,         BattleMenuNullUpdate,
};
// never read: BattleMenuWidgetClose only changes the state
void (*g_BattleMenuWidgetClose[NUM_WIDGETS])(void) = {
    BattleMenuStatusClose,       BattleMenuCommandClose,      BattleMenuChangeClose,        BattleMenuDefendClose,
    BattleMenuEnemySkillClose,   BattleMenuItemClose,         BattleMenuMagicClose,         BattleMenuSummonClose,
    BattleMenuNullClose,         BattleMenuNullClose,         BattleMenuNullClose,          BattleMenuCoinClose,
    BattleMenuTargetStatusClose, BattleMenuNullClose,         BattleMenuNullClose,          BattleMenuLimitClose,
    BattleMenuNullClose,         BattleMenuNullClose,         BattleMenuNullClose,          BattleMenuManipulateClose,
    BattleMenuCoinClose,         BattleMenuTargetStatusClose, BattleMenuNullClose,          BattleMenuNullClose,
    BattleMenuLimitClose,        BattleMenuNullClose,         BattleMenuCaitSithSlotsClose, BattleMenuTifaSlotsClose,
    BattleMenuHandicapClose,     BattleMenuNullClose,         BattleMenuNullClose,          BattleMenuNullClose,
};
s16 g_BattleMenuWait = 0; // unused
s16 g_BattleTargetInvalid = 0;
s16 g_BattleMenuResetPending = 0;
u8 g_BattleTargetWork[8] = {0, 0, 0, 0, 0, 0, 0, 0}; // unused
s32 g_TargetCursorDrawn = -1;
s16 g_TargetCursorErase = 0;
s16 g_BattleMenuBusy = 0;
u16 g_BattleAmountDivisors[5] = {10000, 1000, 100, 10, 1};
u8 g_BattleWidgetOrder[8] = {0, 1, 2, 3, 5, 255, 0, 0}; // unused
s32 g_BattleActionNamePending = 0;
s32 g_BattleActionNameCommand = 0;
s32 g_BattleActionNameId = 0;
u8 g_BattleEmptyText[2] = {TEXT_END, 0};
#ifdef BATTLE_POST_JP
#if defined(RETAIL_JP_INT)
u8 g_BattlePauseText[6] = {0xC3, 0xB4, 0xC8, 0xC6, 0xB8, 0xFF} /* "ＰＡＵＳＥ" */;
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
u8 g_BattlePauseText[6] = {0x30, 0x41, 0x55, 0x53, 0x41, 0xFF} /* "Pausa" */;
#else
u8 g_BattlePauseText[6] = {0x30, 0x41, 0x55, 0x53, 0x45, 0xFF} /* "Pause" */;
#endif
#endif
u16 g_WCommandFirstActionId = 0;
u8 g_BattlePrevLimitReadyMask = 0;
u8* g_BattleBannerFrame280s[4] = { // unused
    g_BattleBannerFrame280,
    g_BattleBannerFrame280,
    g_BattleBannerFrame280,
    g_BattleBannerFrame280,
};
#ifndef COMMAND_WINDOW_WIDTHS
#define COMMAND_WINDOW_WIDTHS 60, 104, 152, 192
#endif
u8 g_BattleCommandWindowWidths[4] = {COMMAND_WINDOW_WIDTHS}; // by the number of columns
u8 g_BattleLimitWindowHeights[4] = {28, 44, 60, 0};
BattleManipulateAttack g_BattleManipulateAttacks[NUM_ENEMY][16];
u8 g_BattleWidgetState[NUM_WIDGETS];
SPRT g_TargetCursorSprts[2];
SPRT g_TargetCursorSaveSprts[2][4];
SPRT g_TargetCursorRestoreSprts[2];
TILE g_TargetCursorTiles[2][6];
DR_ENV g_TargetCursorDrEnvs[2];
DR_ENV g_TargetCursorSaveDrEnvs[2];
DR_ENV g_TargetCursorSaveWrapDrEnvs[2];
DR_ENV g_TargetCursorRestoreDrEnvs[2];
DRAWENV g_TargetCursorDrawEnvs[2];
const u8* g_BattleBannerText;
u8 g_BattleAmountText[80];
u8 g_BattleWidgetLayer;
u16 g_WCommandFirstListIndex;
u8 g_WCommandFirstTargetMode;
u16 g_WCommandFirstTargetMask;
u8 g_WCommandFirstTargetUnit;
u8 g_WCommandFirstTargetZone;
s32 g_BattleCursorMemory;
u8 g_HandicapState;
DRAWENV g_BattleWidgetDrawEnv;
volatile s32 g_DbIndex;
MenuTable g_BattleMenuTables[NUM_PARTY][NUM_BATTLE_TABLES];
u8 g_BattleMenuOpenSoundPlayed;
s32 g_BattleMenuInputLocked;
RECT g_BattleBannerTexWindows[3];
s16 g_BattleMenuListIndex;
s16 g_TargetCursorIcon;
s32 g_TargetCursorSavedX;
s32 g_TargetCursorSavedY;
u32 g_BattleCoinAmount;
s16 g_BattleLimitCursorHidden;
u8 g_BattleManipulatedEnemy;
s16 g_BattleTargetStatusKind;
s16 g_BattleLimitCount;
u8 g_HandicapFlag; // only cleared
u8 g_HandicapReelSeed;
void* g_BattlePrim;
BattleSpriteCursor g_BattleFrameSpriteCursor;
BattleSpriteCursor g_BattleBannerSpriteCursor;

// The tile that fades the menu with the rest of the screen, and the hand next to the selected entry.
static void BattleMenuDrawFadeAndCursor(OT_TYPE* ot) {
    s32 column;
    s32 x;
    s32 handX;

    if (g_BattleScreenFadeActive) {
        setTile(g_PolyPtr.tile);
        SetSemiTrans(g_PolyPtr.tile, 1);
        g_PolyPtr.tile->x0 = 0;
        g_PolyPtr.tile->y0 = 0;
        g_PolyPtr.tile->w = BATTLE_SCREEN_WIDTH;
        g_PolyPtr.tile->h = BATTLE_MENU_HEIGHT;
        g_PolyPtr.tile->r0 = g_BattleScreenFadeR;
        g_PolyPtr.tile->g0 = g_BattleScreenFadeG;
        g_PolyPtr.tile->b0 = g_BattleScreenFadeB;
        AddPrim(&ot[OT_OVERLAY], g_PolyPtr.tile++);
        SetDefDrawEnv(&g_BattleWidgetDrawEnv, 0, BATTLE_MENU_Y(g_DbIndex), BATTLE_SCREEN_WIDTH, BATTLE_MENU_HEIGHT);
        g_BattleWidgetDrawEnv.dfe = 1;
        g_BattleWidgetDrawEnv.isbg = 0;
        g_BattleWidgetDrawEnv.tpage = MENU_TPAGE(2);
        SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
        AddPrim(&ot[OT_OVERLAY], g_PolyPtr.dr_env);
        g_PolyPtr.dr_env++;
    }
    switch (g_BattleMenuModalWidgetId) {
    case WIDGET_COMMAND: {
        u8* slot = &g_BattleMenuPartySlot; // read directly, it compiles to other code

        if (g_BattleWidgetState[WIDGET_COMMAND] != WIDGET_STATE_OPEN) {
            return;
        }
        column = g_BattleMenuTables[*slot][BATTLE_TABLE_COMMAND].column;
        x = g_BattleMenuFrames[WIDGET_COMMAND].x + column * 44;
        handX = x - 18;
        if (column != 0) {
            handX = x - 10;
        }
        g_BattleHandCursorPos.vx = handX;
        g_BattleHandCursorPos.vy = g_BattleMenuFrames[WIDGET_COMMAND].y +
                                   g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND].row * 12 + 7;
        break;
    }
    case WIDGET_LIMIT:
        if (g_BattleWidgetState[WIDGET_LIMIT] != WIDGET_STATE_OPEN || g_BattleLimitCursorHidden) {
            return;
        }
        g_BattleHandCursorPos.vx = g_BattleMenuFrames[WIDGET_LIMIT].x - 18;
        g_BattleHandCursorPos.vy = g_BattleMenuFrames[WIDGET_LIMIT].y +
                                   g_BattleMenuTables[g_BattleMenuLimitSlot][BATTLE_TABLE_LIMIT].row * 15 + 11;
        break;
    case WIDGET_CHANGE:
    case WIDGET_DEFEND: {
        u16 frameX = g_BattleMenuFrames[g_BattleMenuModalWidgetId].x;
        u16 frameY = g_BattleMenuFrames[g_BattleMenuModalWidgetId].y;
        g_BattleHandCursorPos.vx = frameX - 18;
        g_BattleHandCursorPos.vy = frameY + 8;
        break;
    }
    case WIDGET_ITEM:
        if (g_BattleWidgetState[WIDGET_ITEM] != WIDGET_STATE_OPEN) {
            return;
        }
#ifdef TRANSLATED
        g_BattleHandCursorPos.vx = 20;
#else
        g_BattleHandCursorPos.vx = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].column ? 155 : 0;
#endif
        g_BattleHandCursorPos.vy = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].row * 16 + 16;
        break;
    case WIDGET_MAGIC:
        if (g_BattleWidgetState[WIDGET_MAGIC] != WIDGET_STATE_OPEN) {
            return;
        }
#ifdef TRANSLATED
        g_BattleHandCursorPos.vx = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].column * 78 - 3;
#else
        g_BattleHandCursorPos.vx = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].column * 78;
#endif
        g_BattleHandCursorPos.vy = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].row * 16 + 16;
        break;
    case WIDGET_SUMMON:
        if (g_BattleWidgetState[WIDGET_SUMMON] != WIDGET_STATE_OPEN) {
            return;
        }
#ifdef TRANSLATED
        g_BattleHandCursorPos.vx = 30;
#else
        g_BattleHandCursorPos.vx = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].column ? 120 : 0;
#endif
        g_BattleHandCursorPos.vy = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].row * 16 + 16;
        break;
    case WIDGET_ENEMY_SKILL:
        if (g_BattleWidgetState[WIDGET_ENEMY_SKILL] != WIDGET_STATE_OPEN) {
            return;
        }
        g_BattleHandCursorPos.vx = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].column ? 120 : 0;
        g_BattleHandCursorPos.vy = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].row * 16 + 16;
        break;
    case WIDGET_COIN: {
        s32 offset;

        if (g_BattleWidgetState[WIDGET_COIN] != WIDGET_STATE_OPEN) {
            return;
        }
        g_BattleHandCursorPos.vx = g_BattleMenuFrames[WIDGET_COIN].x - 18;
        offset = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COIN].row * 12 + 7;
        g_BattleHandCursorPos.vy = g_BattleMenuFrames[WIDGET_COIN].y + offset;
        break;
    }
    case WIDGET_MANIPULATE: {
        s32 offset;

        if (g_BattleWidgetState[WIDGET_MANIPULATE] != WIDGET_STATE_OPEN) {
            return;
        }
        g_BattleHandCursorPos.vx = g_BattleMenuFrames[WIDGET_MANIPULATE].x - 18;
        offset = g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE].row * 16 + 8;
        g_BattleHandCursorPos.vy = g_BattleMenuFrames[WIDGET_MANIPULATE].y + offset;
        break;
    }
    case WIDGET_HANDICAP: {
        s32 offset;
        u16 cursorY;
        u16 cursorX;

        if (g_BattleWidgetState[WIDGET_HANDICAP] != WIDGET_STATE_OPEN || g_HandicapState != HANDICAP_STATE_MENU) {
            return;
        }
        cursorY = g_BattleMenuFrames[WIDGET_HANDICAP].y;
        offset = g_BattleMenuTables[0][BATTLE_TABLE_HANDICAP].column * HANDICAP_COLUMN_WIDTH + 20;
        cursorX = g_BattleMenuFrames[WIDGET_HANDICAP].x + offset;
        cursorY += 31;
        g_BattleHandCursorPos.vy = cursorY;
        g_BattleHandCursorPos.vx = cursorX;
        break;
    }
    case WIDGET_OTHER_PARTY_PROMPT: {
#ifdef TRANSLATED
        s32 offset;

        if (g_BattleWidgetState[WIDGET_OTHER_PARTY_PROMPT] != WIDGET_STATE_OPEN) {
            return;
        }
        offset =
            g_BattleMenuTables[0][BATTLE_TABLE_OTHER_PARTY_PROMPT].column * (BattleOtherPartyPromptAnswerWidth() + 32) +
            10;
        g_BattleHandCursorPos.vy = g_BattleMenuFrames[WIDGET_OTHER_PARTY_PROMPT].y + 31;
        g_BattleHandCursorPos.vx = g_BattleMenuFrames[WIDGET_OTHER_PARTY_PROMPT].x + offset;
#else
        s32 offset;
        u16 cursorY;
        u16 cursorX;

        if (g_BattleWidgetState[WIDGET_OTHER_PARTY_PROMPT] != WIDGET_STATE_OPEN) {
            return;
        }
        cursorY = g_BattleMenuFrames[WIDGET_OTHER_PARTY_PROMPT].y;
        offset = g_BattleMenuTables[0][BATTLE_TABLE_OTHER_PARTY_PROMPT].column * 52 + 85;
        cursorX = g_BattleMenuFrames[WIDGET_OTHER_PARTY_PROMPT].x + offset;
        cursorY += 31;
        g_BattleHandCursorPos.vy = cursorY;
        g_BattleHandCursorPos.vx = cursorX;
#endif
        break;
    }
    case WIDGET_STATUS:
    default:
        return;
    }
    if (!(g_Pad0Keys & PAD_SQUARE)) {
        setSprt(g_PolyPtr.sprt);
        SetSemiTrans(g_PolyPtr.sprt, 1);
        SetShadeTex(g_PolyPtr.sprt, 1);
        g_PolyPtr.sprt->x0 = g_BattleHandCursorPos.vx;
        g_PolyPtr.sprt->y0 = g_BattleHandCursorPos.vy;
        g_PolyPtr.sprt->u0 = 224;
        g_PolyPtr.sprt->v0 = 8;
        g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
        g_PolyPtr.sprt->w = TARGET_CURSOR_WIDTH;
        g_PolyPtr.sprt->h = TARGET_CURSOR_HEIGHT;
        AddPrim(&ot[OT_OVERLAY], g_PolyPtr.sprt);
        g_PolyPtr.sprt++;
        SetDefDrawEnv(&g_BattleWidgetDrawEnv, 0, BATTLE_MENU_Y(g_DbIndex), BATTLE_SCREEN_WIDTH, BATTLE_MENU_HEIGHT);
        g_BattleWidgetDrawEnv.dfe = 1;
        g_BattleWidgetDrawEnv.isbg = 0;
        g_BattleWidgetDrawEnv.tpage = MENU_TPAGE(2);
        SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
        AddPrim(&ot[OT_OVERLAY], g_PolyPtr.dr_env);
        g_PolyPtr.dr_env++;
    }
}

// Clips to the inside of a list window, so a scrolling list doesn't draw over its frame.
void BattleMenuSetListClip(s16 id) {
    s32 offsetY;
    s32 y;

    SetDefDrawEnv(&g_BattleWidgetDrawEnv, g_BattleMenuFrames[id].x, g_BattleMenuFrames[id].y + BATTLE_MENU_Y(g_DbIndex),
                  g_BattleMenuFrames[id].w, g_BattleMenuFrames[id].h);
    g_BattleWidgetDrawEnv.isbg = 0;
    g_BattleWidgetDrawEnv.dfe = 1;
    g_BattleWidgetDrawEnv.clip.x = g_BattleMenuFrames[id].offsetX + g_BattleMenuFrames[id].x;
    offsetY = g_BattleMenuFrames[id].offsetY;
    y = g_BattleMenuFrames[id].y;
    g_BattleWidgetDrawEnv.clip.y =
        g_DbIndex == 0 ? y + offsetY + BATTLE_MENU_Y(0) + 3 : offsetY + y + BATTLE_MENU_Y(1) + 3;
    g_BattleWidgetDrawEnv.clip.w = g_BattleMenuFrames[id].curW;
    g_BattleWidgetDrawEnv.clip.h = g_BattleMenuFrames[id].curH - 6;
    g_BattleWidgetDrawEnv.tpage = MENU_TPAGE(2);
    SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
    AddPrim(g_CurrentOT, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

s16 BattleMenuWidgetGetState(s16 id) { return g_BattleWidgetState[id]; }

// x or y of -1 leaves the widget where it was
void BattleMenuWidgetOpen(s16 x, s16 y, s16 id) {
    g_BattleWidgetState[id] = WIDGET_STATE_OPENING;
    if (x != -1 && y != -1) {
        g_BattleMenuFrames[id].x = x;
        g_BattleMenuFrames[id].y = y;
    }
    g_BattleMenuFrames[id].curH = g_BattleMenuFrames[id].curW = 1;
    g_BattleMenuFrames[id].offsetX = g_BattleMenuFrames[id].w / 2;
    g_BattleMenuFrames[id].offsetY = g_BattleMenuFrames[id].h / 2;
    g_BattleMenuWidgetInit[id]();
}

static void BattleMenuWidgetClose(s16 id) { g_BattleWidgetState[id] = WIDGET_STATE_CLOSING; }

void BattleTargetCursorReset(void) {
    g_TargetCursorDrawn = 0;
    g_TargetCursorSavedX = -256;
    g_TargetCursorSavedY = -256;
}

// The cursor itself. It is clipped to the scene: from line 8 of the frame buffer down to the menu strip.
static void BattleTargetCursorQueueSprite(OT_TYPE* ot, s16 x, s16 y) {
    setSprt(&g_TargetCursorSprts[g_BattleMenuDbIndex]);
    setSemiTrans(&g_TargetCursorSprts[g_BattleMenuDbIndex], 1);
    setShadeTex(&g_TargetCursorSprts[g_BattleMenuDbIndex], 1);
    g_TargetCursorSprts[g_BattleMenuDbIndex].x0 = x;
    g_TargetCursorSprts[g_BattleMenuDbIndex].y0 = y;
    if (g_TargetCursorIcon != 0) {
        if (g_TargetCursorIcon == 2) {
            g_TargetCursorSprts[g_BattleMenuDbIndex].u0 = 40;
            g_TargetCursorSprts[g_BattleMenuDbIndex].v0 = 16;
            g_TargetCursorSprts[g_BattleMenuDbIndex].clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_WHITE);
        } else {
            g_TargetCursorSprts[g_BattleMenuDbIndex].u0 = 224;
            g_TargetCursorSprts[g_BattleMenuDbIndex].v0 = 8;
            g_TargetCursorSprts[g_BattleMenuDbIndex].clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
        }
    } else {
        g_TargetCursorSprts[g_BattleMenuDbIndex].u0 = 200;
        g_TargetCursorSprts[g_BattleMenuDbIndex].v0 = 8;
        g_TargetCursorSprts[g_BattleMenuDbIndex].clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
    }
    g_TargetCursorSprts[g_BattleMenuDbIndex].w = TARGET_CURSOR_WIDTH;
    g_TargetCursorSprts[g_BattleMenuDbIndex].h = TARGET_CURSOR_HEIGHT;
    addPrim(ot, &g_TargetCursorSprts[g_BattleMenuDbIndex]);
    SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 0, g_DbIndex ? 0 : 240, BATTLE_SCREEN_WIDTH,
                  BATTLE_VIEW_HEIGHT);
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].clip.y += 8;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].clip.h -= 8;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = MENU_TPAGE(2);
    SetDrawEnv(&g_TargetCursorDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
    addPrim(ot, &g_TargetCursorDrEnvs[g_BattleMenuDbIndex]);
}

// Copies what is under the cursor into the (hidden) menu strip of the other buffer. The picture is used
// as a texture, so a cursor over the seam between two texture pages takes two sprites.
static void BattleTargetCursorSaveBackground(OT_TYPE* ot, s16 x, s16 y) {
    s16 pageX;
    s16 pageY;

    if (g_DbIndex != 0) {
        if (x > 256 - TARGET_CURSOR_WIDTH && x < 256) {
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].x0 = 256 - x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].u0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].v0 = y;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].w = x - (256 - TARGET_CURSOR_WIDTH);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2, 240 + BATTLE_VIEW_HEIGHT,
                          TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, 256, 0);
            SetDrawEnv(&g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex]);
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].x0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].u0 = x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].v0 = y;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].w = 256 - x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1]);
            setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][0]);
            setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][0], 0, 0);
            setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][0], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][0], 0, 0, 0);
            AddPrim(ot, &g_TargetCursorTiles[g_BattleMenuDbIndex][0]);
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2, 240 + BATTLE_VIEW_HEIGHT,
                          TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, 0, 0);
            SetDrawEnv(&g_TargetCursorSaveWrapDrEnvs[g_BattleMenuDbIndex],
                       &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveWrapDrEnvs[g_BattleMenuDbIndex]);
        } else {
            pageX = x & 0x100;
            pageY = (g_DbIndex == 0) << 8;
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].x0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].u0 = x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].v0 = y - (g_DbIndex == 0 ? 16 : 0);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].w = TARGET_CURSOR_WIDTH;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][1]);
            setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][1], 0, 0);
            setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][1], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][1], 0, 0, 0);
            AddPrim(ot, &g_TargetCursorTiles[g_BattleMenuDbIndex][1]);
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2,
                          g_DbIndex != 0 ? 240 + BATTLE_VIEW_HEIGHT : BATTLE_VIEW_HEIGHT, TARGET_CURSOR_WIDTH,
                          TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, pageX, pageY);
            SetDrawEnv(&g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex]);
        }
    } else {
        if (x > 256 - TARGET_CURSOR_WIDTH && x < 256) {
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].x0 = 256 - x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].u0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].v0 = y - 16;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].w = x - (256 - TARGET_CURSOR_WIDTH);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2, BATTLE_VIEW_HEIGHT, TARGET_CURSOR_WIDTH,
                          TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, 256, 256);
            SetDrawEnv(&g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex]);
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].x0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].u0 = x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].v0 = y - 16;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].w = 256 - x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][1]);
            setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][2]);
            setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][2], 0, 0);
            setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][2], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][2], 0, 0, 0);
            AddPrim(ot, &g_TargetCursorTiles[g_BattleMenuDbIndex][2]);
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2, BATTLE_VIEW_HEIGHT, TARGET_CURSOR_WIDTH,
                          TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, 0, 256);
            SetDrawEnv(&g_TargetCursorSaveWrapDrEnvs[g_BattleMenuDbIndex],
                       &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveWrapDrEnvs[g_BattleMenuDbIndex]);
        } else {
            setSprt(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            SetShadeTex(&g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0], 1);
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].x0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].y0 = 0;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].u0 = x;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].v0 = y - 16;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].w = TARGET_CURSOR_WIDTH;
            g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0].h = TARGET_CURSOR_HEIGHT;
            addPrim(ot, &g_TargetCursorSaveSprts[g_BattleMenuDbIndex][0]);
            setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][3]);
            setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][3], 0, 0);
            setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][3], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][3], 0, 0, 0);
            // Bug of the original: this tile goes into the OT the menu was drawn with last, so it is made again below
            AddPrim(g_CurrentOT, &g_TargetCursorTiles[g_BattleMenuDbIndex][3]);
            setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][4]);
            setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][4], 0, 0);
            setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][4], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
            setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][4], 0, 0, 0);
            AddPrim(ot, &g_TargetCursorTiles[g_BattleMenuDbIndex][4]);
            pageX = x & 0x100;
            SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], 2, BATTLE_VIEW_HEIGHT, TARGET_CURSOR_WIDTH,
                          TARGET_CURSOR_HEIGHT);
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
            g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, pageX, 256);
            SetDrawEnv(&g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
            addPrim(ot, &g_TargetCursorSaveDrEnvs[g_BattleMenuDbIndex]);
        }
    }
}

// With a prototype the callers would convert x and y, and the original does not.
static void BattleTargetCursorRestoreBackground(ot, x, y) OT_TYPE* ot;
s16 x;
s16 y;
{
    setSprt(&g_TargetCursorRestoreSprts[g_BattleMenuDbIndex]);
    SetShadeTex(&g_TargetCursorRestoreSprts[g_BattleMenuDbIndex], 1);
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].x0 = 0;
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].y0 = 0;
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].u0 = 2;
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].v0 = g_DbIndex != 0 ? BATTLE_VIEW_HEIGHT - 16 : BATTLE_VIEW_HEIGHT;
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].w = TARGET_CURSOR_WIDTH;
    g_TargetCursorRestoreSprts[g_BattleMenuDbIndex].h = TARGET_CURSOR_HEIGHT;
    addPrim(ot, &g_TargetCursorRestoreSprts[g_BattleMenuDbIndex]);
    setTile(&g_TargetCursorTiles[g_BattleMenuDbIndex][5]);
    setXY0(&g_TargetCursorTiles[g_BattleMenuDbIndex][5], 0, 0);
    setWH(&g_TargetCursorTiles[g_BattleMenuDbIndex][5], TARGET_CURSOR_WIDTH, TARGET_CURSOR_HEIGHT);
    setRGB0(&g_TargetCursorTiles[g_BattleMenuDbIndex][5], 0, 0, 0);
    AddPrim(ot, &g_TargetCursorTiles[g_BattleMenuDbIndex][5]);
    SetDefDrawEnv(&g_TargetCursorDrawEnvs[g_BattleMenuDbIndex], x, y + (g_DbIndex == 0 ? 240 : 0), TARGET_CURSOR_WIDTH,
                  TARGET_CURSOR_HEIGHT);
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].isbg = 0;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].dfe = 1;
    g_TargetCursorDrawEnvs[g_BattleMenuDbIndex].tpage = GetTPage(2, 0, 0, g_DbIndex != 0 ? 256 : 0);
    SetDrawEnv(&g_TargetCursorRestoreDrEnvs[g_BattleMenuDbIndex], &g_TargetCursorDrawEnvs[g_BattleMenuDbIndex]);
    addPrim(ot, &g_TargetCursorRestoreDrEnvs[g_BattleMenuDbIndex]);
}

#define CURSOR_ON_SCREEN(x, y)                                                                                         \
    (((x) >= 0 && (x) < BATTLE_SCREEN_WIDTH - TARGET_CURSOR_WIDTH) && ((y) >= 16 && (y) < BATTLE_VIEW_HEIGHT))

// Primitives are queued front to back: the old background goes back first, then the new one is saved,
// then the cursor is drawn.
static void BattleTargetCursorDraw(OT_TYPE* ot, s16 unit) {
    SVECTOR position; // unused, like the offset
    SVECTOR offset = {0, 0, 0};
    s16 x;
    s16 y;

    if (g_BattleModels[unit].defaultRotY == 0) {
        x = g_BattleModelScreenPos[unit].prevX - TARGET_CURSOR_WIDTH;
        g_TargetCursorIcon = 1;
    } else {
        x = g_BattleModelScreenPos[unit].prevX;
        g_TargetCursorIcon = 0;
    }
    x &= ~1;
    y = g_BattleModelScreenPos[unit].prevY;
    y &= ~1;
    if (g_BattleMenuLocked != 0 || g_BattleTargetInvalid != 0) {
        x = 32;
        y = 134;
        if (g_BattleMenuFrameCount & 8) {
            g_TargetCursorIcon = 2;
        } else {
            g_TargetCursorIcon = 1;
        }
    }
    if (!g_TargetCursorDrawn) {
        if (CURSOR_ON_SCREEN(x, y)) {
            BattleTargetCursorQueueSprite(ot, x, y);
        }
        if (CURSOR_ON_SCREEN(x, y)) {
            BattleTargetCursorSaveBackground(ot, x, y);
        }
        g_TargetCursorSavedX = x;
        g_TargetCursorSavedY = y;
        g_TargetCursorDrawn = 1;
    } else {
        if (CURSOR_ON_SCREEN(x, y)) {
            BattleTargetCursorQueueSprite(ot, x, y);
        }
        if (CURSOR_ON_SCREEN(x, y)) {
            BattleTargetCursorSaveBackground(ot, x, y);
        }
        if (CURSOR_ON_SCREEN(g_TargetCursorSavedX, g_TargetCursorSavedY)) {
            BattleTargetCursorRestoreBackground(ot, g_TargetCursorSavedX, g_TargetCursorSavedY);
        }
        g_TargetCursorSavedX = x;
        g_TargetCursorSavedY = y;
    }
}

static void BattleTargetCursorDrawOnUnit(OT_TYPE* ot, s16 unit) { BattleTargetCursorDraw(ot, unit); }

void BattleTargetCursorUpdate(OT_TYPE* ot) {
    if (HostWidescreen()) {
        // Widescreen squeezes the display buffer horizontally, so VRAM save-under
        // coordinates do not match screen X. The cursor is queued directly into
        // otFront in BattleBannerUpdate instead.
        return;
    }
    if (g_BattleMenuModalWidgetId == WIDGET_STATUS) {
        BattleTargetCursorDrawOnUnit(ot, g_BattleTargetCursorUnit);
        return;
    }
    if (g_TargetCursorErase && CURSOR_ON_SCREEN(g_TargetCursorSavedX, g_TargetCursorSavedY)) {
        BattleTargetCursorRestoreBackground(ot, g_TargetCursorSavedX, g_TargetCursorSavedY);
    }
}

void BattleMenuResetPrimBuffer(void) { SysMenuSetPoly(g_MenuPolyBuffers); }

// unused
static void BattleMenuClearBusy(void) { g_BattleMenuBusy = 0; }

// Amount of a Coin command, which counts in tens of Gil: a zero and the word for Gil are added.
static void BattleFormatAmountString(s32 value) {
    s32 i;
    s32 digit;
    u8 pos;
    u8 leading;

    pos = 0;
    leading = 1;
    for (i = 0; i < 5; i++) {
        digit = value / g_BattleAmountDivisors[i];
        if (digit == 0) {
            if (!leading) {
#ifdef TRANSLATED
                g_BattleAmountText[pos++] = CHAR_FULL_DIGIT_0;
            }
#else
                g_BattleAmountText[pos++] = CHAR_DIGIT_0;
            }
#endif
        } else {
            leading = 0;
#ifdef TRANSLATED
            g_BattleAmountText[pos++] = digit + CHAR_FULL_DIGIT_0;
#else
            g_BattleAmountText[pos++] = digit + CHAR_DIGIT_0;
#endif
        }
        value %= g_BattleAmountDivisors[i];
    }
#ifdef TRANSLATED
    g_BattleAmountText[pos++] = CHAR_FULL_DIGIT_0;
    for (i = 0; i < 5; i++) {
        g_BattleAmountText[pos++] = g_BattleGilText[i];
    }
#else
    g_BattleAmountText[pos++] = CHAR_DIGIT_0;
    g_BattleAmountText[pos++] = CHAR_GIL_1;
    g_BattleAmountText[pos++] = CHAR_GIL_2;
    g_BattleAmountText[pos] = TEXT_END;
#endif
}

// Banner at the top of the screen with the name of an action or a message, or the help line above the menu.
// The scene's OT is used, so this packs its primitives into the scene's buffer.
static void BattleBannerDraw(OT_TYPE* ot, s16 id, u8 command, u16 actionId, s32 unused) {
    u8 buffer[256]; // unused, but the original has room for it on the stack
    s32 x, y;
    u8 tinted;
    s16 i;
    s16 pos;
    s16 count;
    s16 color;
    s16 textY;
    u8 c;
    u8 u;
    s16 v;
    u16 clut;
    u8 width; // of a letter: 3 bits of space before it, 5 bits of advance
    s16 advance;
    s16 w;
    s16 h;
    u8* start;
    u8* text;

    tinted = 0;
    color = TEXT_WHITE;
    textY = 6;
    x = g_BattleMenuFrames[id].x;
    y = g_BattleMenuFrames[id].y;
    switch (id) {
    case WIDGET_ACTION_NAME:
#ifndef JAPANESE
        id = WIDGET_BANNER;
        x = g_BattleMenuFrames[WIDGET_BANNER].x;
        y = g_BattleMenuFrames[WIDGET_BANNER].y;
#endif
        switch (command) {
        case 0:
        case CMD_MAGIC:
            text = SysKernGetString(STRING_MAGIC, actionId, KERNEL_NAME);
            break;
        case CMD_SUMMON:
            text = SysKernGetString(STRING_SUMMON_ATTACK, actionId, KERNEL_NAME);
            break;
        case CMD_ITEM:
            text = SysKernGetString(STRING_ITEM, actionId, KERNEL_NAME);
            break;
        case CMD_LIMIT:
            text = SysKernGetString(STRING_LIMIT, actionId, KERNEL_NAME);
            break;
        case CMD_ENEMY_SKILL:
            text = SysKernGetString(STRING_ENEMY_SKILL, actionId, KERNEL_NAME);
            break;
        case CMD_ENEMY_ATTACK:
            text = SysKernGetString(STRING_ENEMY_ATTACK, actionId, KERNEL_NAME);
            break;
        case CMD_COIN:
            BattleFormatAmountString(actionId);
            text = g_BattleAmountText;
            break;
        case CMD_THROW:
            text = SysKernGetString(STRING_ITEM, actionId, KERNEL_NAME);
            break;
        default:
            text = SysKernGetString(STRING_MAGIC, 0, KERNEL_NAME);
            break;
        }
        break;
    case WIDGET_HELP:
    case WIDGET_BANNER:
        text = (u8*)g_BattleBannerText;
        break;
    }
    start = text;
    pos = 0;
    for (i = 0; i < 256; i++) {
        c = *text;
        if (c == TEXT_END) {
            break;
        }
        if (c == TEXT_FONT_PAGE1) {
            text++;
            width = g_FontWidths[*text + FONT_PAGE1_GLYPHS];
            pos += FONT_LEFT(width);
            pos += FONT_ADVANCE(width);
        } else if (c == TEXT_FONT_PAGE2) {
            text++;
            width = g_FontWidths[*text + FONT_PAGE2_GLYPHS];
            pos += FONT_LEFT(width);
            pos += FONT_ADVANCE(width);
        } else if (c == TEXT_FONT_PAGE3) {
            text++;
            width = g_FontWidths[*text + FONT_PAGE3_GLYPHS];
            pos += FONT_LEFT(width);
            pos += FONT_ADVANCE(width);
        } else if (c == TEXT_COLOR) {
            tinted = 1;
            text++;
        } else {
            width = g_FontWidths[c];
            pos += FONT_LEFT(width);
            pos += FONT_ADVANCE(width);
        }
        text++;
    }
    text = start;
    pos = g_BattleMenuFrames[id].w / 2 - pos / 2;
    for (i = 0; i < 256; i++) {
        c = *text;
        if (c == TEXT_END) {
            break;
        }
        switch (c) {
        case TEXT_FONT_PAGE1:
            text++;
            c = *text;
            u = c % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            v = c / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE + FONT_PAGE_V;
            clut = GetClut(MENU_CLUT_X, color + FONT_CLUT_Y);
            width = g_FontWidths[*text + FONT_PAGE1_GLYPHS];
            pos += FONT_LEFT(width);
            width = FONT_ADVANCE(width);
            advance = width;
            break;
        case TEXT_FONT_PAGE2:
            text++;
            c = *text;
            u = c % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            v = c / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            clut = GetClut(MENU_CLUT_X + 16, color + FONT_CLUT_Y);
            width = g_FontWidths[*text + FONT_PAGE2_GLYPHS];
            pos += FONT_LEFT(width);
            width = FONT_ADVANCE(width);
            advance = width;
            break;
        case TEXT_FONT_PAGE3:
            text++;
            c = *text;
            u = c % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            v = c / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE + FONT_PAGE_V;
            clut = GetClut(MENU_CLUT_X + 16, color + FONT_CLUT_Y);
            width = g_FontWidths[*text + FONT_PAGE3_GLYPHS];
            pos += FONT_LEFT(width);
            width = FONT_ADVANCE(width);
            advance = width;
            break;
        case TEXT_COLOR:
            text += 2;
            continue;
        default:
            c = *text;
            u = c % FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            v = c / FONT_GLYPHS_PER_ROW * FONT_GLYPH_SIZE;
            clut = GetClut(MENU_CLUT_X, color + FONT_CLUT_Y);
            width = g_FontWidths[*text];
            pos += FONT_LEFT(width);
            width = FONT_ADVANCE(width);
            advance = width;
            break;
        }
        text++;
        SetSprt((SPRT*)g_BattlePrim);
        SetShadeTex(g_BattlePrim, 1);
        ((SPRT*)g_BattlePrim)->x0 = pos + x;
        ((SPRT*)g_BattlePrim)->y0 = textY + y;
        ((SPRT*)g_BattlePrim)->u0 = u;
        ((SPRT*)g_BattlePrim)->v0 = v;
        ((SPRT*)g_BattlePrim)->w = FONT_GLYPH_SIZE;
        ((SPRT*)g_BattlePrim)->h = FONT_GLYPH_SIZE;
        ((SPRT*)g_BattlePrim)->clut = clut;
        AddPrim(ot, g_BattlePrim);
        g_BattlePrim = (void*)((SPRT*)g_BattlePrim + 1);
        pos += advance;
    }
    setRECT(&g_BattleBannerTexWindows[2], 0, 0, 256, 256);
    SetDrawMode((DR_MODE*)g_BattlePrim, 0, 1, FONT_TPAGE(FONT_TPAGE_X), &g_BattleBannerTexWindows[2]);
    AddPrim(ot, g_BattlePrim);
    g_BattlePrim = (void*)((DR_MODE*)g_BattlePrim + 1);
    g_BattleBannerSpriteCursor.b = g_BattleMenuFrames[id].sprites;
    count = *g_BattleBannerSpriteCursor.h++;
    for (i = 0; i < count; i++) {
        switch (*g_BattleBannerSpriteCursor.b++) {
        case FRAME_SPRITE_8:
            SetSprt8((SPRT_8*)g_BattlePrim);
            SetShadeTex(g_BattlePrim, 1);
            ((SPRT_8*)g_BattlePrim)->clut = GetClut(MENU_CLUT_X, *g_BattleBannerSpriteCursor.b++ + MENU_CLUT_Y);
            ((SPRT_8*)g_BattlePrim)->u0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT_8*)g_BattlePrim)->v0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT_8*)g_BattlePrim)->x0 = *g_BattleBannerSpriteCursor.h++ + x;
            ((SPRT_8*)g_BattlePrim)->y0 = *g_BattleBannerSpriteCursor.h++ + y;
            AddPrim(ot, g_BattlePrim);
            g_BattlePrim = (void*)((SPRT_8*)g_BattlePrim + 1);
            break;
        case FRAME_SPRITE_16:
            SetSprt16((SPRT_16*)g_BattlePrim);
            SetShadeTex(g_BattlePrim, 1);
            ((SPRT_16*)g_BattlePrim)->clut = GetClut(MENU_CLUT_X, *g_BattleBannerSpriteCursor.b++ + MENU_CLUT_Y);
            ((SPRT_16*)g_BattlePrim)->u0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT_16*)g_BattlePrim)->v0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT_16*)g_BattlePrim)->x0 = *g_BattleBannerSpriteCursor.h++ + x;
            ((SPRT_16*)g_BattlePrim)->y0 = *g_BattleBannerSpriteCursor.h++ + y;
            AddPrim(ot, g_BattlePrim);
            g_BattlePrim = (void*)((SPRT_16*)g_BattlePrim + 1);
            break;
        case FRAME_SPRITE_ANY:
            SetSprt((SPRT*)g_BattlePrim);
            SetShadeTex(g_BattlePrim, 1);
            ((SPRT*)g_BattlePrim)->clut = GetClut(MENU_CLUT_X, *g_BattleBannerSpriteCursor.b++ + MENU_CLUT_Y);
            ((SPRT*)g_BattlePrim)->u0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT*)g_BattlePrim)->v0 = *g_BattleBannerSpriteCursor.b++;
            ((SPRT*)g_BattlePrim)->x0 = *g_BattleBannerSpriteCursor.h++ + x;
            ((SPRT*)g_BattlePrim)->y0 = *g_BattleBannerSpriteCursor.h++ + y;
            ((SPRT*)g_BattlePrim)->w = *g_BattleBannerSpriteCursor.h++;
            ((SPRT*)g_BattlePrim)->h = *g_BattleBannerSpriteCursor.h++;
            AddPrim(ot, g_BattlePrim);
            g_BattlePrim = (void*)((SPRT*)g_BattlePrim + 1);
            break;
        }
        setRECT(&g_BattleBannerTexWindows[1], 0, 0, 256, 256);
        SetDrawMode((DR_MODE*)g_BattlePrim, 0, 1, MENU_TPAGE(1), &g_BattleBannerTexWindows[1]);
        AddPrim(ot, g_BattlePrim);
        g_BattlePrim = (void*)((DR_MODE*)g_BattlePrim + 1);
    }
    w = g_BattleMenuFrames[id].w - 5;
    h = g_BattleMenuFrames[id].h - 6;
    if (tinted) {
        SetTile((TILE*)g_BattlePrim);
        SetSemiTrans(g_BattlePrim, 1);
        ((TILE*)g_BattlePrim)->x0 = x + 3;
        ((TILE*)g_BattlePrim)->y0 = y + 3;
        ((TILE*)g_BattlePrim)->w = g_BattleMenuFrames[id].w - 6;
        ((TILE*)g_BattlePrim)->h = g_BattleMenuFrames[id].h - 6;
        ((TILE*)g_BattlePrim)->r0 = 112;
        ((TILE*)g_BattlePrim)->g0 = 0;
        ((TILE*)g_BattlePrim)->b0 = 0;
        AddPrim(ot, g_BattlePrim);
        g_BattlePrim = (void*)((TILE*)g_BattlePrim + 1);
        setRECT(&g_BattleBannerTexWindows[1], 0, 0, 256, 256);
        SetDrawMode((DR_MODE*)g_BattlePrim, 0, 1, MENU_TPAGE(1), &g_BattleBannerTexWindows[1]);
        AddPrim(ot, g_BattlePrim);
        g_BattlePrim = (void*)((DR_MODE*)g_BattlePrim + 1);
    }
    setRECT(&g_BattleBannerTexWindows[1], 0, 0, 256, 256);
    SetDrawMode((DR_MODE*)g_BattlePrim, 0, 1, MENU_TPAGE(1), &g_BattleBannerTexWindows[1]);
    AddPrim(ot, g_BattlePrim);
    g_BattlePrim = (void*)((DR_MODE*)g_BattlePrim + 1);
    SetPolyG4((POLY_G4*)g_BattlePrim);
    SetSemiTrans(g_BattlePrim, 1);
    ((POLY_G4*)g_BattlePrim)->x0 = x + 3;
    ((POLY_G4*)g_BattlePrim)->y0 = y + 3;
    ((POLY_G4*)g_BattlePrim)->x1 = w + x + 3;
    ((POLY_G4*)g_BattlePrim)->y1 = y + 3;
    ((POLY_G4*)g_BattlePrim)->x2 = x + 3;
    ((POLY_G4*)g_BattlePrim)->y2 = h + y + 3;
    ((POLY_G4*)g_BattlePrim)->x3 = w + x + 3;
    ((POLY_G4*)g_BattlePrim)->y3 = h + y + 3;
    ((POLY_G4*)g_BattlePrim)->r0 = g_MenuColors[0];
    ((POLY_G4*)g_BattlePrim)->g0 = g_MenuColors[1];
    ((POLY_G4*)g_BattlePrim)->b0 = g_MenuColors[2];
    ((POLY_G4*)g_BattlePrim)->r1 = g_MenuColors[3];
    ((POLY_G4*)g_BattlePrim)->g1 = g_MenuColors[4];
    ((POLY_G4*)g_BattlePrim)->b1 = g_MenuColors[5];
    ((POLY_G4*)g_BattlePrim)->r2 = g_MenuColors[6];
    ((POLY_G4*)g_BattlePrim)->g2 = g_MenuColors[7];
    ((POLY_G4*)g_BattlePrim)->b2 = g_MenuColors[8];
    ((POLY_G4*)g_BattlePrim)->r3 = g_MenuColors[9];
    ((POLY_G4*)g_BattlePrim)->g3 = g_MenuColors[10];
    ((POLY_G4*)g_BattlePrim)->b3 = g_MenuColors[11];
    AddPrim(ot, g_BattlePrim);
    g_BattlePrim = (void*)((POLY_G4*)g_BattlePrim + 1);
    setRECT(&g_BattleBannerTexWindows[0], 96, 224, 32, 32); // window background tile
    SetDrawMode((DR_MODE*)g_BattlePrim, 0, 1, MENU_TPAGE(0), &g_BattleBannerTexWindows[0]);
    AddPrim(ot, g_BattlePrim);
    g_BattlePrim = (void*)((DR_MODE*)g_BattlePrim + 1);
}

static void BattleMenuLimitReadyNoop(s32 charId) {}

void BattleBannerSetActionName(s16 command, s16 id) {
    g_BattleActionNamePending = 1;
    g_BattleActionNameCommand = command;
    g_BattleActionNameId = id;
}

// -1 takes the message away
void BattleBannerSetMessage(s16 stringId) {
    if (stringId == -1) {
        g_BattleBannerActive = 0;
        return;
    }
    g_BattleBannerActive = 1;
    g_BattleBannerMessageId = stringId;
}

// A message goes before the name of an action. With help switched on in the config, the entry under the
// cursor is explained too, or the target named.
void BattleBannerUpdate(OT_TYPE* ot) {
    u8 buffer[264]; // unused, but the original has room for it on the stack
    ActiveCharacterData* units;
    MagicRecord* magic;
    u8* limitIds;
#ifdef BATTLE_POST_JP
    s32 id;
    s32 i;

    if (Savemap.memory_bank_1[BANK1_MIXED_FLAGS] & BANK1_ENEMY_MARKERS) {
        for (i = START_ENEMY; i < START_ENEMY + 8; i++) {
            if ((g_BattleData.longRangeTargetMask >> i) & 1) {
                BattleDrawEnemyMarker((u8)i);
            }
        }
    }
    if (HostWidescreen() && g_BattleMenuModalWidgetId == WIDGET_STATUS) {
        s16 unit = g_BattleTargetCursorUnit;
        s16 cx;
        s16 cy;
        u8 icon;

        if (g_BattleModels[unit].defaultRotY == 0) {
            cx = g_BattleModelScreenPos[unit].prevX - TARGET_CURSOR_WIDTH;
            icon = 1;
        } else {
            cx = g_BattleModelScreenPos[unit].prevX;
            icon = 0;
        }
        cy = g_BattleModelScreenPos[unit].prevY;
        if (g_BattleMenuLocked != 0 || g_BattleTargetInvalid != 0) {
            cx = 32;
            cy = 134;
            icon = (g_BattleMenuFrameCount & 8) ? 2 : 1;
        }
        if (cx >= -120 && cx < BATTLE_SCREEN_WIDTH + 120 - TARGET_CURSOR_WIDTH && cy >= 8 && cy < BATTLE_VIEW_HEIGHT) {
            SPRT* sprt = (SPRT*)g_BattlePrim;
            DR_MODE* drMode = (DR_MODE*)(sprt + 1);

            setSprt(sprt);
            setSemiTrans(sprt, 1);
            setShadeTex(sprt, 1);
            sprt->x0 = cx;
            sprt->y0 = cy;
            if (icon == 2) {
                sprt->u0 = 40;
                sprt->v0 = 16;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_WHITE);
            } else if (icon == 1) {
                sprt->u0 = 224;
                sprt->v0 = 8;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
            } else {
                sprt->u0 = 200;
                sprt->v0 = 8;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
            }
            sprt->w = TARGET_CURSOR_WIDTH;
            sprt->h = TARGET_CURSOR_HEIGHT;
            addPrim(&g_CurrentDb->otFront[1], sprt);
            SetDrawMode(drMode, 0, 1, MENU_TPAGE(2), NULL);
            addPrim(&g_CurrentDb->otFront[1], drMode);
            g_BattlePrim = (void*)(drMode + 1);
        }
    }
    if (g_BattleBannerActive) {
#else
    s32 id;

    if (HostWidescreen() && g_BattleMenuModalWidgetId == WIDGET_STATUS) {
        s16 unit = g_BattleTargetCursorUnit;
        s16 cx;
        s16 cy;
        u8 icon;

        if (g_BattleModels[unit].defaultRotY == 0) {
            cx = g_BattleModelScreenPos[unit].prevX - TARGET_CURSOR_WIDTH;
            icon = 1;
        } else {
            cx = g_BattleModelScreenPos[unit].prevX;
            icon = 0;
        }
        cy = g_BattleModelScreenPos[unit].prevY;
        if (g_BattleMenuLocked != 0 || g_BattleTargetInvalid != 0) {
            cx = 32;
            cy = 134;
            icon = (g_BattleMenuFrameCount & 8) ? 2 : 1;
        }
        if (cx >= -120 && cx < BATTLE_SCREEN_WIDTH + 120 - TARGET_CURSOR_WIDTH && cy >= 8 && cy < BATTLE_VIEW_HEIGHT) {
            SPRT* sprt = (SPRT*)g_BattlePrim;
            DR_MODE* drMode = (DR_MODE*)(sprt + 1);

            setSprt(sprt);
            setSemiTrans(sprt, 1);
            setShadeTex(sprt, 1);
            sprt->x0 = cx;
            sprt->y0 = cy;
            if (icon == 2) {
                sprt->u0 = 40;
                sprt->v0 = 16;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_WHITE);
            } else if (icon == 1) {
                sprt->u0 = 224;
                sprt->v0 = 8;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
            } else {
                sprt->u0 = 200;
                sprt->v0 = 8;
                sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
            }
            sprt->w = TARGET_CURSOR_WIDTH;
            sprt->h = TARGET_CURSOR_HEIGHT;
            addPrim(&g_CurrentDb->otFront[1], sprt);
            SetDrawMode(drMode, 0, 1, MENU_TPAGE(2), NULL);
            addPrim(&g_CurrentDb->otFront[1], drMode);
            g_BattlePrim = (void*)(drMode + 1);
        }
    }
    if (g_BattleBannerActive) {
#endif
        g_BattleBannerText = SysKernGetString(STRING_BATTLE_MESSAGE, g_BattleBannerMessageId, KERNEL_NAME);
        BattleBannerDraw(ot, WIDGET_BANNER, 0, 0, 0);
    } else if (g_BattleActionNamePending) {
        BattleBannerDraw(ot, WIDGET_ACTION_NAME, g_BattleActionNameCommand, g_BattleActionNameId, 0);
        g_BattleActionNamePending = 0;
    }
    if (Savemap.config & CONFIG_BATTLE_HELP) {
        g_BattleBannerText = g_BattleEmptyText;
        switch (g_BattleMenuModalWidgetId) {
        case WIDGET_COMMAND:
            if (g_BattleWidgetState[WIDGET_COMMAND] == WIDGET_STATE_OPEN) {
                units = g_ActiveCharacters;
                id = units[g_BattleMenuPartySlot]
                         .commandMenu[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND].column * 4 +
                                      g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND].row]
                         .id;
                g_BattleBannerText = SysKernGetString(STRING_COMMAND, id, KERNEL_DESCRIPTION);
            }
            break;
        case WIDGET_CHANGE:
            if (g_BattleWidgetState[WIDGET_CHANGE] == WIDGET_STATE_OPEN) {
                g_BattleBannerText = SysKernGetString(STRING_COMMAND, CMD_CHANGE, KERNEL_DESCRIPTION);
            }
            break;
        case WIDGET_DEFEND:
            if (g_BattleWidgetState[WIDGET_DEFEND] == WIDGET_STATE_OPEN) {
                g_BattleBannerText = SysKernGetString(STRING_COMMAND, CMD_DEFEND, KERNEL_DESCRIPTION);
            }
            break;
        case WIDGET_ITEM:
            if (g_BattleWidgetState[WIDGET_ITEM] == WIDGET_STATE_OPEN) {
#ifdef TRANSLATED
                id = g_BattleItemList[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].row +
                                      g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].rowOffset]
                         .id;
#else
                id = g_BattleItemList[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].rowOffset * 2 +
                                      (g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].row * 2 +
                                       g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM].column)]
                         .id;
#endif
                if (id != ITEM_NONE) {
                    g_BattleBannerText = SysKernGetString(STRING_ITEM, id, KERNEL_DESCRIPTION);
                }
            }
            break;
        case WIDGET_MAGIC:
            if (g_BattleWidgetState[WIDGET_MAGIC] == WIDGET_STATE_OPEN) {
                magic = g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic;
                id = magic[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].rowOffset * 3 +
                           (g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].row * 3 +
                            g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].column)]
                         .id;
                if (id != MAGIC_NONE) {
                    g_BattleBannerText = SysKernGetString(STRING_MAGIC, id, KERNEL_DESCRIPTION);
                }
            }
            break;
        case WIDGET_SUMMON:
            if (g_BattleWidgetState[WIDGET_SUMMON] == WIDGET_STATE_OPEN) {
                magic = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[SUMMON_START];
#ifdef TRANSLATED
                id = magic[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].column +
                           g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].row +
                           g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].rowOffset]
                         .id;
#else
                id = magic[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].rowOffset * 2 +
                           (g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].row * 2 +
                            g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].column)]
                         .id;
#endif
                if (id != MAGIC_NONE) {
                    g_BattleBannerText = SysKernGetString(STRING_SUMMON, id, KERNEL_DESCRIPTION);
                }
            }
            break;
        case WIDGET_ENEMY_SKILL:
            if (g_BattleWidgetState[WIDGET_ENEMY_SKILL] == WIDGET_STATE_OPEN) {
                magic = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[ENEMY_SKILL_START];
                id = magic[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].rowOffset * 2 +
                           (g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].row * 2 +
                            g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].column)]
                         .id;
                if (id != MAGIC_NONE) {
                    g_BattleBannerText = SysKernGetString(STRING_ENEMY_SKILL, id, KERNEL_DESCRIPTION);
                }
            }
            break;
        case WIDGET_LIMIT:
            if (g_BattleWidgetState[WIDGET_LIMIT] == WIDGET_STATE_OPEN) {
                limitIds = g_ActiveCharacters[g_BattleMenuLimitSlot].limits.limitId;
                id = limitIds[g_BattleMenuTables[g_BattleMenuLimitSlot][BATTLE_TABLE_LIMIT].row];
                g_BattleBannerText = SysKernGetString(STRING_LIMIT, id, KERNEL_DESCRIPTION);
            }
            break;
        case WIDGET_COIN:
            if (g_BattleWidgetState[WIDGET_COIN] == WIDGET_STATE_OPEN) {
                units = g_ActiveCharacters;
                id = units[g_BattleMenuPartySlot]
                         .commandMenu[g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND].column * 4 +
                                      g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND].row]
                         .id;
                g_BattleBannerText = SysKernGetString(STRING_COMMAND, id, KERNEL_DESCRIPTION);
            }
            break;
        case WIDGET_STATUS:
            if (!g_BattleTargetInvalid && !g_BattleMenuLocked) {
                if (g_BattleTargetMode & TARGET_MODE_ALL) {
                    if (g_BattleTargetCursorUnit >= NUM_PARTY) {
                        g_BattleBannerText =
                            SysKernGetString(STRING_BATTLE_MESSAGE, BATTLE_TEXT_ALL_ENEMIES, KERNEL_NAME);
                    } else {
                        g_BattleBannerText =
                            SysKernGetString(STRING_BATTLE_MESSAGE, BATTLE_TEXT_ALL_ALLIES, KERNEL_NAME);
                    }
                } else if (g_BattleTargetCursorUnit >= NUM_PARTY) {
                    g_BattleBannerText =
                        SysKernGetString(STRING_ENEMY, g_BattleTargetCursorUnit - START_ENEMY, KERNEL_NAME);
                } else {
                    g_BattleBannerText =
                        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_BattleTargetCursorUnit]]].name;
                }
            }
            break;
        }
        BattleBannerDraw(ot, WIDGET_HELP, 0, 0, 0);
    }
}

static void BattleMenuDrawWidgetContents(OT_TYPE* ot, s16 id) {
    s32 color;
    s32 setupType;

    SysMenuSetOtag(ot);
    switch (id) {
    case WIDGET_STATUS:
        BattleMenuDrawStatus();
        break;
    case WIDGET_COMMAND:
        BattleMenuDrawCommands(g_BattleMenuTables[g_BattleMenuPartySlot]);
        break;
    case WIDGET_ITEM:
        BattleMenuDrawItems();
        break;
    case WIDGET_MAGIC:
        BattleMenuDrawMagic();
        break;
    case WIDGET_ENEMY_SKILL:
        BattleMenuDrawEnemySkills();
        break;
    case WIDGET_SUMMON:
        BattleMenuDrawSummons();
        break;
    case WIDGET_CHANGE:
        // grey in the setups without a change of rows: side attack, pincer, front row only
        color = TEXT_WHITE;
        setupType = g_BattleData.activeEncounter.setup.type;
        if (setupType < NUM_SETUP) {
            color = setupType <= SETUP_BACK_ATTACK ? TEXT_WHITE : TEXT_GREY;
        }
#ifdef JAPANESE
        SysMenuDraw8widthFont(8, 9, SysKernGetString(STRING_COMMAND, CMD_CHANGE, KERNEL_NAME), color);
#else
        SysMenuDrawString(8, 7, SysKernGetString(STRING_COMMAND, CMD_CHANGE, KERNEL_NAME), color);
#endif
        break;
    case WIDGET_DEFEND:
#ifdef JAPANESE
        SysMenuDraw8widthFont(9, 9, SysKernGetString(STRING_COMMAND, CMD_DEFEND, KERNEL_NAME), TEXT_WHITE);
#else
        SysMenuDrawString(9, 7, SysKernGetString(STRING_COMMAND, CMD_DEFEND, KERNEL_NAME), TEXT_WHITE);
#endif
        break;
    case WIDGET_LIMIT:
        BattleMenuDrawLimits();
        break;
    case WIDGET_COIN:
        BattleMenuDrawCoin();
        break;
    case WIDGET_TARGET_STATUS:
        BattleMenuDrawTargetStatus();
        break;
    case WIDGET_MANIPULATE:
        BattleMenuDrawManipulate();
        break;
    case WIDGET_CAIT_SITH_SLOTS:
        BattleMenuDrawCaitSithSlots();
        break;
    case WIDGET_TIFA_SLOTS:
        BattleMenuDrawTifaSlots();
        break;
    case WIDGET_HANDICAP:
        BattleMenuDrawHandicap();
        break;
    case WIDGET_OTHER_PARTY_PROMPT:
        BattleMenuDrawOtherPartyPrompt();
        break;
    }
}

// Clips to the part of the widget that is open. Under a list only the title line of the status window is
// left, unless Square is held to look at it.
static void BattleMenuSetWidgetClip(OT_TYPE* ot, s16 id) {
    s32 offsetY;
    s32 y;

    SetDefDrawEnv(&g_BattleWidgetDrawEnv, g_BattleMenuFrames[id].x, g_BattleMenuFrames[id].y + BATTLE_MENU_Y(g_DbIndex),
                  g_BattleMenuFrames[id].w, g_BattleMenuFrames[id].h);
    g_BattleWidgetDrawEnv.isbg = 0;
    g_BattleWidgetDrawEnv.dfe = 1;
    g_BattleWidgetDrawEnv.clip.x = g_BattleMenuFrames[id].offsetX + g_BattleMenuFrames[id].x;
    offsetY = g_BattleMenuFrames[id].offsetY;
    y = g_BattleMenuFrames[id].y;
    g_BattleWidgetDrawEnv.clip.y = g_DbIndex == 0 ? y + offsetY + BATTLE_MENU_Y(0) : offsetY + y + BATTLE_MENU_Y(1);
    g_BattleWidgetDrawEnv.clip.w = g_BattleMenuFrames[id].curW;
    if (id != WIDGET_STATUS || (g_Pad0Keys & PAD_SQUARE)) {
        g_BattleWidgetDrawEnv.clip.h = g_BattleMenuFrames[id].curH;
    } else if (g_BattleWidgetState[WIDGET_ITEM] == WIDGET_STATE_OPEN ||
               g_BattleWidgetState[WIDGET_MAGIC] == WIDGET_STATE_OPEN ||
               g_BattleWidgetState[WIDGET_SUMMON] == WIDGET_STATE_OPEN ||
               g_BattleWidgetState[WIDGET_ENEMY_SKILL] == WIDGET_STATE_OPEN) {
        g_BattleWidgetDrawEnv.clip.h = 10;
    } else {
        g_BattleWidgetDrawEnv.clip.h = g_BattleMenuFrames[WIDGET_STATUS].curH;
    }
    g_BattleWidgetDrawEnv.tpage = MENU_TPAGE(2);
    SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}

static void BattleMenuDrawFrameWindows(OT_TYPE* ot, s16 id) {
    MenuRect window;
    RECT texWindow;
    s16 i;

    SysMenuSetOtag(ot);
    setRECT(&texWindow, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &texWindow);
    for (i = 0; i < g_BattleMenuFrames[id].boxCount; i++) {
        s16 x = g_BattleMenuFrames[id].boxes[i].left;
        s16 y = g_BattleMenuFrames[id].boxes[i].top;
        s16 w = g_BattleMenuFrames[id].boxes[i].right - x;
        s16 h = g_BattleMenuFrames[id].boxes[i].bottom - y;

        SysMenuSetWindowRect(&window, x, y, w, h);
        SysMenuDrawWindow(&window);
    }
}

#ifndef TRANSLATED
// unused
static void BattleMenuDrawFrameSprites(OT_TYPE* ot, s16 id) {
    s16 count;
    s16 i;

    g_BattleFrameSpriteCursor.b = g_BattleMenuFrames[id].sprites;
    count = *g_BattleFrameSpriteCursor.h++;
    for (i = 0; i < count; i++) {
        switch (*g_BattleFrameSpriteCursor.b++) {
        case FRAME_SPRITE_8:
            setSprt8(g_PolyPtr.sprt8);
            SetShadeTex(g_PolyPtr.sprt8, 1);
            g_PolyPtr.sprt8->clut = GetClut(MENU_CLUT_X, *g_BattleFrameSpriteCursor.b++ + MENU_CLUT_Y);
            g_PolyPtr.sprt8->u0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt8->v0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt8->x0 = *g_BattleFrameSpriteCursor.h++;
            g_PolyPtr.sprt8->y0 = *g_BattleFrameSpriteCursor.h++;
            AddPrim(ot, g_PolyPtr.sprt8);
            g_PolyPtr.sprt8++;
            break;
        case FRAME_SPRITE_16:
            setSprt16(g_PolyPtr.sprt8);
            SetShadeTex(g_PolyPtr.sprt8, 1);
            g_PolyPtr.sprt8->clut = GetClut(MENU_CLUT_X, *g_BattleFrameSpriteCursor.b++ + MENU_CLUT_Y);
            g_PolyPtr.sprt8->u0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt8->v0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt8->x0 = *g_BattleFrameSpriteCursor.h++;
            g_PolyPtr.sprt8->y0 = *g_BattleFrameSpriteCursor.h++;
            AddPrim(ot, g_PolyPtr.sprt8);
            g_PolyPtr.sprt8++;
            break;
        case FRAME_SPRITE_ANY:
            setSprt(g_PolyPtr.sprt);
            SetShadeTex(g_PolyPtr.sprt, 1);
            g_PolyPtr.sprt->clut = GetClut(MENU_CLUT_X, *g_BattleFrameSpriteCursor.b++ + MENU_CLUT_Y);
            g_PolyPtr.sprt->u0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt->v0 = *g_BattleFrameSpriteCursor.b++;
            g_PolyPtr.sprt->x0 = *g_BattleFrameSpriteCursor.h++;
            g_PolyPtr.sprt->y0 = *g_BattleFrameSpriteCursor.h++;
            g_PolyPtr.sprt->w = *g_BattleFrameSpriteCursor.h++;
            g_PolyPtr.sprt->h = *g_BattleFrameSpriteCursor.h++;
            AddPrim(ot, g_PolyPtr.sprt);
            g_PolyPtr.sprt++;
            break;
        }
    }
}
#endif

static void BattleMenuQueueWidget(OT_TYPE* ot, s16 id) {
    BattleMenuSetWidgetClip(&ot[g_BattleWidgetLayer * 5], id);
    BattleMenuDrawFrameWindows(&ot[g_BattleWidgetLayer * 5 + 2], id);
    BattleMenuDrawWidgetContents(&ot[g_BattleWidgetLayer * 5 + 4], id);
    g_BattleWidgetLayer++;
}

#ifdef BATTLE_POST_JP
// The battle stops behind a blinking "PAUSE" in a window of its own.
void BattleDrawPauseOverlay(OT_TYPE* ot) {
    MenuRect window;
    s32 width;
    s32 half;

    SysMenuSetOtag(ot);
    SetDefDrawEnv(&g_BattleWidgetDrawEnv, 0, BATTLE_MENU_Y(g_DbIndex), BATTLE_SCREEN_WIDTH, BATTLE_MENU_HEIGHT);
    g_BattleWidgetDrawEnv.isbg = 0;
    g_BattleWidgetDrawEnv.dfe = 1;
    SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
    width = SysGetSingleStringWidth(g_BattlePauseText);
    half = width / 2;
    SysMenuDrawString(162 - half, 89, g_BattlePauseText, (g_BattleMenuFrameCount & 0x20) ? TEXT_WHITE : TEXT_GREY);
    SysMenuSetWindowRect(&window, 156 - half, 83, width + 10, 24);
    SysMenuDrawWindow(&window);
    SetDefDrawEnv(&g_BattleWidgetDrawEnv, 0, g_DbIndex == 0 ? 240 : 0, BATTLE_SCREEN_WIDTH, BATTLE_VIEW_HEIGHT);
    g_BattleWidgetDrawEnv.isbg = 0;
    g_BattleWidgetDrawEnv.dfe = 1;
    SetDrawEnv(g_PolyPtr.dr_env, &g_BattleWidgetDrawEnv);
    AddPrim(ot, g_PolyPtr.dr_env);
    g_PolyPtr.dr_env++;
}
#endif

void BattleMenuDrawActiveWidgets(OT_TYPE* ot) {
    s16 i;
#ifdef BATTLE_POST_JP

    if (g_SavemapBusy) {
        BattleDrawPauseOverlay(ot);
    }
#endif
    if (g_BattleWidgetState[WIDGET_COMMAND] != WIDGET_STATE_CLOSED &&
        Savemap.partyID[g_BattleMenuPartySlot] == CHAR_EMPTY) {
        for (i = 1; i < NUM_WIDGETS; i++) {
            if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                BattleMenuWidgetClose(i);
            }
        }
    }
    g_BattleWidgetLayer = 0;
    for (i = 0; i < NUM_WIDGETS; i++) {
        if (i == WIDGET_STATUS || (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED && !(g_Pad0Keys & PAD_SQUARE))) {
            if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                BattleMenuQueueWidget(ot, i);
            }
        }
    }
    BattleMenuDrawFadeAndCursor(ot);
}

// Closes the menu and queues the action that has been put together.
// It returns nothing, but as a void function it compiles to other code.
static s32 BattleMenuConfirmAction(void) {
    s32 unit = g_BattleMenuPartySlot;

    BattlePlayMenuSound(MENU_SOUND_CURSOR);
    g_BattleMenuInputLocked = 1;
    g_BattleMenuModalWidgetId = WIDGET_NONE;
    if (g_BattleWidgetState[WIDGET_MANIPULATE] == WIDGET_STATE_OPEN) {
        unit = g_BattleManipulatedEnemy + START_ENEMY;
        BattleMenuWidgetClose(WIDGET_MANIPULATE);
    }
    if (g_BattleWidgetState[WIDGET_MAGIC] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_MAGIC);
    }
    if (g_BattleWidgetState[WIDGET_ITEM] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_ITEM);
    }
    if (g_BattleWidgetState[WIDGET_SUMMON] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_SUMMON);
    }
    if (g_BattleWidgetState[WIDGET_ENEMY_SKILL] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_ENEMY_SKILL);
        // never true: the line above has changed the state
        if (g_BattleWidgetState[WIDGET_ENEMY_SKILL] == WIDGET_STATE_OPEN) {
            BattleMenuWidgetClose(WIDGET_ENEMY_SKILL);
        }
    }
    if (g_BattleWidgetState[WIDGET_COMMAND] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_COMMAND);
    }
    if (g_BattleWidgetState[WIDGET_COIN] == WIDGET_STATE_OPEN) {
        BattleMenuWidgetClose(WIDGET_COIN);
    }
    switch (g_BattleTargetMode) {
    case TARGET_MODE_ANY:
    case TARGET_MODE_PARTY:
    case TARGET_MODE_ENEMY:
        BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId, 1 << g_BattleTargetUnit);
        break;
    case TARGET_MODE_ALL:
        BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId, g_BattleTargetMask);
        break;
    case TARGET_MODE_ALL_PARTY:
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
        case SETUP_SIDE_ATTACK_4:
            BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId,
                                     (g_BattleData.unitZoneMask[g_BattleTargetZone] & ALLY_TEAM_MASK) &
                                         g_BattleTargetMask);
            break;
        default:
            BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId,
                                     g_BattleTargetMask & ALLY_TEAM_MASK);
            break;
        }
        break;
    case TARGET_MODE_ALL_ENEMIES:
        if (g_BattleData.activeEncounter.setup.type == SETUP_PINCER) {
            BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId,
                                     (g_BattleTargetMask & ~ALLY_TEAM_MASK) &
                                         g_BattleData.unitZoneMask[g_BattleTargetZone]);
        } else {
            BattleQueuePendingAction(unit, g_BattleMenuCommandId, g_BattleMenuActionId,
                                     g_BattleTargetMask & ~ALLY_TEAM_MASK);
        }
        break;
    }
    return 0;
}

// Second pick of a W command: queues the first action, then this one.
static void BattleMenuCommitWCommandPair(void) {
    u8 firstMode = g_WCommandFirstTargetMode;
    u16 firstActionId = g_WCommandFirstActionId;
    u16 firstListIndex = g_WCommandFirstListIndex;
    u16 firstMask = g_WCommandFirstTargetMask;
    u8 firstUnit = g_WCommandFirstTargetUnit;
    u8 firstZone = g_WCommandFirstTargetZone;
    u16 actionId = g_BattleMenuActionId;
    u16 listIndex = g_BattleMenuListIndex;
    u8 mode = g_BattleTargetMode;
    u16 mask = g_BattleTargetMask;
    u8 unit = g_BattleTargetUnit;
    u8 zone = g_BattleTargetZone;

    g_BattleTargetMode = firstMode;
    g_BattleTargetMask = firstMask;
    g_BattleTargetUnit = firstUnit;
    g_BattleMenuActionId = firstActionId;
    g_BattleMenuListIndex = firstListIndex;
    g_BattleTargetZone = firstZone;
    BattleMenuConfirmAction();
    g_BattleTargetMode = mode;
    g_BattleTargetMask = mask;
    g_BattleTargetUnit = unit;
    g_BattleMenuActionId = actionId;
    g_BattleMenuListIndex = listIndex;
    g_BattleTargetZone = zone;
    BattleMenuConfirmAction();
}

// Widget callbacks. The three dispatch tables use the same widget ID for init, update and close.
void BattleMenuManipulateInit(void) {
    MenuTable* table = &g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE];

    g_WCommandStep = W_COMMAND_INACTIVE;
    table->column = 0;
    table->row = 0;
    table->colOffset = 0;
    table->rowOffset = 0;
    table->numColumns = 1;
    table->numTotalColumns = 1;
    table->numRowsPerPage = 3;
    table->numTotalRows = 3;
    table->wrapModeX = WRAP_NONE;
    table->wrapModeY = WRAP_SAME;
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
#ifndef RETAIL_JP
    g_BattleMenuCursorAction = CURSOR_ACTION_TARGET;
#endif
    g_BattleTargetMaskType = TARGET_MASK_ALL;
    g_BattleMenuOpenSoundPlayed = 0;
}

void BattleMenuManipulateUpdate(void) {
    BattleManipulateAttack* attacks;
    s32 index;

    if (!g_BattleMenuOpenSoundPlayed) {
        BattlePlayMenuSound(MENU_SOUND_OPEN);
        g_BattleMenuOpenSoundPlayed = 1;
    }
    attacks = g_BattleManipulateAttacks[g_BattleManipulatedEnemy];
    if (g_BattleMenuModalWidgetId == WIDGET_MANIPULATE && !g_BattleMenuInputLocked) {
        SysMenuHandleButtons(&g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE]);
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            g_BattleMenuInputLocked = 1;
            index = g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE].row +
                    g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE].rowOffset;
            if (!(attacks[index].menuOptionFlags & MENU_OPTION_DISABLED)) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuCommandId = CMD_ENEMY_ATTACK;
                g_BattleMenuActionId = attacks[index].attackIndex;
                g_BattleTargetMask = g_BattleData.longRangeTargetMask;
                if (attacks[index].initialCursorAction == CURSOR_ACTION_TARGET) {
                    g_BattleTargetReturnWidget = WIDGET_MANIPULATE;
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleMenuTargetFlags = attacks[index].targetFlags;
                    BattleMenuInitTarget();
                }
            } else {
                BattlePlayMenuSound(MENU_SOUND_BAD);
            }
        }
    }
}

void BattleMenuManipulateClose(void) {}

void BattleMenuNullInit(void) {}

void BattleMenuNullClose(void) {}

void BattleMenuNullUpdate(void) {}

void BattleMenuTargetStatusInit(void) {}

void BattleMenuTargetStatusUpdate(void) {}

void BattleMenuTargetStatusClose(void) {}

void BattleMenuStatusInit(void) {}

// The status window is always open, so this also runs the menu: it opens the command window of the unit
// whose turn it is and closes everything when the turn is over.
void BattleMenuStatusUpdate(void) {
    s16 changed;
    s16 i;
    u8 unit;
    s32 active;

    if (g_BattleData.limitReadyMask != g_BattlePrevLimitReadyMask) {
        changed = g_BattleData.limitReadyMask ^ g_BattlePrevLimitReadyMask;
        changed &= g_BattleData.limitReadyMask;
        if (changed) {
            BattlePlayMenuSound(MENU_SOUND_OPEN);
        }
        for (i = 0; i < NUM_PARTY; i++) {
            if ((changed >> i) & 1) {
                BattleMenuLimitReadyNoop(Savemap.partyID[i]);
            }
        }
    }
    g_BattlePrevLimitReadyMask = g_BattleData.limitReadyMask;
#ifdef TRANSLATED
    if (g_Pad0KeysRepeat & PAD_R2) {
        Savemap.memory_bank_1[BANK1_MIXED_FLAGS] ^= BANK1_ENEMY_MARKERS;
    }
#endif
    if (g_Pad0KeysRepeat & PAD_SELECT) {
        Savemap.config ^= CONFIG_BATTLE_HELP;
    }
#ifdef RETAIL_JP_INT
    if (g_Pad0KeysRepeat & PAD_R2) {
        Savemap.memory_bank_1[BANK1_MIXED_FLAGS] ^= BANK1_ENEMY_MARKERS;
    }
#endif
    BattleMenuUpdateHpMpBars();
    if (g_BattleWidgetState[WIDGET_HANDICAP] == WIDGET_STATE_CLOSED) {
        unit = BattleTurnOrderGetFirst();
        active = unit;
        if (active != 0xFF && g_BattleWidgetState[WIDGET_COMMAND] == WIDGET_STATE_CLOSED &&
            g_BattleWidgetState[WIDGET_MANIPULATE] == WIDGET_STATE_CLOSED) {
            if (active >= START_ENEMY) {
                g_BattleManipulatedEnemy = unit - START_ENEMY;
                g_BattleMenuModalWidgetId = WIDGET_MANIPULATE;
                BattleMenuWidgetOpen(-1, -1, WIDGET_MANIPULATE);
            } else {
                g_BattleMenuPartySlot = unit;
                g_BattleMenuModalWidgetId = WIDGET_COMMAND;
                BattleMenuWidgetOpen(-1, -1, WIDGET_COMMAND);
            }
        }
        if (g_BattleWidgetState[WIDGET_COMMAND] != WIDGET_STATE_CLOSED &&
            (unit == 0xFF || unit != g_BattleMenuPartySlot)) {
            for (i = 1; i < NUM_WIDGETS; i++) {
                if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                    BattleMenuWidgetClose(i);
#ifdef BATTLE_POST_JP
                    if (i == WIDGET_CAIT_SITH_SLOTS || i == WIDGET_TIFA_SLOTS) {
                        BattlePlaySoundSlot3(SOUND_REEL_STOP);
                    }
#endif
                }
            }
            g_BattleMenuModalWidgetId = WIDGET_NONE;
        }
        if (g_BattleWidgetState[WIDGET_MANIPULATE] != WIDGET_STATE_CLOSED &&
            (unit == 0xFF || unit != g_BattleManipulatedEnemy + START_ENEMY)) {
            for (i = 1; i < NUM_WIDGETS; i++) {
                if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                    BattleMenuWidgetClose(i);
                }
            }
            g_BattleMenuModalWidgetId = WIDGET_NONE;
        }
    }
}

void BattleMenuStatusClose(void) {}

void BattleMenuCoinInit(void) {
    g_BattleCoinAmount = Savemap.gil;
    if (g_BattleCoinAmount > COIN_MAX) {
        g_BattleCoinAmount = COIN_MAX;
    }
}

void BattleMenuCoinUpdate(void) {
    if (g_BattleMenuModalWidgetId == WIDGET_COIN && !g_BattleMenuInputLocked) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            g_BattleMenuModalWidgetId = WIDGET_STATUS;
            g_BattleMenuInputLocked = 1;
            g_BattleTargetReturnWidget = WIDGET_COIN;
            g_BattleMenuTargetFlags =
                TARGET_ENABLE_SELECTION | TARGET_START_ENEMY_ROW | TARGET_MULTIPLE_DEFAULT | TARGET_ONE_ROW_ONLY;
            g_BattleMenuActionId = g_BattleCoinAmount / 10;
            BattleMenuInitTarget();
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_COIN);
            BattlePlayMenuSound(MENU_SOUND_BACK);
        } else {
            if (g_Pad0KeysRepeat & PAD_RIGHT) {
                g_BattleCoinAmount += 1000;
            } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                g_BattleCoinAmount -= 1000;
            } else if (g_Pad0KeysRepeat & PAD_UP) {
                g_BattleCoinAmount += 10000;
            } else if (g_Pad0KeysRepeat & PAD_DOWN) {
                g_BattleCoinAmount -= 10000;
            }
            if ((s32)g_BattleCoinAmount < 0) {
                g_BattleCoinAmount = 0;
            }
            if (g_BattleCoinAmount > COIN_MAX) {
                g_BattleCoinAmount = COIN_MAX;
            }
            if (g_BattleCoinAmount > Savemap.gil) {
                g_BattleCoinAmount = Savemap.gil;
            }
        }
    }
}

void BattleMenuCoinClose(void) {}

// Command selection. Each list refines the command into the action sent to the battle queue.
void BattleMenuCommandInit(void) {
    MenuTable* table;
    s16 columns;

    g_BattleMenuOpenSoundPlayed = 0;
    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_COMMAND);
    columns = g_ActiveCharacters[g_BattleMenuPartySlot].commandColumns;
    g_BattleMenuFrames[WIDGET_COMMAND].w = g_BattleCommandWindowWidths[columns - 1];
    g_BattleMenuFrames[WIDGET_COMMAND].boxes[0].right = g_BattleCommandWindowWidths[columns - 1];
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND];
    if (!g_BattleCursorMemory) {
        table->column = 0;
        table->row = 0;
        table->colOffset = 0;
        table->rowOffset = 0;
    }
    table->numRowsPerPage = 4;
    table->numTotalRows = 4;
    table->numColumns = columns;
    table->numTotalColumns = columns;
    table->wrapModeX = WRAP_NONE;
    table->wrapModeY = WRAP_SAME;
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
}

// Left of the first column is Change, right of the last one is Defend.
void BattleMenuCommandUpdate(void) {
    MenuTable* table;
    ActiveCharCommandMenu* commands;
    s16 oldColumn;
    s16 oldRow;
    s16 columnStep;
    s16 rowStep;
    s32 i;
    u8 charId;

    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_COMMAND);
    if (!g_BattleMenuOpenSoundPlayed) {
        BattlePlayMenuSound(MENU_SOUND_OPEN);
        g_BattleMenuOpenSoundPlayed = 1;
    }
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_COMMAND];
    commands = g_ActiveCharacters[g_BattleMenuPartySlot].commandMenu;
    if (g_BattleMenuModalWidgetId == WIDGET_COMMAND && !g_BattleMenuInputLocked) {
        oldColumn = table->column;
        oldRow = table->row;
        SysMenuHandleButtons(table);
        columnStep = table->column - oldColumn;
        rowStep = table->row - oldRow;
        // step over empty places. BUG: left of an empty one in the first column the column gets negative
        for (i = 0; i < 20; i++) {
            if (commands[table->column * 4 + table->row].id != CMD_NONE) {
                break;
            }
            table->row += rowStep;
            table->column += columnStep;
            table->row &= 3;
            table->column %= g_ActiveCharacters[g_BattleMenuPartySlot].commandColumns;
        }
        if (table->column == oldColumn && (g_Pad0KeysRepeat & PAD_LEFT)) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            g_BattleMenuCommandId = CMD_CHANGE;
            g_BattleMenuModalWidgetId = WIDGET_CHANGE;
            BattleMenuWidgetOpen(g_BattleMenuFrames[WIDGET_COMMAND].x - 48, (table->row * 12) | 3, WIDGET_CHANGE);
            g_BattleMenuInputLocked = 1;
        } else if (table->column == oldColumn && (g_Pad0KeysRepeat & PAD_RIGHT)) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            g_BattleMenuCommandId = CMD_DEFEND;
            g_BattleMenuModalWidgetId = WIDGET_DEFEND;
#ifdef JAPANESE
            BattleMenuWidgetOpen(g_BattleMenuFrames[WIDGET_COMMAND].x + g_BattleMenuFrames[WIDGET_COMMAND].w,
                                 (table->row * 12) | 3, WIDGET_DEFEND);
#else
            BattleMenuWidgetOpen(g_BattleMenuFrames[WIDGET_COMMAND].x + g_BattleMenuFrames[WIDGET_COMMAND].w - 8,
                                 (table->row * 12) | 3, WIDGET_DEFEND);
#endif
            g_BattleMenuInputLocked = 1;
        } else if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            g_BattleTargetMaskType = TARGET_MASK_ALL;
            g_BattleMenuInputLocked = 1;
            if (!(commands[table->column * 4 + table->row].menuOptionFlags & MENU_OPTION_DISABLED)) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuCursorAction = commands[table->column * 4 + table->row].initialCursorAction;
                g_BattleMenuCommandId = commands[table->column * 4 + table->row].id;
                g_BattleTargetMask = g_BattleData.longRangeTargetMask;
                g_WCommandStep = W_COMMAND_INACTIVE;
                switch (g_BattleMenuCursorAction) {
                case CURSOR_ACTION_TARGET:
                    g_BattleTargetMaskType = TARGET_MASK_ALL;
                    g_BattleTargetReturnWidget = WIDGET_COMMAND;
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleMenuTargetFlags = commands[table->column * 4 + table->row].targetFlags;
                    BattleMenuInitTarget();
                    break;
                case CURSOR_ACTION_TARGET_IN_REACH:
                    g_BattleTargetMaskType = TARGET_MASK_IN_REACH;
                    g_BattleTargetReturnWidget = WIDGET_COMMAND;
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleMenuTargetFlags = commands[table->column * 4 + table->row].targetFlags;
                    BattleMenuInitTarget();
                    break;
                case CURSOR_ACTION_W_MAGIC:
                    g_WCommandStep = W_COMMAND_FIRST_PICK;
                case CURSOR_ACTION_MAGIC:
                    g_BattleMenuModalWidgetId = WIDGET_MAGIC;
                    BattleMenuWidgetOpen(-1, -1, WIDGET_MAGIC);
                    break;
                case CURSOR_ACTION_W_ITEM:
                    g_WCommandStep = W_COMMAND_FIRST_PICK;
                    goto item; // a copy of the item case or a fall through compiles to other code
                case CURSOR_ACTION_W_SUMMON:
                    g_WCommandStep = W_COMMAND_FIRST_PICK;
                case CURSOR_ACTION_SUMMON:
                    g_BattleMenuModalWidgetId = WIDGET_SUMMON;
                    g_BattleMenuInputLocked = 1;
                    BattleMenuWidgetOpen(-1, -1, WIDGET_SUMMON);
                    break;
                case CURSOR_ACTION_ENEMY_SKILL:
                    g_BattleMenuModalWidgetId = WIDGET_ENEMY_SKILL;
                    g_BattleMenuInputLocked = 1;
                    BattleMenuWidgetOpen(-1, -1, WIDGET_ENEMY_SKILL);
                    break;
                case CURSOR_ACTION_COIN:
                    // Coin and Throw share the place and take turns
                    if (g_BattleMenuFrameCount & 0x40) {
                        g_BattleMenuModalWidgetId = WIDGET_COIN;
                        g_BattleMenuInputLocked = 1;
                        BattleMenuWidgetOpen(-1, -1, WIDGET_COIN);
                    } else {
                        g_BattleMenuModalWidgetId = WIDGET_ITEM;
                        g_BattleMenuInputLocked = 1;
                        g_BattleMenuCursorAction = CURSOR_ACTION_THROW;
                        g_BattleMenuCommandId = CMD_THROW;
                        BattleMenuWidgetOpen(-1, -1, WIDGET_ITEM);
                    }
                    break;
                case CURSOR_ACTION_ITEM:
                case CURSOR_ACTION_THROW:
                item:
                    g_BattleMenuModalWidgetId = WIDGET_ITEM;
                    BattleMenuWidgetOpen(-1, -1, WIDGET_ITEM);
                    break;
                case CURSOR_ACTION_LIMIT:
                    g_BattleMenuInputLocked = 1;
                    g_BattleMenuLimitSlot = g_BattleMenuPartySlot;
                    charId = Savemap.partyID[g_BattleMenuLimitSlot];
                    if (charId == CHAR_TIFA) {
                        g_BattleMenuModalWidgetId = WIDGET_TIFA_SLOTS;
                        BattleMenuWidgetOpen(-1, -1, WIDGET_TIFA_SLOTS);
                        BattlePlaySoundSlot3(SOUND_REEL_SPIN);
                    } else if (charId == CHAR_CAITSITH && Savemap.party[CHAR_CAITSITH].limit_level == 2) {
                        g_BattleMenuModalWidgetId = WIDGET_CAIT_SITH_SLOTS;
                        BattleMenuWidgetOpen(-1, -1, WIDGET_CAIT_SITH_SLOTS);
                        BattlePlaySoundSlot3(SOUND_REEL_SPIN);
                    } else {
                        g_BattleMenuModalWidgetId = WIDGET_LIMIT;
                        BattleMenuWidgetOpen(-1, -1, WIDGET_LIMIT);
                    }
                    break;
                }
            } else {
                BattlePlayMenuSound(MENU_SOUND_BAD);
            }
        }
    }
}

void BattleMenuCommandClose(void) {}

#ifdef TRANSLATED
#define ITEM_COLUMNS 1
#else
#define ITEM_COLUMNS 2
#endif

void BattleMenuItemInit(void) {
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM];

    if (!g_BattleCursorMemory) {
        table->column = 0;
        table->row = 0;
        table->colOffset = 0;
        table->rowOffset = 0;
    }
    // The logical row count always measures pairs. The translated list
    // displays the same storage as twice as many rows of one item each.
    table->numColumns = ITEM_COLUMNS;
    table->numRowsPerPage = 3;
    // Without the casts the compiler reads g_BattleItemMenuRowCount before this store. The original does not.
    *(u16*)&table->numTotalColumns = ITEM_COLUMNS;
    table->numTotalRows = g_BattleItemMenuRowCount * (2 / ITEM_COLUMNS);
    table->wrapModeX = WRAP_NEXT;
    table->wrapModeY = WRAP_NONE;
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
}

void BattleMenuItemUpdate(void) {
    BattleItemEntry* items = g_BattleItemList;
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM];
    s16 index;
    s32 disabled;

    if (g_BattleMenuModalWidgetId != WIDGET_ITEM) {
        return;
    }
    if (g_BattleItemListDirty) {
        g_BattleItemListDirty = 0;
        g_BattleMenuInputLocked = 1;
    }
    if (g_BattleMenuInputLocked) {
        return;
    }
    SysMenuHandleButtons(table);
    if (table->scrolling != SCROLL_NONE) {
        return;
    }
    if (g_Pad0KeysRepeat & PAD_CIRCLE) {
        g_BattleMenuInputLocked = 1;
        index = table->column + table->row * ITEM_COLUMNS + table->rowOffset * ITEM_COLUMNS;
        if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_BATTLE;
        } else {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_THROW;
        }
        if (!disabled) {
            if (items[index].id != ITEM_NONE) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuActionId = items[index].id;
                g_BattleMenuTargetFlags = items[index].targetFlags;
                g_BattleMenuListIndex = index;
                BattleMenuInitTarget();
                g_BattleMenuModalWidgetId = WIDGET_STATUS;
                g_BattleTargetReturnWidget = WIDGET_ITEM;
                g_BattleTargetStatusKind = SysKernGetConditionSubmenu(STRING_ITEM, items[index].id);
                if (g_BattleTargetStatusKind != -1) {
                    BattleMenuWidgetOpen(-1, -1, WIDGET_TARGET_STATUS);
                }
                return;
            }
        }
        BattlePlayMenuSound(MENU_SOUND_BAD);
    } else if (g_Pad0KeysRepeat & PAD_CROSS) {
        BattlePlayMenuSound(MENU_SOUND_BACK);
        g_BattleMenuInputLocked = 1;
        g_BattleMenuModalWidgetId = WIDGET_COMMAND;
        BattleMenuWidgetClose(WIDGET_ITEM);
    }
}

void BattleMenuItemClose(void) {}

void BattleMenuMagicInit(void) {
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC];

    if (!g_BattleCursorMemory) {
        table->column = 0;
        table->row = 0;
        table->colOffset = 0;
        table->rowOffset = 0;
    }
    table->numColumns = 3;
    table->numRowsPerPage = 3;
    table->numTotalColumns = 3;
    table->numTotalRows = 18;
    table->wrapModeX = WRAP_NEXT;
    table->wrapModeY = WRAP_NONE;
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_MAGIC);
}

void BattleMenuMagicUpdate(void) {
    MagicRecord* spells;
    MenuTable* table;
    s32 index;

    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_MAGIC);
    spells = g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic;
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC];
    if (g_BattleMenuModalWidgetId == WIDGET_MAGIC && !g_BattleMenuInputLocked) {
        SysMenuHandleButtons(table);
        if (table->scrolling == SCROLL_NONE) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                g_BattleMenuInputLocked = 1;
                index = table->column + table->row * 3 + table->rowOffset * 3;
                if (!(spells[index].menuOptionFlags & MENU_OPTION_DISABLED) && spells[index].id != MAGIC_NONE) {
                    BattlePlayMenuSound(MENU_SOUND_CURSOR);
                    g_BattleMenuActionId = spells[index].id;
                    g_BattleMenuTargetFlags = spells[index].targetFlags;
                    g_BattleMenuListIndex = index;
                    BattleMenuInitTarget();
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleTargetReturnWidget = WIDGET_MAGIC;
                    g_BattleTargetStatusKind = SysKernGetConditionSubmenu(STRING_MAGIC, spells[index].id);
                    if (g_BattleTargetStatusKind != -1) {
                        BattleMenuWidgetOpen(-1, -1, WIDGET_TARGET_STATUS);
                    }
                } else {
                    BattlePlayMenuSound(MENU_SOUND_BAD);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                BattlePlayMenuSound(MENU_SOUND_BACK);
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = WIDGET_COMMAND;
                BattleMenuWidgetClose(WIDGET_MAGIC);
            }
        }
    }
}

void BattleMenuMagicClose(void) {}

void BattleMenuChangeInit(void) {}

void BattleMenuChangeUpdate(void) {
    s32 setupType = g_BattleData.activeEncounter.setup.type;
    s32 allowed = 1;

    if (setupType < NUM_SETUP) {
        allowed = setupType <= SETUP_BACK_ATTACK;
    }
    if (g_BattleMenuModalWidgetId == WIDGET_CHANGE && !g_BattleMenuInputLocked) {
        u16* keys = &g_Pad0KeysRepeat; // read directly, it compiles to other code

        if (*keys & PAD_CIRCLE) {
            if (allowed) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = WIDGET_NONE;
                BattleQueuePendingAction(g_BattleMenuPartySlot, g_BattleMenuCommandId, g_BattleMenuActionId,
                                         g_BattleTargetMask);
                BattleMenuWidgetClose(WIDGET_COMMAND);
                BattleMenuWidgetClose(WIDGET_CHANGE);
            } else {
                BattlePlayMenuSound(MENU_SOUND_BAD);
            }
        } else if (g_Pad0KeysRepeat & (PAD_RIGHT | PAD_CROSS)) {
            BattlePlayMenuSound(MENU_SOUND_BACK);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_CHANGE);
        }
    }
}

void BattleMenuChangeClose(void) {}

void BattleMenuDefendInit(void) {}

void BattleMenuDefendUpdate(void) {
    if (g_BattleMenuModalWidgetId == WIDGET_DEFEND && !g_BattleMenuInputLocked) {
        u16* keys = &g_Pad0KeysRepeat; // read directly, it compiles to other code

        if (*keys & PAD_CIRCLE) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_NONE;
            BattleQueuePendingAction(g_BattleMenuPartySlot, g_BattleMenuCommandId, g_BattleMenuActionId,
                                     g_BattleTargetMask);
            BattleMenuWidgetClose(WIDGET_DEFEND);
            BattleMenuWidgetClose(WIDGET_COMMAND);
        } else if (g_Pad0KeysRepeat & (PAD_LEFT | PAD_CROSS)) {
            BattlePlayMenuSound(MENU_SOUND_BACK);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_DEFEND);
        }
    }
}

void BattleMenuDefendClose(void) {}

void BattleMenuSummonInit(void) {
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON];

    if (!g_BattleCursorMemory) {
        table->column = 0;
        table->row = 0;
        table->colOffset = 0;
        table->rowOffset = 0;
    }
#ifdef TRANSLATED
    table->numColumns = 1;
#else
    table->numColumns = 2;
#endif
    table->numRowsPerPage = 3;
#ifdef TRANSLATED
    table->numTotalColumns = 1;
    table->numTotalRows = NUM_SUMMONS;
#else
    table->numTotalColumns = 2;
    table->numTotalRows = NUM_SUMMONS / 2;
#endif
    table->wrapModeX = WRAP_NEXT;
    table->wrapModeY = WRAP_NONE;
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_SUMMON);
}

void BattleMenuSummonUpdate(void) {
    MagicRecord* summons = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[SUMMON_START];
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON];
    s32 index;

    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_SUMMON);
    if (g_BattleMenuModalWidgetId == WIDGET_SUMMON && !g_BattleMenuInputLocked) {
        SysMenuHandleButtons(table);
        if (table->scrolling == SCROLL_NONE) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                g_BattleMenuInputLocked = 1;
#ifdef TRANSLATED
                index = table->column + table->row + table->rowOffset;
#else
                index = table->column + table->row * 2 + table->rowOffset * 2;
#endif
                if (!(summons[index].menuOptionFlags & MENU_OPTION_DISABLED) && summons[index].id != MAGIC_NONE) {
                    BattlePlayMenuSound(MENU_SOUND_CURSOR);
                    g_BattleMenuActionId = summons[index].id;
                    g_BattleMenuListIndex = index;
                    g_BattleMenuTargetFlags = summons[index].targetFlags;
                    BattleMenuInitTarget();
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleTargetReturnWidget = WIDGET_SUMMON;
                } else {
                    BattlePlayMenuSound(MENU_SOUND_BAD);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                BattlePlayMenuSound(MENU_SOUND_BACK);
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = WIDGET_COMMAND;
                BattleMenuWidgetClose(WIDGET_SUMMON);
            }
        }
    }
}

void BattleMenuSummonClose(void) {}

void BattleMenuEnemySkillInit(void) {
    if (!g_BattleCursorMemory) {
        g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].column = 0;
        g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].row = 0;
        g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].colOffset = 0;
        g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].rowOffset = 0;
    }
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].numColumns = 2;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].numRowsPerPage = 3;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].numTotalColumns = 2;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].numTotalRows = NUM_ENEMY_SKILLS / 2;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].wrapModeX = WRAP_NEXT;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].wrapModeY = WRAP_NONE;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].scrollAnimX = 0;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].scrollAnimY = 0;
    g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].scrolling = SCROLL_NONE;
    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_ENEMY_SKILL);
}

void BattleMenuEnemySkillUpdate(void) {
    MagicRecord* skills;
    MenuTable* table;
    s32 index;

    BattleRefreshMenu(g_BattleMenuPartySlot, MENU_LIST_ENEMY_SKILL);
    skills = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[ENEMY_SKILL_START];
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL];
    if (g_BattleMenuModalWidgetId == WIDGET_ENEMY_SKILL && !g_BattleMenuInputLocked) {
        SysMenuHandleButtons(table);
        if (table->scrolling == SCROLL_NONE) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                g_BattleMenuInputLocked = 1;
                index = table->column + table->row * 2 + table->rowOffset * 2;
                if (!(skills[index].menuOptionFlags & MENU_OPTION_DISABLED) && skills[index].id != MAGIC_NONE) {
                    BattlePlayMenuSound(MENU_SOUND_CURSOR);
                    g_BattleMenuActionId = skills[index].id;
                    g_BattleMenuTargetFlags = skills[index].targetFlags;
                    g_BattleMenuListIndex = index;
                    BattleMenuInitTarget();
                    g_BattleMenuModalWidgetId = WIDGET_STATUS;
                    g_BattleTargetReturnWidget = WIDGET_ENEMY_SKILL;
                } else {
                    BattlePlayMenuSound(MENU_SOUND_BAD);
                }
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = WIDGET_COMMAND;
                BattleMenuWidgetClose(WIDGET_ENEMY_SKILL);
            }
        }
    }
}

void BattleMenuEnemySkillClose(void) {}

void BattleMenuLimitInit(void) {
    MenuTable* table;
    s32 count;
    s32 last;

    count = g_ActiveCharacters[g_BattleMenuPartySlot].limits.activeLimits;
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_LIMIT];
    g_BattleLimitCount = count;
    if (Savemap.partyID[g_BattleMenuLimitSlot] == CHAR_EMPTY) {
        g_BattleLimitCount = 1;
    }
    last = count - 1;
    g_BattleMenuFrames[WIDGET_LIMIT].h = g_BattleLimitWindowHeights[last];
    g_BattleMenuFrames[WIDGET_LIMIT].boxes[0].bottom = g_BattleLimitWindowHeights[last] - 3;
    if (!g_BattleCursorMemory) {
        table->column = 0;
        table->row = 0;
        table->colOffset = 0;
        table->rowOffset = 0;
    }
    table->numColumns = 1;
    table->numRowsPerPage = g_BattleLimitCount;
    table->numTotalColumns = 1;
    table->numTotalRows = g_BattleLimitCount;
    table->wrapModeX = WRAP_NONE;
    if (g_BattleLimitCount == 1) {
        table->wrapModeY = WRAP_NONE;
    } else {
        table->wrapModeY = WRAP_SAME;
    }
    table->scrollAnimX = 0;
    table->scrollAnimY = 0;
    table->scrolling = SCROLL_NONE;
}

void BattleMenuLimitUpdate(void) {
    BattleLimitData* limits = &g_ActiveCharacters[g_BattleMenuLimitSlot].limits;
    MenuTable* table = &g_BattleMenuTables[g_BattleMenuLimitSlot][BATTLE_TABLE_LIMIT];

    if (g_BattleMenuModalWidgetId == WIDGET_LIMIT && !g_BattleMenuInputLocked) {
        SysMenuHandleButtons(table);
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            g_BattleMenuTargetFlags = limits->targetFlags[table->row];
            g_BattleMenuActionId = limits->limitId[table->row];
            g_BattleMenuListIndex = table->row;
            BattleMenuInitTarget();
            g_BattleTargetReturnWidget = WIDGET_LIMIT;
            g_BattleMenuModalWidgetId = WIDGET_STATUS;
            g_BattleMenuInputLocked = 1;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            BattlePlayMenuSound(MENU_SOUND_BACK);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_LIMIT);
        }
    }
}

void BattleMenuLimitClose(void) {}

// Slot reels for limits and the Battle Square handicap.
void BattleMenuTifaSlotsInit(void) { BattleTifaSlotsReset(); }

void BattleMenuTifaSlotsUpdate(void) {
    BattleLimitData* limits = &g_ActiveCharacters[g_BattleMenuLimitSlot].limits;

    if (g_BattleMenuModalWidgetId == WIDGET_TIFA_SLOTS && !g_BattleMenuInputLocked) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            if (BattleTifaSlotsGetState() == REELS_STOPPED) {
                g_BattleMenuInputLocked = 1;
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuTargetFlags = limits->targetFlags[0];
                g_BattleMenuActionId = limits->limitId[0];
                g_BattleMenuListIndex = 0;
                BattleMenuInitTarget();
                BattleMenuConfirmAction();
                BattleTifaSlotsStoreResult();
                BattleMenuWidgetClose(WIDGET_TIFA_SLOTS);
                BattleMenuWidgetClose(WIDGET_COMMAND);
            }
        } else if ((g_Pad0KeysRepeat & PAD_CROSS) && BattleTifaSlotsGetState() == REELS_SPINNING) {
            BattlePlayMenuSound(MENU_SOUND_BACK);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_TIFA_SLOTS);
        }
    }
}

void BattleMenuTifaSlotsClose(void) {}

void BattleMenuCaitSithSlotsInit(void) { BattleCaitSithSlotsReset(); }

void BattleMenuCaitSithSlotsUpdate(void) {
    BattleLimitData* limits = &g_ActiveCharacters[g_BattleMenuLimitSlot].limits;

    if (g_BattleMenuModalWidgetId == WIDGET_CAIT_SITH_SLOTS && !g_BattleMenuInputLocked) {
        if (g_Pad0KeysRepeat & PAD_CIRCLE) {
            g_BattleMenuInputLocked = 1;
            if (BattleCaitSithSlotsGetState() == REELS_STOPPED) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                g_BattleMenuTargetFlags = limits->targetFlags[0];
                g_BattleMenuActionId = limits->limitId[0];
                g_BattleMenuListIndex = 0;
                BattleMenuInitTarget();
                BattleMenuConfirmAction();
                BattleCaitSithSlotsStoreResult();
                BattleMenuWidgetClose(WIDGET_CAIT_SITH_SLOTS);
                BattleMenuWidgetClose(WIDGET_COMMAND);
            }
        } else if ((g_Pad0KeysRepeat & PAD_CROSS) && BattleCaitSithSlotsGetState() == REELS_SPINNING) {
            BattlePlayMenuSound(MENU_SOUND_BACK);
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = WIDGET_COMMAND;
            BattleMenuWidgetClose(WIDGET_CAIT_SITH_SLOTS);
        }
    }
}

void BattleMenuCaitSithSlotsClose(void) {}

void BattleMenuHandicapInit(void) {
    s32 i;

    SysMenuSetCursorMovement(&g_BattleMenuTables[0][BATTLE_TABLE_HANDICAP], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, WRAP_SAME,
                             WRAP_NONE, SCROLL_NONE);
    for (i = 1; i < WIDGET_HANDICAP; i++) {
        if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
            BattleMenuWidgetClose(i);
        }
    }
    g_HandicapState = HANDICAP_STATE_INTRO;
    BattleHandicapLoadReel();
}

void BattleMenuHandicapUpdate(void) {
    if (g_BattleMenuModalWidgetId != WIDGET_HANDICAP) {
        return;
    }
    switch (g_HandicapState) {
    case HANDICAP_STATE_MENU:
        SysMenuHandleButtons(&g_BattleMenuTables[0][BATTLE_TABLE_HANDICAP]);
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_BattleMenuTables[0][BATTLE_TABLE_HANDICAP].column == 0) {
                BattleHandicapResetInput();
                g_HandicapState = HANDICAP_STATE_START;
            } else {
                BattleAnswerDialog(0);
            }
        }
        break;
    case HANDICAP_STATE_SPIN:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (BattleHandicapIsReelStopped()) {
                g_HandicapState = HANDICAP_STATE_RESULT;
            }
        }
        break;
    case HANDICAP_STATE_START:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            BattlePlaySoundSlot3(SOUND_REEL_SPIN);
            g_HandicapState = HANDICAP_STATE_SPIN;
        }
        break;
    case HANDICAP_STATE_RESULT:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            BattleAnswerDialog(1);
            BattleMenuWidgetClose(WIDGET_HANDICAP);
            Savemap.memory_bank_1[BANK1_ARENA_ROUND] = g_HandicapRound;
            g_HandicapRound++;
            g_HandicapState = HANDICAP_STATE_DONE;
        }
        break;
    case HANDICAP_STATE_DONE:
        break;
    case HANDICAP_STATE_INTRO:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            g_HandicapState = HANDICAP_STATE_MENU;
        }
        break;
    }
}

void BattleMenuHandicapClose(void) {}

void BattleMenuOtherPartyPromptInit(void) {
    s32 i;

    SysMenuSetCursorMovement(&g_BattleMenuTables[0][BATTLE_TABLE_OTHER_PARTY_PROMPT], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0,
                             WRAP_SAME, WRAP_NONE, SCROLL_NONE);
    for (i = 1; i < NUM_WIDGETS; i++) {
        if (i != WIDGET_OTHER_PARTY_PROMPT && g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
            BattleMenuWidgetClose(i);
        }
    }
}

void BattleMenuOtherPartyPromptUpdate(void) {
    if (g_BattleMenuModalWidgetId == WIDGET_OTHER_PARTY_PROMPT) {
        SysMenuHandleButtons(&g_BattleMenuTables[0][BATTLE_TABLE_OTHER_PARTY_PROMPT]);
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_BattleMenuTables[0][BATTLE_TABLE_OTHER_PARTY_PROMPT].column == 0) {
                BattleAnswerDialog(1);
            } else {
                BattleAnswerDialog(0);
            }
            BattleMenuWidgetClose(WIDGET_OTHER_PARTY_PROMPT);
        }
    }
}

// Windows open from their middle: the status window by one line a frame, the others in five or six frames.
static void BattleMenuWidgetGrow(s16 id) {
    if (id == WIDGET_STATUS) {
        g_BattleMenuFrames[id].curH++;
        g_BattleMenuFrames[id].curW += g_BattleMenuFrames[id].w / 45;
    } else {
        g_BattleMenuFrames[id].curW += g_BattleMenuFrames[id].w / 5;
        g_BattleMenuFrames[id].curH += g_BattleMenuFrames[id].h / 5;
    }
    if (g_BattleMenuFrames[id].curW > g_BattleMenuFrames[id].w &&
        g_BattleMenuFrames[id].curH > g_BattleMenuFrames[id].h) {
        g_BattleWidgetState[id] = WIDGET_STATE_OPEN;
    }
    if (g_BattleMenuFrames[id].curW > g_BattleMenuFrames[id].w) {
        g_BattleMenuFrames[id].curW = g_BattleMenuFrames[id].w;
    }
    if (g_BattleMenuFrames[id].curH > g_BattleMenuFrames[id].h) {
        g_BattleMenuFrames[id].curH = g_BattleMenuFrames[id].h;
    }
    g_BattleMenuFrames[id].offsetX = g_BattleMenuFrames[id].w / 2 - g_BattleMenuFrames[id].curW / 2;
    g_BattleMenuFrames[id].offsetY = g_BattleMenuFrames[id].h / 2 - g_BattleMenuFrames[id].curH / 2;
}

static void BattleMenuWidgetShrink(s16 id) {
    g_BattleMenuFrames[id].curW -= g_BattleMenuFrames[id].w / 4;
    g_BattleMenuFrames[id].curH -= g_BattleMenuFrames[id].h / 4;
    if (g_BattleMenuFrames[id].curW <= 0) {
        if (g_BattleMenuFrames[id].curH <= 0) {
            g_BattleWidgetState[id] = WIDGET_STATE_CLOSED;
        }
        if (g_BattleMenuFrames[id].curW <= 0) {
            g_BattleMenuFrames[id].curW = 1;
        }
    }
    if (g_BattleMenuFrames[id].curH <= 0) {
        g_BattleMenuFrames[id].curH = 1;
    }
    g_BattleMenuFrames[id].offsetX = g_BattleMenuFrames[id].w / 2 - g_BattleMenuFrames[id].curW / 2;
    g_BattleMenuFrames[id].offsetY = g_BattleMenuFrames[id].h / 2 - g_BattleMenuFrames[id].curH / 2;
}

static void BattleMenuCloseAllWidgets(void) {
    s16 i;

    for (i = 0; i < NUM_WIDGETS; i++) {
        g_BattleWidgetState[i] = WIDGET_STATE_CLOSED;
    }
}

// Confirmation reads the live cursor again. In the single-column menu the
// column is assumed to be zero. Unlike BattleTakeItemFromSlot, this does not
// mark the list dirty or change the restrictions when the last item is used.
#ifdef TRANSLATED
#define ITEM_AT_CURSOR(list, cursor) list[(cursor)->row + (cursor)->rowOffset]
#else
#define ITEM_AT_CURSOR(list, cursor)                                                                                   \
    list[(cursor)->column + (cursor)->row * ITEM_COLUMNS + (cursor)->rowOffset * ITEM_COLUMNS]
#endif
static inline void BattleMenuTakeSelectedItem(BattleItemEntry* items, MenuTable* table) {
    ITEM_AT_CURSOR(items, table).count--;
    if (ITEM_AT_CURSOR(items, table).count == 0) {
        ITEM_AT_CURSOR(items, table).id = ITEM_NONE;
    }
}

#undef ITEM_AT_CURSOR

// One step of the menu: opens and closes widgets, lets the open ones handle the buttons, then does the
// picking of a target. Items are taken off the list as soon as their target is confirmed.
void BattleMenuUpdate(void) {
    BattleItemEntry* items;
    MenuTable* table;
    s16 i;

    if (g_BattleWidgetState[WIDGET_COMMAND] != WIDGET_STATE_CLOSED &&
        Savemap.partyID[g_BattleMenuPartySlot] == CHAR_EMPTY) {
        for (i = 1; i < NUM_WIDGETS; i++) {
            if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                BattleMenuWidgetClose(i);
            }
        }
    }
    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM];
    items = g_BattleItemList;
    if (g_Pad0Keys & PAD_SQUARE) {
        g_BattleMenuInputLocked = 1;
    } else {
        g_BattleMenuInputLocked = 0;
    }
    // Triangle passes the turn to the next party member who is ready
    if (!g_BattleMenuInputLocked && (g_BattleWidgetState[WIDGET_COMMAND] == WIDGET_STATE_OPEN ||
                                     g_BattleWidgetState[WIDGET_MANIPULATE] == WIDGET_STATE_OPEN)) {
        if (g_BattleWidgetState[WIDGET_CAIT_SITH_SLOTS] != WIDGET_STATE_OPEN &&
            g_BattleWidgetState[WIDGET_TIFA_SLOTS] != WIDGET_STATE_OPEN) {
            if (g_Pad0KeysPressed & PAD_TRIANGLE) {
                BattlePlayMenuSound(MENU_SOUND_CURSOR);
                BattleTurnOrderPass();
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = WIDGET_NONE;
                for (i = 1; i < NUM_WIDGETS; i++) {
                    if (g_BattleWidgetState[i] != WIDGET_STATE_CLOSED) {
                        BattleMenuWidgetClose(i);
                    }
                }
            }
        }
    }
    for (i = 0; i < NUM_WIDGETS; i++) {
        switch (g_BattleWidgetState[i]) {
        case WIDGET_STATE_OPENING:
            BattleMenuWidgetGrow(i);
            break;
        case WIDGET_STATE_OPEN:
            if (i == WIDGET_HANDICAP) {
                g_BattleMenuWidgetUpdate[i]();
            } else if (g_BattleWidgetState[WIDGET_HANDICAP] == WIDGET_STATE_CLOSED) {
                g_BattleMenuWidgetUpdate[i]();
            }
            break;
        case WIDGET_STATE_CLOSING:
            BattleMenuWidgetShrink(i);
            break;
        case WIDGET_STATE_CLOSED:
        case 4: // no such state, but without it the switch compiles to other code
            break;
        }
    }
    if (g_BattleMenuModalWidgetId == WIDGET_STATUS) {
        BattleMenuSetTargetMask();
        BattleMenuUpdateTarget();
        g_BattleTargetInvalid = 0;
        if (!((g_BattleTargetMask >> g_BattleTargetCursorUnit) & 1)) {
            g_BattleTargetInvalid = 1;
        }
        // the items have changed: back to the list
        if (g_BattleItemListDirty &&
            (g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_ITEM ||
             g_BattleMenuCursorAction == CURSOR_ACTION_THROW)) {
            g_TargetCursorErase = 1;
            g_BattleItemListDirty = 0;
            g_BattleMenuInputLocked = 1;
            g_BattleMenuModalWidgetId = g_BattleTargetReturnWidget;
            if (g_BattleWidgetState[WIDGET_TARGET_STATUS] != WIDGET_STATE_CLOSED) {
                BattleMenuWidgetClose(WIDGET_TARGET_STATUS);
            }
            return;
        }
        if (!g_BattleMenuInputLocked) {
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                if (g_BattleMenuLocked || g_BattleTargetInvalid) {
                    BattlePlayMenuSound(MENU_SOUND_BAD);
                    g_BattleMenuInputLocked = 1;
                    return;
                }
                if (g_WCommandStep != W_COMMAND_INACTIVE) {
                    if (g_WCommandStep == W_COMMAND_SECOND_PICK) {
                        if (g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
                            BattleMenuTakeSelectedItem(items, table);
                        }
                        BattleMenuCommitWCommandPair();
                        return;
                    }
                    if (g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
                        BattleMenuTakeSelectedItem(items, table);
                    }
                    g_TargetCursorErase = 1;
                    g_BattleMenuInputLocked = 1;
                    // Keep the first choice out of the action queue until the second target is confirmed.
                    g_WCommandStep++;
                    g_WCommandFirstActionId = g_BattleMenuActionId;
                    g_WCommandFirstListIndex = g_BattleMenuListIndex;
                    g_WCommandFirstTargetMode = g_BattleTargetMode;
                    g_WCommandFirstTargetMask = g_BattleTargetMask;
                    g_WCommandFirstTargetUnit = g_BattleTargetUnit;
                    g_WCommandFirstTargetZone = g_BattleTargetZone;
                    g_BattleMenuModalWidgetId = g_BattleTargetReturnWidget;
                    if (g_BattleWidgetState[WIDGET_TARGET_STATUS] != WIDGET_STATE_CLOSED) {
                        BattleMenuWidgetClose(WIDGET_TARGET_STATUS);
                    }
                    return;
                }
                if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM ||
                    g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM ||
                    g_BattleMenuCursorAction == CURSOR_ACTION_THROW) {
                    BattleMenuTakeSelectedItem(items, table);
                }
                BattleMenuConfirmAction();
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
#ifdef W_ITEM_REFUND_ON_TARGET_CANCEL
                // W-Item duplication: the first item is returned but the step
                // stays at SECOND_PICK. Canceling again repeats the refund.
                // A different item now in that slot keeps its own ID.
                if (g_WCommandStep == W_COMMAND_SECOND_PICK && g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
                    if (items[g_WCommandFirstListIndex].count == 0) {
                        items[g_WCommandFirstListIndex].id = g_WCommandFirstActionId;
                    }
                    items[g_WCommandFirstListIndex].count++;
                    if (items[g_WCommandFirstListIndex].count >= MAX_INVENTORY_STACK + 1) {
                        items[g_WCommandFirstListIndex].count = MAX_INVENTORY_STACK;
                    }
                }
#endif
                BattlePlayMenuSound(MENU_SOUND_BACK);
                g_TargetCursorErase = 1;
                g_BattleMenuInputLocked = 1;
                g_BattleMenuModalWidgetId = g_BattleTargetReturnWidget;
                if (g_BattleWidgetState[WIDGET_TARGET_STATUS] != WIDGET_STATE_CLOSED) {
                    BattleMenuWidgetClose(WIDGET_TARGET_STATUS);
                }
            }
        }
    }
}

#undef ITEM_COLUMNS

void BattleMenuInit(void) {
    g_MenuDrawModePerString = 1;
    g_HandicapRound = 0;
    g_HandicapFlag = 0;
    g_HandicapReelSeed = Savemap.time & 0x7F;
    BattleMenuUpdateHpMpBars();
    g_BattlePrevLimitReadyMask = g_BattleData.limitReadyMask;
    g_BattleMenuResetPending = 1;
    g_BattleMenuModalWidgetId = WIDGET_NONE;
    BattleMenuCloseAllWidgets();
    // nothing has read the flag in between
    if (g_BattleMenuResetPending) {
        g_BattleMenuResetPending = 0;
    }
    g_BattlePaused = 0;
    g_SavemapBusy = 0;
    g_BattleMenuLimitReadyMask = g_BattleData.limitReadyMask;
    g_BattleCursorMemory = CONFIG_CURSOR(Savemap.config);
}
