//! PSYQ=3.3 CC1=2.7.2 COMM=true
// The windows of the battle menu, the reels and the choice of a target.
// The translations show items and summons in lists of one column.
#include "battle/battle_private.h"
#ifdef FF7_RETAIL
#include "../../retail/battle/battle_window_layout.h"
#endif

static void BattleMenuDrawItemIcon(/* s16 x, s16 y, s32 itemId, s32 semiTrans */);
static s32 BattleAbsS32(s32 value);

u8 g_BattleStartFXFlags;
u8 g_BattleTargetZone;
u16 g_BattleTargetMask;
u8 g_HandicapRound;
s32 g_BattleTimerDivisors[4] = {600, 60, 10, 1};
u8 g_BattleTimerDigits[8] = {0, 0, 0, 0, 0, 0, 0, 0}; // not used
#ifdef BATTLE_LONG_STATUS_NAMES
#include "../../retail/battle/battle_status_names.inc"
#else
u8 g_BattleStatusNames[32][5] = {
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x59, 0x6D, 0x7F, 0x99, 0xFF} /* "すいみん" */,
    {0x27, 0x4F, 0xFF} /* "どく" */,
    {0x4B, 0x73, 0x57, 0x6D, 0xFF} /* "かなしい" */,
    {0x6D, 0x4B, 0x89, 0xFF} /* "いかり" */,
    {0x53, 0x99, 0x87, 0x99, 0xFF} /* "こんらん" */,
    {0x61, 0x99, 0x85, 0x4F, 0xFF} /* "ちんもく" */,
    {0x46, 0x6C, 0x58, 0x66, 0xFF} /* "ヘイスト" */,
    {0x58, 0x8E, 0x68, 0xFF} /* "スロウ" */,
    {0x58, 0x66, 0x9C, 0x2D, 0xFF} /* "ストップ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x5B, 0x4D, 0x4B, 0xFF} /* "せきか" */,
    {0x88, 0x16, 0xAA, 0x78, 0xFF} /* "リジェネ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x88, 0x44, 0x8C, 0x4E, 0xFF} /* "リフレク" */,
    {0x88, 0x44, 0x6A, 0x04, 0xFF} /* "リフアブ" */,
    {0x56, 0xD0, 0x8A, 0x26, 0xFF} /* "シールド" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x00, 0xD0, 0x54, 0x4E, 0xFF} /* "バーサク" */,
    {0x81, 0x65, 0x4D, 0xFF} /* "むてき" */,
    {0x7D, 0x43, 0xFF} /* "まひ" */,
    {0x4F, 0x87, 0x91, 0x7F, 0xFF} /* "くらやみ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
};
#endif
s16 g_AtbBarPulseColor = 0;
s16 g_AtbBarPulseStep = 4;
s16 g_ActiveCharsHPMPInited = 0;
LimitGaugeColor g_BattleLimitBarColors[8] = {LIMIT_GAUGE_COLORS};
s32 g_BattleShownStatus[NUM_PARTY] = {0, 0, 0};
u8 g_BattleLimitTintHeights[4] = {25, 41, 57, 0};
u8 g_BattleLimitLevelDigitU[4] = {64, 72, 80, 88};
#ifdef BATTLE_WINDOW_LOCALIZED
#include "../../retail/battle/battle_coin_text.inc"
#else
u8 g_BattleCoinTitleText[16] = {0x6D, 0x4B, 0x49, 0x27, 0x3D, 0x4F, 0x83, 0x99, 0x57, 0x91, 0x59, 0x4B, 0xAF, 0xFF} /* "いかほど、くめんしやすか？" */;
u8 g_BattleCoinAmountText[4] = {0x0C, 0x8A, 0xFF} /* "ギル" */;
u8 g_BattleCoinRemainingText[8] = {0x1B, 0x75, 0x73, 0x11, 0x13, 0xFF} /* "ぜになげご" */;
u8 g_BattleCoinHeldText[8] = {0x65, 0x85, 0x61, 0x0C, 0x8A, 0xFF} /* "てもちギル" */;
#endif
u8 g_CaitSithReels[NUM_CAIT_SITH_REELS][16] = {
    {2, 5, 4, 3, 1, 2, 4, 0, 1, 3, 5, 2, 4, 0, 5, 1},
    {1, 2, 4, 0, 2, 1, 3, 5, 4, 0, 2, 1, 5, 4, 2, 3},
    {2, 4, 3, 2, 1, 4, 0, 5, 2, 1, 3, 2, 4, 1, 2, 5},
};
BattleReelSymbolUV g_CaitSithSymbolUVs[NUM_CAIT_SITH_REELS][8] = {
    {
        {0, 64},
        {0, 112},
        {32, 112},
        {64, 112},
        {0, 160},
        {32, 160},
        {64, 160},
    },
    {
        {32, 64},
        {0, 112},
        {32, 112},
        {64, 112},
        {0, 160},
        {32, 160},
        {64, 160},
    },
    {
        {64, 64},
        {0, 112},
        {32, 112},
        {64, 112},
        {0, 160},
        {32, 160},
        {64, 160},
    },
};
s16 g_BattleReelPositions[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 g_BattleReelStopped[10] = {0};
u8 g_BattleReelsStoppedCount = 0;
u8 g_BattleReelFramesPerSymbol[4] = {2, 4, 8, 16};
u8 g_TifaReels[10][16] = {
    {1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {0},
    {1, 1, 0, 2, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 2, 2, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1},
    {0},
    {1, 1, 1, 0, 0, 2, 0, 2, 0, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 0, 0, 2, 0, 2, 0, 0, 1, 1, 1, 1, 1},
    {0},
    {1, 1, 1, 1, 0, 0, 0, 2, 0, 0, 0, 0, 1, 1, 1, 1},
};
u8 g_HandicapSymbolCluts[24] = {
    2, 3, 4, 5, 6, 7, 9, 8, 9, 9, 8, 0, 13, 10, 11, 9, 0, 0, 0, 0, 0, 0, 1, 12,
};
s8 g_HandicapInputFlag = 0; // only cleared
#ifdef BATTLE_WINDOW_LOCALIZED
#include "../../retail/battle/battle_handicap_text.inc"
#else
u8 g_HandicapTitleText[16] = {0x63, 0x23, 0x51, 0x65, 0x3D, 0x60, 0x9E, 0x8C, 0x98, 0x16, 0x57, 0x7D, 0x59, 0x79, 0xAF, 0xFF} /* "つづけて、チャレンジしますね？" */;
u8 g_HandicapOptionsText[16] = {0x85, 0x61, 0x8F, 0x99, 0xAE, 0x3F, 0x3F, 0x3F, 0x85, 0x69, 0x91, 0x83, 0x7D, 0x59, 0xFF} /* "もちろん！　　　もうやめます" */;
u8 g_HandicapPointsText[16] = {0x11, 0x99, 0x15, 0x6D, 0x7B, 0x00, 0x66, 0x8A, 0x31, 0x6C, 0x98, 0x66, 0xFF} /* "げんざいのバトルポイント" */;
u8 g_HandicapStartText[16] = {0x58, 0x8E, 0x9C, 0x66, 0x58, 0x5E, 0xD0, 0x66, 0xAE, 0xFF} /* "スロットスタート！" */;
u8 g_HandicapIntroText[2][16] = {
    {0xBA, 0xC5, 0xB8, 0xB4, 0xC7, 0xAE, 0xAE, 0xFF} /* "ＧＲＥＡＴ！！" */,
    {0x4B, 0x4F, 0x67, 0x4F, 0x00, 0x66, 0x8A, 0x31, 0x6C, 0x98, 0x66, 0xFF} /* "かくとくバトルポイント" */, // never shown
};
u8 g_HandicapNames[25][17] = {
    {0x25, 0x3D, 0x60, 0x9E, 0x8C, 0x98, 0x16, 0xAE, 0xFF} /* "で、チャレンジ！" */,
    {0xDD, 0x7D, 0x49, 0x69, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「まほうマテリア、こわれる」" */,
    {0xDD, 0x57, 0xA3, 0x69, 0x4B, 0x99, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「しょうかんマテリア、こわれる」" */,
    {0xDD, 0x57, 0x6F, 0x99, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「しえんマテリア、こわれる」" */,
    {0xDD, 0x27, 0x4F, 0x89, 0x63, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「どくりつマテリア、こわれる」" */,
    {0xDD, 0x52, 0x7C, 0x98, 0x26, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「コマンドマテリア、こわれる」" */,
    {0xDD, 0x7C, 0x64, 0x88, 0x6A, 0x3D, 0x5B, 0x99, 0x05, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「マテリア、せんぶこわれる」" */,
    {0xDD, 0x6A, 0x4E, 0x5A, 0x54, 0x88, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「アクセサリ、こわれる」" */,
    {0xDD, 0x6A, 0x6C, 0x64, 0x80, 0x52, 0x7C, 0x98, 0x26, 0x45, 0x69, 0x6D, 0x99, 0xDE, 0xFF} /* "「アイテムコマンドふういん」" */,
    {0xDD, 0x09, 0x69, 0x0F, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「ぼうぐ、こわれる」" */,
    {0xDD, 0x05, 0x4D, 0x3D, 0x53, 0x97, 0x8D, 0x8B, 0xDE, 0xFF} /* "「ぶき、こわれる」" */,
    {0xDD, 0x59, 0x01, 0x91, 0x55, 0x34, 0xD4, 0x35, 0xDE, 0xFF} /* "「すばやさ１／２」" */,
    {0xDD, 0x83, 0x6D, 0x61, 0xA1, 0x69, 0x89, 0x63, 0x34, 0xD4, 0x35, 0xDE, 0xFF} /* "「めいちゅうりつ１／２」" */,
    {0xDD, 0x7E, 0x74, 0x7C, 0x80, 0xDE, 0xFF} /* "「ミニマム」" */,
    {0xDD, 0x27, 0x4F, 0xDE, 0xFF} /* "「どく」" */,
    {0xDD, 0x66, 0xD0, 0x26, 0xDE, 0xFF} /* "「トード」" */,
    {0xDD, 0x17, 0x4B, 0x99, 0xCB, 0x36, 0x33, 0x7B, 0x1E, 0x82, 0xD0, 0x16, 0xDE, 0xFF} /* "「じかんＸ３０のダメージ」" */,
    {0xDD, 0x38, 0x8C, 0x06, 0x8A, 0x1E, 0x68, 0x98, 0xDE, 0xFF} /* "「５レベルダウン」" */,
    {0xDD, 0x34, 0x33, 0x8C, 0x06, 0x8A, 0x1E, 0x68, 0x98, 0xDE, 0xFF} /* "「１０レベルダウン」" */,
    {0xDD, 0xBB, 0xC3, 0x34, 0xD4, 0x35, 0xDE, 0xFF} /* "「ＨＰ１／２」" */,
    {0xDD, 0xC0, 0xC3, 0x34, 0xD4, 0x35, 0xDE, 0xFF} /* "「ＭＰ１／２」" */,
    {0xDD, 0xBB, 0xC3, 0xD6, 0xC0, 0xC3, 0x34, 0xD4, 0x35, 0xDE, 0xFF} /* "「ＨＰ＆ＭＰ１／２」" */,
    {0xDD, 0xC0, 0xC3, 0x1A, 0x8E, 0xDE, 0xFF} /* "「ＭＰゼロ」" */,
    {0xDD, 0x86, 0x9C, 0x4C, 0xD0, 0xAE, 0x3F, 0x40, 0x98, 0x24, 0x73, 0x57, 0xAE, 0xAE, 0xDE, 0xFF} /* "「ラッキー！　ハンデなし！！」" */,
    {0xDD, 0xBB, 0xC3, 0x4B, 0x6D, 0x45, 0x4F, 0xDE, 0xFF} /* "「ＨＰかいふく」" */,
};
#endif
s16 g_HandicapReelPositions[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 g_HandicapReelStopped[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#ifdef BATTLE_WINDOW_LOCALIZED
#include "../../retail/battle/battle_prompt_text.inc"
#else
u8 g_OtherPartyPromptText[3][20] = {
    {0x49, 0x4B, 0x7B, 0x29, 0xD0, 0x64, 0xA6, 0xD0, 0x0B, 0x3D, 0x4D, 0x75, 0x73, 0x89, 0x7D, 0x59, 0x4B, 0xAF, 0xFF} /* "ほかのパーティーが、きになりますか？" */,
    {0x41, 0x6D, 0xFF} /* "はい" */,
    {0x6D, 0x6D, 0x6F, 0xFF} /* "いいえ" */,
};
#endif
u8 g_BattleTargetMemory[4] = {255, 255, 255, 255}; // not used
s16 g_BattleTargetReturnWidget = -1;
s16 g_BattleMenuModalWidgetId = -1;
DVECTOR g_BattleHandCursorPos = {0, 0};
u8 g_BattleMenuCommandId = 0;
u8 g_BattleMenuCursorAction = 0;
s16 g_BattleMenuActionId = 0;
u8 g_BattleMenuPartySlot = 0;
u8 g_BattleMenuLimitSlot = 0;
s16 g_BattleMenuTargetFlags = 0;
u8 g_WCommandStep = W_COMMAND_INACTIVE;
u8 g_BattleTargetMaskType = 0;
u8 g_BattleTargetMode = 0;
u8 g_BattleTargetUnit = 0;
u8 g_BattleTargetBlinkUnit = 0;
u8 g_BattleTargetCursorUnit = 0;
#if !defined(BATTLE_WINDOW_LOCALIZED) && !defined(BATTLE_WINDOW_JP)
// Not used, probably what the assembler left behind the others: other bytes in the retail releases
u8 g_BattleTargetBlink = 0;
u8 g_BattleTargetBlinkTime = 12;
#endif
TILE g_BattleLimitTintTiles[2];
u8 g_BattleReelInputDelay;
u8 g_BattleReelSpeed;
u8 g_CaitSithReelsRigged;
u8 g_CaitSithReelResults[4];
u8 g_CaitSithReelNudges[2];
u8 g_TifaReelCount;
s32 g_HandicapReels[21];
s32 g_BattlePartyShownStatusMasks[NUM_PARTY];
u8 g_BattleHpBarModes[12];
u8 g_BattleMpBarModes[12];
s32 g_BattleShownHp[NUM_BATTLE_ACTOR];
s32 g_BattleShownMp[NUM_BATTLE_ACTOR];
s32 g_BattleHpBarValue[NUM_BATTLE_ACTOR];
s32 g_BattleMpBarValue[NUM_BATTLE_ACTOR];
s32 g_BattleHpBarFill[NUM_BATTLE_ACTOR];
s32 g_BattleMpBarFill[NUM_BATTLE_ACTOR];
u8 g_TifaReelIds[12];

// Minutes and seconds, with a colon that blinks.
void BattleDrawCountdownTimer(OT_TYPE* ot, s32 x, s32 y, s32 seconds) {
    RECT texWindow;
    SPRT* sprt = g_BattlePrim;
    s32 i;
    s32 digit;

    setSprt(sprt);
    SetShadeTex(sprt, 1);
    sprt->x0 = x + 32;
    sprt->y0 = y;
    sprt->u0 = (seconds & 1) ? 168 : 160;
    sprt->v0 = 80;
    sprt->w = 8;
    sprt->h = 21;
    sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 12);
    AddPrim(ot, sprt++);
    if (seconds >= 6000) {
        seconds = 5999;
    }
    for (i = 0; i < 4; i++) {
        digit = seconds / g_BattleTimerDivisors[i];
        setSprt(sprt);
        SetShadeTex(sprt, 1);
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (digit % 5) * 16 - 80;
        sprt->v0 = digit >= 5 ? 104 : 80;
        sprt->w = 16;
        sprt->h = 21;
        sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 12);
        AddPrim(ot, sprt++);
        if (i == 1) {
            x += 8;
        }
        x += 16;
        seconds %= g_BattleTimerDivisors[i];
    }
    setRECT(&texWindow, 0, 0, 256, 256);
    SetDrawMode((DR_MODE*)sprt, 0, 1, MENU_TPAGE(1), &texWindow);
    AddPrim(ot, sprt);
    sprt = (void*)((DR_MODE*)sprt + 1);
    g_BattlePrim = sprt;
}

// Item ids: first the items, then the weapons of each character, armors and accessories.
static void BattleMenuDrawItemIcon(x, y, itemId, semiTrans)
s16 x;
s16 y;
s32 itemId;
s32 semiTrans; // unused
{
    s32 weapon;
    u32 icon;
    s32 u;
    s32 v;

    if (itemId < INV_TYPE_WEAPON_START) {
        icon = ITEM_ICON_ITEM;
    } else if (itemId < INV_TYPE_ARMOR_START) {
        weapon = itemId - INV_TYPE_WEAPON_START;
        if (weapon < WEAPON_INDEX_CLOUD_MAX) {
            icon = ITEM_ICON_SWORD;
        } else if (weapon < WEAPON_INDEX_TIFA_MAX) {
            icon = ITEM_ICON_GLOVE;
        } else if (weapon < WEAPON_INDEX_BARRET_MAX) {
            icon = ITEM_ICON_GUN_ARM;
        } else if (weapon < WEAPON_INDEX_RED_XIII_MAX) {
            icon = ITEM_ICON_CLIP;
        } else if (weapon < WEAPON_INDEX_AERIS_MAX) {
            icon = ITEM_ICON_STAFF;
        } else if (weapon < WEAPON_INDEX_CID_MAX) {
            icon = ITEM_ICON_SPEAR;
        } else if (weapon < WEAPON_INDEX_YUFFIE_MAX) {
            icon = ITEM_ICON_SHURIKEN;
        } else if (weapon < WEAPON_INDEX_CAIT_SITH_MAX) {
            icon = ITEM_ICON_MEGAPHONE;
        } else {
            icon = ITEM_ICON_GUN;
        }
    } else if (itemId < INV_TYPE_ACCESSORY_START) {
        icon = ITEM_ICON_ARMOR;
    } else {
        icon = ITEM_ICON_ACCESSORY;
    }
    u = ((icon & 1) << 4) | ITEM_ICON_BASE_U;
    v = ((icon >> 1) << 4) + ITEM_ICON_BASE_V;
    SysMenuDrawTexturedRect(x, y, u, v, ITEM_ICON_SIZE, ITEM_ICON_SIZE, ITEM_ICON_CLUT, 0);
}

// 0xFFFF = full. BUG: no value without Cloud in the party.
s32 BattleMenuGetCloudHpRatio(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == CHAR_CLOUD) {
            s16 hp = g_ActiveCharacters[i].hp;
            s16 maxHp = g_ActiveCharacters[i].maxHp;

            return (hp * 0xFFFF) / maxHp;
        }
    }
    return 0;
}

static void BattleMenuDrawPartyHpMpBars(s16 slot) {
    MenuHpMpBar bar;
    ActiveCharacterData* unit = &g_ActiveCharacters[slot];

    bar.x = 144;
    bar.y = slot * 16 + 16;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = g_BattleHpBarValue[slot] >> 8;
    bar.fillValue = g_BattleHpBarFill[slot] >> 8;
    bar.max = unit->maxHp;
    bar.barMode = g_BattleHpBarModes[slot];
    bar.r = 0;
    bar.g = 128;
    bar.b = 255;
    SysMenuDrawHpMpBar(&bar);
    bar.x = 207;
    bar.y = slot * 16 + 16;
    bar.w = 30;
    bar.h = 1;
    bar.barValue = g_BattleMpBarValue[slot] >> 8;
    bar.fillValue = g_BattleMpBarFill[slot] >> 8;
    bar.max = unit->maxMp;
    bar.barMode = g_BattleMpBarModes[slot];
    bar.r = 0;
    bar.g = 255;
    bar.b = 128;
    SysMenuDrawHpMpBar(&bar);
}

// Runs on every VSync: a full bar takes 240 of them to run empty.
void BattleMenuUpdateHpMpBars(void) {
    ActiveCharacterData* units = g_ActiveCharacters;
    s16 i;
    s32 hp;
    s32 mp;

    if (!g_ActiveCharsHPMPInited) {
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleShownHp[i] = units[i].hp << 8;
            g_BattleShownMp[i] = units[i].mp << 8;
        }
        g_ActiveCharsHPMPInited = 1;
    }

    // colour of the full time gauge
    g_AtbBarPulseColor += g_AtbBarPulseStep;
    if (g_AtbBarPulseColor > 176) {
        g_AtbBarPulseStep = -g_AtbBarPulseStep;
    }
    if (g_AtbBarPulseColor < 0) {
        g_AtbBarPulseColor = 0;
        g_AtbBarPulseStep = -g_AtbBarPulseStep;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        // BUG: looks at the first three characters of the savemap, not at the party
        if (Savemap.party[i].char_id != CHAR_EMPTY) {
            hp = units[i].hp << 8;
            if (g_BattleShownHp[i] > hp) {
                g_BattleShownHp[i] -= (units[i].maxHp << 8) / 240;
                if (g_BattleShownHp[i] < hp) {
                    g_BattleShownHp[i] = units[i].hp << 8;
                }
                g_BattleHpBarValue[i] = hp;
                g_BattleHpBarFill[i] = g_BattleShownHp[i];
                g_BattleHpBarModes[i] = 2;
            } else if (g_BattleShownHp[i] < hp) {
                g_BattleShownHp[i] += (units[i].maxHp << 8) / 240;
                if (g_BattleShownHp[i] > hp) {
                    g_BattleShownHp[i] = units[i].hp << 8;
                }
                g_BattleHpBarValue[i] = g_BattleShownHp[i];
                g_BattleHpBarFill[i] = hp;
                g_BattleHpBarModes[i] = 1;
            } else {
                g_BattleHpBarValue[i] = hp;
                g_BattleHpBarFill[i] = hp;
                g_BattleHpBarModes[i] = 0;
            }

            mp = units[i].mp << 8;
            if (g_BattleShownMp[i] > mp) {
                g_BattleShownMp[i] -= (units[i].maxMp << 8) / 240;
                if (g_BattleShownMp[i] < mp) {
                    g_BattleShownMp[i] = units[i].mp << 8;
                }
                g_BattleMpBarValue[i] = mp;
                g_BattleMpBarFill[i] = g_BattleShownMp[i];
                g_BattleMpBarModes[i] = 2;
            } else if (g_BattleShownMp[i] < mp) {
                g_BattleShownMp[i] += (units[i].maxMp << 8) / 240;
                if (g_BattleShownMp[i] > mp) {
                    g_BattleShownMp[i] = units[i].mp << 8;
                }
                g_BattleMpBarValue[i] = g_BattleShownMp[i];
                g_BattleMpBarFill[i] = mp;
                g_BattleMpBarModes[i] = 1;
            } else {
                g_BattleMpBarFill[i] = mp;
                g_BattleMpBarValue[i] = mp;
                g_BattleMpBarModes[i] = 0;
            }
        }
    }
}

static void BattleMenuDrawStatusName(s32 y, s32 status) {
#ifdef BATTLE_LONG_STATUS_NAMES
    SysMenuDraw8widthFont(176, y, g_BattleLongStatusNames[status], TEXT_PURPLE);
#else
    SysMenuDraw8widthFont(176, y, g_BattleStatusNames[status], TEXT_PURPLE);
#endif
}

// Statuses that show in other ways than by their name
#define STATUS_UNNAMED                                                                                                 \
    (STATUS_DEATH | STATUS_NEAR_DEATH | STATUS_FROG | STATUS_SMALL | STATUS_SLOW_NUMB | STATUS_BARRIER |               \
     STATUS_M_BARRIER | STATUS_D_SENTENCE | STATUS_MANIPULATE)

#define NUM_NAMED_STATUSES 27

#ifndef TARGET_STATUS_X
#define TARGET_STATUS_X 91
#define TARGET_CONDITION_X 80
#define TARGET_CONDITION_TITLE_X 80
#endif

// The bottom strip: names, Barrier gauges, HP and MP, Limit and time gauges. A list that covers it hides
// it, and Square brings it out again.
void BattleMenuDrawStatus(void) {
    RECT texWindow;
    s16 i;
    s16 k;
    s16 alive;
    s32 x;
    s32 letter;
    u8 r, g, b;
    ActiveCharacterData* units = g_ActiveCharacters;
    s32* masks = g_BattlePartyShownStatusMasks;
    s32* shown = g_BattleShownStatus;
    s32 bit;
    s32 bit2;

    if (g_BattleTimeStopped) {
        SysMenuDrawTexturedRect(279, 3, 96, 8, 24, 5, 1, 0);
    } else {
        SysMenuDrawTexturedRect(279, 3, 112, 0, 24, 5, 1, 0);
    }
    SysMenuDrawTexturedRect(14, 3, 128, 16, 26, 5, 1, 0);
    SysMenuDrawTexturedRect(144, 3, 80, 0, 16, 5, 1, 0);
    SysMenuDrawTexturedRect(210, 3, 96, 0, 16, 5, 1, 0);
    SysMenuDrawTexturedRect(240, 3, 56, 0, 24, 5, 1, 0);
    SysMenuDrawTexturedRect(93, 3, 56, 8, 38, 5, 1, 0);
    if ((BattleMenuWidgetGetState(WIDGET_ITEM) == WIDGET_STATE_OPEN ||
         BattleMenuWidgetGetState(WIDGET_MAGIC) == WIDGET_STATE_OPEN ||
         BattleMenuWidgetGetState(WIDGET_ENEMY_SKILL) == WIDGET_STATE_OPEN ||
         BattleMenuWidgetGetState(WIDGET_SUMMON) == WIDGET_STATE_OPEN ||
         BattleMenuWidgetGetState(WIDGET_TIFA_SLOTS) == WIDGET_STATE_OPEN ||
         BattleMenuWidgetGetState(WIDGET_CAIT_SITH_SLOTS) == WIDGET_STATE_OPEN) &&
        !(g_Pad0Keys & PAD_SQUARE)) {
        return;
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), NULL);
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] == CHAR_EMPTY) {
            continue;
        }
        // the names of the statuses take turns
        masks[i] &= ~STATUS_UNNAMED;
        if (!(g_BattleMenuFrameCount & 0xF) || !(masks[i] & (bit2 = 1 << shown[i]))) {
            if (masks[i] != 0) {
                do {
                    shown[i] = (shown[i] + 1) % NUM_NAMED_STATUSES;
                    bit = 1 << shown[i];
                } while (!(masks[i] & bit));
            }
        }
        alive = !(g_BattleData.actors[i].displayStatus & STATUS_DEATH);
        BattleMenuDrawPartyHpMpBars(i);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), NULL);
        SysMenuDebugMark(8);
        if (g_ActiveCharacters[i].hp == LUCKY_7777) {
            // lucky sevens
            x = 14;
#ifdef BATTLE_WINDOW_LOCALIZED
            for (k = 0; k < 13; k++) {
#else
            for (k = 0; k < 6; k++) {
#endif
                letter = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name[k];
                if (letter == TEXT_END) {
                    break;
                }
                x = SysMenuDrawSingleLetter(x, i * 16 + 8, ((g_BattleMenuFrameCount >> 3) - k) & 7, letter);
            }
            setRECT(&texWindow, 0, 0, 255, 255);
            SetDrawMode(g_PolyPtr.dr_mode, 0, 1, FONT_TPAGE(FONT_TPAGE_X), &texWindow);
            AddPrim(g_CurrentOT, g_PolyPtr.dr_mode++);
        } else if (BattleMenuWidgetGetState(WIDGET_COMMAND) == WIDGET_STATE_OPEN && g_BattleMenuPartySlot == i &&
                   BattleMenuWidgetGetState(WIDGET_LIMIT) != WIDGET_STATE_OPEN) {
            SysMenuDrawString(14, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name,
                              ((g_BattleMenuFrameCount >> 3) & 1) ? TEXT_GREY : TEXT_WHITE);
        } else {
            SysMenuDrawString(14, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name,
                              alive ? TEXT_WHITE : TEXT_RED);
        }
        if (units[i].atbGauge == ATB_FULL) {
            if (BattleMenuWidgetGetState(WIDGET_COMMAND) == WIDGET_STATE_OPEN && g_BattleMenuPartySlot == i) {
                SysMenuDrawProgressBar(280, i * 16 + 10, units[i].atbGauge >> 11, 6, g_AtbBarPulseColor,
                                       g_AtbBarPulseColor / 2, 0);
            } else {
                SysMenuDrawProgressBar(280, i * 16 + 10, units[i].atbGauge >> 11, 6, 128, 128, 32);
            }
        } else {
            SysMenuDrawProgressBar(280, i * 16 + 10, units[i].atbGauge >> 11, 6, 16, 128, 64);
        }
        SysMenuDrawTexturedRect(277, i * 16 + 9, 16, 0, 40, 10, 1, 0);
        if ((g_BattleData.limitReadyMask >> i) & 1) {
            r = g_BattleLimitBarColors[(g_BattleMenuFrameCount >> 1) & 7].r;
            g = g_BattleLimitBarColors[(g_BattleMenuFrameCount >> 1) & 7].g;
            b = g_BattleLimitBarColors[(g_BattleMenuFrameCount >> 1) & 7].b;
        } else if (masks[i] & STATUS_SADNESS) {
            r = g_BattleLimitBarColors[LIMIT_COLOR_SADNESS].r;
            g = g_BattleLimitBarColors[LIMIT_COLOR_SADNESS].g;
            b = g_BattleLimitBarColors[LIMIT_COLOR_SADNESS].b;
        } else if (masks[i] & STATUS_FURY) {
            r = g_BattleLimitBarColors[LIMIT_COLOR_FURY].r;
            g = g_BattleLimitBarColors[LIMIT_COLOR_FURY].g;
            b = g_BattleLimitBarColors[LIMIT_COLOR_FURY].b;
        } else {
            r = 128;
            g = 32;
            b = 80;
        }
        SysMenuDrawProgressBar(241, i * 16 + 10, units[i].limitGauge >> 11, 6, r, g, b);
        SysMenuDrawTexturedRect(238, i * 16 + 9, 16, 0, 40, 10, 1, 0);
        // the command window hides the columns to the left of the MP, one more with every column of commands
        if (BattleMenuWidgetGetState(WIDGET_COMMAND) != WIDGET_STATE_OPEN || (g_Pad0Keys & PAD_SQUARE)) {
            SysMenuDrawProgressBar(98, i * 16 + 9, units[i].barrierGauge >> 3, 4, 128, 0, 0);
            SysMenuDrawProgressBar(98, i * 16 + 14, units[i].mBarrierGauge >> 3, 4, 128, 64, 0);
            SysMenuDrawTexturedRect(95, i * 16 + 8, 160, 16, 38, 12, 1, 0);
        }
        if (units[g_BattleMenuPartySlot].commandColumns < 2 ||
            BattleMenuWidgetGetState(WIDGET_COMMAND) != WIDGET_STATE_OPEN || (g_Pad0Keys & PAD_SQUARE)) {
            if (alive) {
                SysMenuDrawDigitsWithoutLeadingZeroes(144, i * 16 + 8, g_BattleShownHp[i] >> 8, 4,
                                                      units[i].maxHp / 4 < g_BattleShownHp[i] >> 8 ? TEXT_WHITE
                                                                                                   : TEXT_YELLOW);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes(144, i * 16 + 8, g_BattleShownHp[i] >> 8, 4, TEXT_RED);
            }
            SysMenuDrawTexturedRect(172, i * 16 + 8, 216, 0, 4, 8, 1, 0);
        }
        if (units[g_BattleMenuPartySlot].commandColumns < 3 ||
            BattleMenuWidgetGetState(WIDGET_COMMAND) != WIDGET_STATE_OPEN || (g_Pad0Keys & PAD_SQUARE)) {
#ifdef BATTLE_WINDOW_LOCALIZED
            SysMenuDrawDigitsWithoutLeadingZeroes(176, i * 16 + 8, units[i].maxHp, 4, alive ? TEXT_WHITE : TEXT_RED);
#else
            if (masks[i] == 0) {
                SysMenuDrawDigitsWithoutLeadingZeroes(176, i * 16 + 8, units[i].maxHp, 4,
                                                      alive ? TEXT_WHITE : TEXT_RED);
            } else {
                BattleMenuDrawStatusName(i * 16 + 8, shown[i]);
            }
#endif
        }
        if (alive) {
            SysMenuDrawDigitsWithoutLeadingZeroes(208, i * 16 + 8, g_BattleShownMp[i] >> 8, 4,
                                                  units[i].maxMp / 4 < g_BattleShownMp[i] >> 8 ? TEXT_WHITE
                                                                                               : TEXT_YELLOW);
        } else {
            SysMenuDrawDigitsWithoutLeadingZeroes(208, i * 16 + 8, g_BattleShownMp[i] >> 8, 4, TEXT_RED);
        }
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    }
}

void BattleMenuDrawCommands(MenuTable* tables) {
#ifdef BATTLE_WINDOW_JP
    s32 column;
    s32 row;
    s32 index;
    s32 color;
    s32 id;
    s32 k;
    s32 x;
    const char* name;
    ActiveCharacterData* units = g_ActiveCharacters;

    if (BattleMenuWidgetGetState(WIDGET_ITEM) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_MAGIC) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_ENEMY_SKILL) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_SUMMON) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_TIFA_SLOTS) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_CAIT_SITH_SLOTS) == WIDGET_STATE_OPEN) {
        return;
    }
    for (column = 0; column < units[g_BattleMenuPartySlot].commandColumns; column++) {
        s32 left = column * 44;

        for (row = 0; row < 4; row++) {
            index = column * 4 + row;
            id = units[g_BattleMenuPartySlot].commandMenu[index].id;
            if (id != CMD_NONE) {
                color = (units[g_BattleMenuPartySlot].commandMenu[index].menuOptionFlags & MENU_OPTION_DISABLED)
                            ? TEXT_GREY
                            : TEXT_WHITE;
                if (id == CMD_LIMIT) {
                    // the letters of "Limit" cycle through the colours
                    name = SysKernGetString(STRING_COMMAND, CMD_LIMIT, KERNEL_NAME);
                    for (k = 0; k < 4; k++) {
                        s32 textX = left + 6;

                        SysMenuDrawSingleFontLetter((column ? textX + 8 : textX) + k * 8, row * 12 + 7, name[k],
                                                    ((g_BattleMenuFrameCount >> 1) - k) & 7);
                    }
                } else if (id == CMD_COIN) {
                    if (g_BattleMenuFrameCount & 0x40) {
                        name = SysKernGetString(STRING_COMMAND, CMD_COIN, KERNEL_NAME);
                        x = left + 6;
                        if (column) {
                            x = left + 14;
                        }
                        SysMenuDraw8widthFont(x, row * 12 + 7, name, color);
                    } else {
                        name = SysKernGetString(STRING_COMMAND, CMD_THROW, KERNEL_NAME);
                        x = left + 6;
                        if (column) {
                            x = left + 14;
                        }
                        SysMenuDraw8widthFont(x, row * 12 + 7, name, color);
                    }
                } else {
                    name = SysKernGetString(STRING_COMMAND, id, KERNEL_NAME);
                    x = left + 6;
                    if (column) {
                        x = left + 14;
                    }
                    SysMenuDraw8widthFont(x, row * 12 + 7, name, color);
                }
                if (units[g_BattleMenuPartySlot].commandMenu[index].menuOptionFlags & MENU_OPTION_MULTI_TARGET) {
                    SysMenuDrawTexturedRect(column * 44 + (column ? 46 : 38), row * 12 + 7, 128, 8, 8, 8, 2, 0);
                }
            }
        }
    }
#else
    s32 column;
    s32 row;
    s32 index;
    s32 x;
    s32 color;
    s32 id;
    s32 k;
#ifdef BATTLE_WINDOW_LOCALIZED
    s32 width;
#else
    s32 markX;
#endif
    s32 textX;
    const char* name;
    ActiveCharacterData* units = g_ActiveCharacters;

    if (BattleMenuWidgetGetState(WIDGET_ITEM) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_MAGIC) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_ENEMY_SKILL) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_SUMMON) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_TIFA_SLOTS) == WIDGET_STATE_OPEN ||
        BattleMenuWidgetGetState(WIDGET_CAIT_SITH_SLOTS) == WIDGET_STATE_OPEN) {
        return;
    }
    for (column = 0; column < units[g_BattleMenuPartySlot].commandColumns; column++) {
        s32 left = column * 44;
#ifdef BATTLE_WINDOW_LOCALIZED
        s32 iconX = left + 6;
#endif

        for (row = 0; row < 4; row++) {
#ifndef BATTLE_WINDOW_LOCALIZED
            markX = 0; // not used, but GCC only matches with it set here and below
#endif
            textX = x = left + 6;
            if (column != 0) {
                x = left + 14;
            }
            index = column * 4 + row;
            id = units[g_BattleMenuPartySlot].commandMenu[index].id;
            if (id != CMD_NONE) {
                color = (units[g_BattleMenuPartySlot].commandMenu[index].menuOptionFlags & MENU_OPTION_DISABLED)
                            ? TEXT_GREY
                            : TEXT_WHITE;
                if (id == CMD_LIMIT) {
                    // the letters of "Limit" cycle through the colours
                    name = SysKernGetString(STRING_COMMAND, CMD_LIMIT, KERNEL_NAME);
                    for (k = 0; k < 32; k++) {
                        if (name[k] == TEXT_END) {
                            break;
                        }
                        x = SysMenuDrawSingleLetter(x, row * 12 + 5, ((g_BattleMenuFrameCount >> 1) - k) & 7, name[k]);
                    }
#ifdef BATTLE_WINDOW_LOCALIZED
                    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X), NULL);
#endif
                } else if (id == CMD_COIN) {
                    // Coin and Throw share a place
                    if (g_BattleMenuFrameCount & 0x40) {
                        SysMenuDrawString(column ? left + 14 : textX, row * 12 + 5,
                                          SysKernGetString(STRING_COMMAND, CMD_COIN, KERNEL_NAME), color);
                    } else {
                        SysMenuDrawString(column ? left + 14 : textX, row * 12 + 5,
                                          SysKernGetString(STRING_COMMAND, CMD_THROW, KERNEL_NAME), color);
                    }
                } else {
                    SysMenuDrawString(column ? left + 14 : textX, row * 12 + 5,
                                      SysKernGetString(STRING_COMMAND, id, KERNEL_NAME), color);
#ifdef BATTLE_WINDOW_LOCALIZED
                    width = SysGetSingleStringWidth(SysKernGetString(
                        STRING_COMMAND, units[g_BattleMenuPartySlot].commandMenu[index].id, KERNEL_NAME));
#endif
                }
                if (units[g_BattleMenuPartySlot].commandMenu[index].menuOptionFlags & MENU_OPTION_MULTI_TARGET) {
#ifdef BATTLE_WINDOW_LOCALIZED
                    SysMenuDrawTexturedRect(column ? width + iconX + 6 : iconX + width - 2, row * 12 + 7, 128, 8, 8, 8,
                                            2, 0);
                    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
#else
                    SysMenuDrawTexturedRect(column ? (markX = left + 46) : left + 38, row * 12 + 7, 128, 8, 8, 8, 2, 0);
#endif
                }
            }
        }
    }
#endif // BATTLE_WINDOW_JP
}

void BattleMenuDrawItems(void) {
    MenuScrollbar bar;
    MenuTable* table;
#ifdef BATTLE_WINDOW_LOCALIZED
    s32 rows;
    s16 count;
    s16 scrollY;
    s32 anim;
    s16 topRow;
    s32 index;
    s32 disabled;
    s32 color;
    s16 i;
    BattleItemEntry* items = g_BattleItemList;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM];
    if (g_BattleItemMenuRowCount >= 4) {
        bar.visibleRows = 3;
        bar.totalRows = g_BattleItemMenuRowCount * 2;
        bar.topRow = table->rowOffset;
        setRECT(&bar.track, 307, 3, 10, 50);
        SysMenuDrawScrollbar(&bar);
    }
    rows = 3;
    anim = table->scrollAnimY;
    topRow = table->rowOffset;
    scrollY = (s8)anim * 4;
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        index = topRow + i;
        if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_BATTLE;
        } else {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_THROW;
        }
        color = disabled ? TEXT_GREY : TEXT_WHITE;
        if (items[index].id != ITEM_NONE) {
            s32 iconY = i * 16 + 4;
            s32 y;

            BattleMenuDrawItemIcon(47, anim * 4 + iconY, items[index].id, 0);
            y = i * 16 + 8;
            SysMenuDrawSingleFontLetter(183, anim * 4 + y, FONT_COLON, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(189, anim * 4 + y, items[index].count, 2, color);
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    SysMenuDebugMark(8);
    count = rows;
    for (i = 0; i < count; i++) {
        index = topRow + i;
        if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_BATTLE;
        } else {
            disabled = items[index].restrictionMask & ITEM_RESTRICT_THROW;
        }
        color = disabled ? TEXT_GREY : TEXT_WHITE;
        if (items[index].id != ITEM_NONE) {
            u8* name = SysKernGetString(STRING_ITEM, items[index].id, KERNEL_NAME);
            s32 y = i * 16 + 6;

            SysMenuDrawString(65, scrollY + y, name, color);
        }
    }
#else
    u16 rows;
    s16 first;
    s16 scrollY;
    s32 anim;
    s32 topRow;
    s32 index;
    s32 disabled;
    s32 color;
    s16 i;
    s32 j;
    BattleItemEntry* items = g_BattleItemList;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ITEM];
    if (g_BattleItemMenuRowCount >= 4) {
        bar.visibleRows = 3;
        bar.totalRows = g_BattleItemMenuRowCount;
        bar.topRow = table->rowOffset;
        setRECT(&bar.track, 307, 3, 10, 50);
        SysMenuDrawScrollbar(&bar);
    }
    rows = 3;
    anim = table->scrollAnimY;
    topRow = table->rowOffset;
    scrollY = (s8)anim * 4;
    first = topRow * 2;
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 2; j++) {
            index = j + first + i * 2;
            if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
                disabled = items[index].restrictionMask & ITEM_RESTRICT_BATTLE;
            } else {
                disabled = items[index].restrictionMask & ITEM_RESTRICT_THROW;
            }
            color = disabled ? TEXT_GREY : TEXT_WHITE;
            if (items[index].id != ITEM_NONE) {
                s32 offsetY = anim * 4;
                s32 iconY = i * 16 + 4;
                s32 y = i * 16 + 8;

                BattleMenuDrawItemIcon(j * 154 + 22, offsetY + iconY, items[index].id, 0);
                SysMenuDrawSingleFontLetter(j * 154 + 128, offsetY + y, FONT_COLON, color);
                SysMenuDrawDigitsWithoutLeadingZeroes(j * 154 + 134, offsetY + y, items[index].count, 2, color);
            }
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    SysMenuDebugMark(8);
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 2; j++) {
            // GCC only matches with these copies
            s32 rowIndex = i * 2;
            s32 firstIndex = first;
            s32 offsetY = scrollY;
            s32 y = i * 16 + 6;
            s32 textColor;

            index = j + firstIndex + rowIndex;
            if (g_BattleMenuCursorAction == CURSOR_ACTION_ITEM || g_BattleMenuCursorAction == CURSOR_ACTION_W_ITEM) {
                disabled = items[index].restrictionMask & ITEM_RESTRICT_BATTLE;
            } else {
                disabled = items[index].restrictionMask & ITEM_RESTRICT_THROW;
            }
            color = disabled;
            textColor = color ? TEXT_GREY : TEXT_WHITE;
            if (items[index].id != ITEM_NONE) {
                SysMenuDrawString(j * 154 + 40, offsetY + y,
                                  SysKernGetString(STRING_ITEM, items[index].id, KERNEL_NAME), textColor);
            }
        }
    }
#endif
    BattleMenuSetListClip(WIDGET_ITEM);
}

void BattleMenuDrawLimits(void) {
    RECT texWindow;
    u8* limitIds;
    s32 charId;
    s16 i;

    if (Savemap.partyID[g_BattleMenuLimitSlot] == CHAR_EMPTY) {
        return;
    }
    limitIds = g_ActiveCharacters[g_BattleMenuLimitSlot].limits.limitId;
    SysMenuDebugMark(8);
    for (i = 0; i < g_BattleLimitCount; i++) {
        SysMenuDrawString(8, i * 15 + 10, SysKernGetString(STRING_LIMIT, limitIds[i], KERNEL_NAME), TEXT_WHITE);
    }
    SysMenuDrawTexturedRect(5, 4, 56, 0, 24, 6, 1, 0);
    SysMenuDrawTexturedRect(34, 4, 200, 24, 26, 6, 1, 0);
    charId = g_BattleCharIdToCharId[Savemap.partyID[g_BattleMenuLimitSlot]];
    SysMenuDrawTexturedRect(60, 2, g_BattleLimitLevelDigitU[Savemap.party[charId].limit_level - 1], 16, 8, 8, 1, 0);
    SetTile(&g_BattleLimitTintTiles[g_DbIndex]);
    SetSemiTrans(&g_BattleLimitTintTiles[g_DbIndex], 1);
    setXY0(&g_BattleLimitTintTiles[g_DbIndex], 3, 3);
#ifdef BATTLE_WINDOW_LOCALIZED
    setWH(&g_BattleLimitTintTiles[g_DbIndex], 130, g_BattleLimitTintHeights[g_BattleLimitCount - 1] - 6);
#else
    setWH(&g_BattleLimitTintTiles[g_DbIndex], 101, g_BattleLimitTintHeights[g_BattleLimitCount - 1] - 6);
#endif
    setRGB0(&g_BattleLimitTintTiles[g_DbIndex], 144, 0, 0);
    AddPrim(g_CurrentOT, &g_BattleLimitTintTiles[g_DbIndex]);
    setRECT(&texWindow, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &texWindow);
}

// Words that are kept in unused places among the names of the commands
enum {
    COMMAND_NAME_LEFT = 0,    // "Left": uses that are left
    COMMAND_NAME_ALL = 14,    // "All:"
    COMMAND_NAME_QUADRA = 15, // "4x:"
};

// What the spell under the cursor costs, and how often it can still be cast on all targets or four times.
static void BattleMenuDrawMpCost(s32 x, s32 y, s32 list) {
#ifndef BATTLE_WINDOW_JP
    RECT texWindow;
#endif
    MagicRecord* spells;
    s32 index;

    SysMenuDrawTexturedRect(x + 3, y, 0, 16, 40, 16, 1, 0);
    switch (list) {
    case MP_COST_MAGIC:
        spells = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[MAGIC_START];
        index = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].column +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].row * 3 +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC].rowOffset * 3;
        if (spells[index].id != MAGIC_NONE && spells[index].allAttacksLeft) {
#ifdef BATTLE_WINDOW_JP
            SysMenuDrawTexturedRect(x + 11, y + 42, 120, 16, 8, 10, 7, 0);
#elif defined(BATTLE_WINDOW_LOCALIZED)
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
            SysMenuDrawString(x - 5, y + 39, SysKernGetString(STRING_COMMAND, COMMAND_NAME_ALL, KERNEL_NAME),
                              TEXT_WHITE);
#else
            setRECT(&texWindow, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &texWindow);
            SysMenuDrawString(x - 5, y + 41, SysKernGetString(STRING_COMMAND, COMMAND_NAME_ALL, KERNEL_NAME),
                              TEXT_WHITE);
#endif
        }
        break;
    case MP_COST_SUMMON:
        spells = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[SUMMON_START];
#ifdef BATTLE_WINDOW_LOCALIZED
        index = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].column +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].row +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].rowOffset;
#else
        index = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].column +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].row * 2 +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON].rowOffset * 2;
#endif
#ifdef BATTLE_WINDOW_JP
        if (spells[index].id != MAGIC_NONE && spells[index].allAttacksLeft) {
            SysMenuDraw8widthFont(x + 3, y + 42, SysKernGetString(STRING_COMMAND, COMMAND_NAME_LEFT, KERNEL_NAME),
                                  TEXT_WHITE);
        }
#endif
        break;
    case MP_COST_ENEMY_SKILL:
        spells = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[ENEMY_SKILL_START];
        index = g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].column +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].row * 2 +
                g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL].rowOffset * 2;
        break;
    }
    if (spells[index].id != MAGIC_NONE) {
        if (list != MP_COST_ENEMY_SKILL) {
            if (spells[index].quadraAttacksLeft) {
#ifdef BATTLE_WINDOW_LOCALIZED
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
                SysMenuDrawString(x - 5, y + 28, SysKernGetString(STRING_COMMAND, COMMAND_NAME_QUADRA, KERNEL_NAME),
                                  TEXT_WHITE);
#endif
                if (spells[index].quadraAttacksLeft != SPELL_COUNT_INFINITE) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(x + 19, y + 30, spells[index].quadraAttacksLeft, 2,
                                                          TEXT_WHITE, 0);
                } else {
                    SysMenuDrawTexturedRect(x + 19, y + 30, 144, 96, 16, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 35, y + 30, 120, 8, 8, 8, 7, 0);
#ifndef BATTLE_WINDOW_LOCALIZED
                SysMenuDrawTexturedRect(x + 11, y + 30, 112, 16, 8, 10, 7, 0);
#endif
            }
            if (spells[index].allAttacksLeft) {
                if (spells[index].allAttacksLeft != SPELL_COUNT_INFINITE) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(x + 19, y + 42, spells[index].allAttacksLeft, 2, TEXT_WHITE,
                                                          0);
                } else {
                    SysMenuDrawTexturedRect(x + 19, y + 42, 144, 96, 16, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 35, y + 42, 120, 8, 8, 8, 7, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x, y + 18, spells[index].mpCost, 3, TEXT_WHITE);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 25, y + 18, g_ActiveCharacters[g_BattleMenuPartySlot].mp, 3, TEXT_WHITE);
    SysMenuDrawTexturedRect(x + 21, y + 18, 216, 0, 4, 8, 1, 0);
}

void BattleMenuDrawMagic(void) {
    MenuScrollbar bar;
    s16 scrollY;
    s16 first;
    MenuTable* table;
    MagicRecord* spells;
    s32 rows;
    s32 anim;
    s16 i;
    s32 j;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_MAGIC];
    bar.visibleRows = 3;
    bar.totalRows = NUM_MAGICS / 3;
    bar.topRow = table->rowOffset;
    setRECT(&bar.track, 238, 3, 10, 50);
    spells = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[MAGIC_START];
    SysMenuDrawScrollbar(&bar);
    rows = 3;
    anim = table->scrollAnimY;
    scrollY = (s8)anim * 4;
    first = table->rowOffset * 3;
    SysMenuDebugMark(4);
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 3; j++) {
            // GCC only matches with these copies
            s32 firstIndex = first;
            s32 offsetY = anim * 4;
            s32 rowIndex = i * 3;
            s32 y = i * 16 + 6;
            s32 index = rowIndex + (j + firstIndex);

            if (spells[index].id != MAGIC_NONE) {
#ifdef BATTLE_WINDOW_LOCALIZED
                SysMenuDrawString(j * 78 + 21, offsetY + y,
                                  SysKernGetString(STRING_MAGIC, spells[index].id, KERNEL_NAME),
                                  (spells[index].menuOptionFlags & MENU_OPTION_DISABLED) ? TEXT_GREY : TEXT_WHITE);
#else
                SysMenuDrawString(j * 78 + 24, offsetY + y,
                                  SysKernGetString(STRING_MAGIC, spells[index].id, KERNEL_NAME),
                                  (spells[index].menuOptionFlags & MENU_OPTION_DISABLED) ? TEXT_GREY : TEXT_WHITE);
#endif
            }
        }
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 3; j++) {
            s32 y = i * 16 + 8;
            s32 index = i * 3 + (j + first);

            if (spells[index].id != MAGIC_NONE && (spells[index].menuOptionFlags & MENU_OPTION_MULTI_TARGET)) {
#ifdef BATTLE_WINDOW_LOCALIZED
                SysMenuDrawTexturedRect(j * 78 + 73, scrollY + y, 128, 8, 8, 8, 2, 0);
#else
                SysMenuDrawTexturedRect(j * 78 + 68, scrollY + y, 128, 8, 8, 8, 2, 0);
#endif
            }
        }
    }
    BattleMenuDrawMpCost(264, 0, MP_COST_MAGIC);
    BattleMenuSetListClip(WIDGET_MAGIC);
}

void BattleMenuDrawSummons(void) {
    MenuScrollbar bar;
    MenuTable* table;
    MagicRecord* summons;
    s32 anim;
#ifdef BATTLE_WINDOW_LOCALIZED
    s16 topRow;
    s32 index;
    s16 rows;
    s16 i;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON];
    bar.visibleRows = 3;
    bar.totalRows = NUM_SUMMONS;
    bar.topRow = table->rowOffset;
    setRECT(&bar.track, 238, 3, 10, 50);
    summons = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[SUMMON_START];
    SysMenuDrawScrollbar(&bar);
    anim = table->scrollAnimY;
    topRow = table->rowOffset;
    SysMenuDebugMark(9);
    rows = anim * 4 != 0 ? 4 : 3;
    for (i = 0; i < rows; i++) {
        index = topRow + i;
        if (summons[index].id != MAGIC_NONE) {
            s32 offsetY = anim * 4;
            u8* name = SysKernGetString(STRING_SUMMON, summons[index].id, KERNEL_NAME);
            s32 y = i * 16 + 6;

            SysMenuDrawString(56, offsetY + y, name,
                              (summons[index].menuOptionFlags & MENU_OPTION_DISABLED) ? TEXT_GREY : TEXT_WHITE);
        }
    }
#else
    s32 topRow;
    s32 index;
    s32 j;
    u16 rows;
    s16 i;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_SUMMON];
    bar.visibleRows = 3;
    bar.totalRows = NUM_SUMMONS / 2;
    bar.topRow = table->rowOffset;
    setRECT(&bar.track, 238, 3, 10, 50);
    summons = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[SUMMON_START];
    SysMenuDrawScrollbar(&bar);
    rows = 3;
    anim = table->scrollAnimY;
    topRow = table->rowOffset;
    SysMenuDebugMark(9);
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 2; j++) {
            s32 first = (s16)(topRow * 2);
            s32 offsetY = anim * 4;
            s32 y = i * 16 + 6;

            index = 2; // GCC only matches with the index put together in steps
            index *= i;
            index += j + first;
            if (summons[index].id != MAGIC_NONE) {
                SysMenuDrawString(j * 120 + 24, offsetY + y,
                                  SysKernGetString(STRING_SUMMON, summons[index].id, KERNEL_NAME),
                                  (summons[index].menuOptionFlags & MENU_OPTION_DISABLED) ? TEXT_GREY : TEXT_WHITE);
            }
        }
    }
#endif
    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X), NULL);
    BattleMenuDrawMpCost(264, 0, MP_COST_SUMMON);
    BattleMenuSetListClip(WIDGET_SUMMON);
}

void BattleMenuDrawEnemySkills(void) {
    MenuScrollbar bar;
    MenuTable* table;
    MagicRecord* skills;
    s32 anim;
    s32 topRow;
    s32 index;
    s32 j;
    s32 rows;
    s16 i;

    table = &g_BattleMenuTables[g_BattleMenuPartySlot][BATTLE_TABLE_ENEMY_SKILL];
    bar.visibleRows = 3;
    bar.totalRows = NUM_ENEMY_SKILLS / 2;
    bar.topRow = table->rowOffset;
    setRECT(&bar.track, 238, 3, 10, 50);
    skills = &g_ActiveCharacters[g_BattleMenuPartySlot].enabledMagic[ENEMY_SKILL_START];
    SysMenuDrawScrollbar(&bar);
    anim = table->scrollAnimY;
    topRow = table->rowOffset;
    rows = 3;
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 2; j++) {
            s32 first = (s16)(topRow * 2);
            s32 offsetY = anim * 4;
            s32 y = i * 16 + 6;

            index = 2; // GCC only matches with the index put together in steps
            index *= i;
            index += j + first;
            if (skills[index].id != MAGIC_NONE) {
                SysMenuDrawString(j * 120 + 24, offsetY + y,
                                  SysKernGetString(STRING_ENEMY_SKILL, skills[index].id, KERNEL_NAME),
                                  (skills[index].menuOptionFlags & MENU_OPTION_DISABLED) ? TEXT_GREY : TEXT_WHITE);
            }
        }
    }
    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X), NULL);
    BattleMenuDrawMpCost(264, 0, MP_COST_ENEMY_SKILL);
    BattleMenuSetListClip(WIDGET_ENEMY_SKILL);
}

// The amount to throw, what is left and what the party has, over a drifting background.
void BattleMenuDrawCoin(void) {
    RECT texWindow;

    SysMenuDrawString(10, 6, g_BattleCoinTitleText, TEXT_WHITE);
#ifdef BATTLE_WINDOW_LOCALIZED
    SysMenuDrawString(COIN_LABEL_X, 19, g_BattleCoinAmountText, TEXT_CYAN);
    SysMenuDrawString(COIN_LABEL_X, 31, g_BattleCoinRemainingText, TEXT_CYAN);
    SysMenuDrawString(COIN_LABEL_X, 43, g_BattleCoinHeldText, TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(COIN_VALUE_X, 21, g_BattleCoinAmount, 10, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(COIN_VALUE_X, 33, Savemap.gil - g_BattleCoinAmount, 10, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(COIN_VALUE_X, 45, Savemap.gil, 10, TEXT_WHITE);
#else
    SysMenuDrawDigitsWithoutLeadingZeroes(82, 21, g_BattleCoinAmount, 10, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(82, 33, Savemap.gil - g_BattleCoinAmount, 10, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(82, 45, Savemap.gil, 10, TEXT_WHITE);
    SysMenuDraw8widthFont(32, 21, g_BattleCoinAmountText, TEXT_CYAN);
    SysMenuDraw8widthFont(32, 33, g_BattleCoinRemainingText, TEXT_CYAN);
    SysMenuDraw8widthFont(32, 45, g_BattleCoinHeldText, TEXT_CYAN);
#endif
    setRECT(&texWindow, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &texWindow);
    SetSprt(g_PolyPtr.sprt);
    SetShadeTex(g_PolyPtr.sprt, 1);
    g_PolyPtr.sprt->x0 = 3;
    g_PolyPtr.sprt->y0 = 3;
    g_PolyPtr.sprt->u0 = ((g_BattleMenuFrameCount * 2) & 0x3F) + 3;
    g_PolyPtr.sprt->v0 = 3 - (g_BattleMenuFrameCount & 0x1F);
#ifdef BATTLE_WINDOW_LOCALIZED
    g_PolyPtr.sprt->w = COIN_BACKGROUND_WIDTH;
#else
    g_PolyPtr.sprt->w = 158;
#endif
    g_PolyPtr.sprt->h = 52;
    g_PolyPtr.sprt->clut = GetClut(272, MENU_CLUT_Y);
    AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
    setRECT(&texWindow, 192, 32, 64, 32);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), &texWindow);
}

void BattleMenuDrawTargetStatus(void) {
    MenuHpMpBar bar;
    ActiveCharacterData* units = g_ActiveCharacters;
    s16 i;
    s16 present;
    s32 alive;
    s32 bit;
    s32 bit2;

    SysMenuDebugMark(6);
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            alive = (u16)g_BattleData.actors[i].displayStatus ^ STATUS_DEATH;
            SysMenuDrawString(8, i * 16 + 8, Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].name,
                              (alive & STATUS_DEATH) ? TEXT_WHITE : TEXT_RED);
        }
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            present = g_BattleData.unitPresentMask & (1 << i);
            switch (g_BattleTargetStatusKind) {
            case TARGET_STATUS_HP:
                if (present) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X, i * 16 + 10, g_BattleShownHp[i] >> 8, 4,
                                                          units[i].maxHp / 4 < (g_BattleShownHp[i] >> 8) ? TEXT_WHITE
                                                                                                         : TEXT_YELLOW);
                } else {
                    SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X, i * 16 + 10, g_BattleShownHp[i] >> 8, 4,
                                                          TEXT_RED);
                }
                SysMenuDrawTexturedRect(TARGET_STATUS_X + 28, i * 16 + 10, 216, 0, 4, 8, 1, 0);
                SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X + 32, i * 16 + 10, units[i].maxHp, 4,
                                                      present ? TEXT_WHITE : TEXT_RED);
                bar.x = TARGET_STATUS_X;
                bar.y = i * 16 + 18;
                bar.w = 60;
                bar.h = 1;
                bar.barValue = g_BattleHpBarValue[i] >> 8;
                bar.fillValue = g_BattleHpBarFill[i] >> 8;
                bar.max = units[i].maxHp;
                bar.barMode = g_BattleHpBarModes[i];
                bar.r = 0;
                bar.g = 128;
                bar.b = 255;
                SysMenuDrawHpMpBar(&bar);
                break;
            case TARGET_STATUS_MP:
                if (present) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X, i * 16 + 10, g_BattleShownMp[i] >> 8, 4,
                                                          units[i].maxMp / 4 < (g_BattleShownMp[i] >> 8) ? TEXT_WHITE
                                                                                                         : TEXT_YELLOW);
                } else {
                    SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X, i * 16 + 10, g_BattleShownMp[i] >> 8, 4,
                                                          TEXT_RED);
                }
                SysMenuDrawTexturedRect(TARGET_STATUS_X + 28, i * 16 + 10, 216, 0, 4, 8, 1, 0);
                SysMenuDrawDigitsWithoutLeadingZeroes(TARGET_STATUS_X + 32, i * 16 + 10, units[i].maxMp, 4,
                                                      present ? TEXT_WHITE : TEXT_RED);
                bar.x = TARGET_STATUS_X;
                bar.y = i * 16 + 18;
                bar.w = 60;
                bar.h = 1;
                bar.barValue = g_BattleMpBarValue[i] >> 8;
                bar.fillValue = g_BattleMpBarFill[i] >> 8;
                bar.max = units[i].maxMp;
                bar.barMode = g_BattleMpBarModes[i];
                bar.r = 0;
                bar.g = 255;
                bar.b = 128;
                SysMenuDrawHpMpBar(&bar);
                break;
            case TARGET_STATUS_CONDITION:
                g_BattlePartyShownStatusMasks[i] &= ~STATUS_UNNAMED;
                if (!(g_BattleMenuFrameCount & 0xF) ||
                    !(g_BattlePartyShownStatusMasks[i] & (bit2 = 1 << g_BattleShownStatus[i]))) {
                    if (g_BattlePartyShownStatusMasks[i] != 0) {
                        do {
                            g_BattleShownStatus[i] = (g_BattleShownStatus[i] + 1) % NUM_NAMED_STATUSES;
                            bit = 1 << g_BattleShownStatus[i];
                        } while (!(g_BattlePartyShownStatusMasks[i] & bit));
                    }
                }
                if (g_BattlePartyShownStatusMasks[i] != 0) {
#ifdef BATTLE_LONG_STATUS_NAMES
                    SysMenuDrawString(TARGET_CONDITION_X, i * 16 + 8, g_BattleLongStatusNames[g_BattleShownStatus[i]],
                                      TEXT_PURPLE);
#else
                    SysMenuDrawString(TARGET_CONDITION_X, i * 16 + 8, g_BattleStatusNames[g_BattleShownStatus[i]],
                                      TEXT_PURPLE);
#endif
                }
                break;
            }
        }
    }
    SysMenuDrawTexturedRect(6, 3, 128, 16, 26, 5, 1, 0);
    switch (g_BattleTargetStatusKind) {
    case TARGET_STATUS_HP:
        SysMenuDrawTexturedRect(TARGET_STATUS_X + 4, 3, 80, 0, 16, 5, 1, 0);
        break;
    case TARGET_STATUS_MP:
        SysMenuDrawTexturedRect(TARGET_STATUS_X + 4, 3, 96, 0, 16, 5, 1, 0);
        break;
    case TARGET_STATUS_CONDITION:
        SysMenuDrawTexturedRect(TARGET_CONDITION_TITLE_X, 3, 128, 24, 32, 5, 1, 0);
        break;
    }
}

void BattleMenuDrawManipulate(void) {
    MenuScrollbar bar; // unused, but the original has room for it on the stack
    BattleManipulateAttack* attacks;
    MenuTable* table;
    s32 anim;
    s16 rows;
    s16 i;

    attacks = g_BattleManipulateAttacks[g_BattleManipulatedEnemy];
    table = &g_BattleMenuTables[0][BATTLE_TABLE_MANIPULATE];
    anim = table->scrollAnimY;
    SysMenuDebugMark(9);
    rows = 3;
    if (anim * 4 != 0) {
        rows = 4;
    }
    for (i = 0; i < rows; i++) {
        s32 top = 6; // GCC only matches with the constant in a variable

        SysMenuDrawString(8, anim * 4 + (i * 16 + top),
                          SysKernGetString(STRING_ENEMY_ATTACK, attacks[table->rowOffset + i].attackIndex, KERNEL_NAME),
                          TEXT_WHITE);
    }
    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X), NULL);
    BattleMenuSetListClip(WIDGET_MANIPULATE);
}

void BattleCaitSithSlotsReset(void) {
    s32 i;

    for (i = 0; i < NUM_CAIT_SITH_REELS; i++) {
        g_BattleReelStopped[i] = 0;
    }
    g_BattleReelInputDelay = 10;
    g_BattleReelsStoppedCount = 0;
    g_BattleReelSpeed = 2;
}

s32 BattleCaitSithSlotsGetState(void) {
    if (!g_BattleReelStopped[0]) {
        return REELS_SPINNING;
    }
    if (g_BattleReelsStoppedCount == NUM_CAIT_SITH_REELS) {
        return REELS_STOPPED;
    }
    return REELS_STOPPING;
}

// The first reel stops where the button is pressed. Depending on what it shows and on chance the other two
// may then slip on for up to four symbols until they show the same. Without that luck the third reel does not
// stop on three of a kind.
void BattleMenuDrawCaitSithSlots(void) {
    s32 i;
    s32 j;
    s32 texX;
    s32 texY;
    s32 top;
    s32 scrollY;
    s32 clutY;
    s32 frames;
    s32 x;
    u8 u;
    u8 v;

    x = 108;
    SysMenuDrawReelShade(x, 3, NUM_CAIT_SITH_REELS * 32, 50);
    for (i = 0; i < NUM_CAIT_SITH_REELS; i++) {
        if (!g_BattleReelStopped[i]) {
            g_BattleReelPositions[i]++;
        } else if (g_BattleReelPositions[i] & (g_BattleReelFramesPerSymbol[g_BattleReelSpeed] - 1)) {
            g_BattleReelPositions[i]++;
        } else {
            switch (i) {
            case 1:
                if (g_CaitSithReelsRigged && g_CaitSithReelResults[0] != g_CaitSithReelResults[1] &&
                    g_CaitSithReelNudges[0] != 0) {
                    g_CaitSithReelNudges[0]--;
                    g_BattleReelPositions[1]++;
                }
                break;
            case 2:
                if (g_CaitSithReelsRigged) {
                    if (g_CaitSithReelResults[1] != g_CaitSithReelResults[2] && g_CaitSithReelNudges[1] != 0) {
                        g_CaitSithReelNudges[1]--;
                        g_BattleReelPositions[2]++;
                    }
                } else if (g_CaitSithReelResults[0] == g_CaitSithReelResults[1] &&
                           g_CaitSithReelResults[0] == g_CaitSithReelResults[2]) {
                    g_BattleReelPositions[2]++;
                }
                break;
            }
        }
    }
    switch (g_BattleMenuLimitSlot) {
    case 0:
        texX = 320;
        texY = 0;
        break;
    case 1:
        texX = 320;
        texY = 256;
        break;
    case 2:
        texX = 384;
        texY = 256;
        break;
    }
    for (i = 0; i < NUM_CAIT_SITH_REELS; i++) {
        frames = g_BattleReelFramesPerSymbol[g_BattleReelSpeed];
        x = i * 32 + 108;
        top = (g_BattleReelPositions[i] >> (g_BattleReelSpeed + 1)) & 0xF;
        scrollY = (48 / frames) * (g_BattleReelPositions[i] & (frames - 1));
        for (j = 0; j < 3; j++) {
            u = g_CaitSithSymbolUVs[i][g_CaitSithReels[i][(j - top) & 0xF]].u;
            v = g_CaitSithSymbolUVs[i][g_CaitSithReels[i][(j - top) & 0xF]].v;
            SetPolyFT4(g_PolyPtr.ft4);
            SetShadeTex(g_PolyPtr.ft4, 1);
            g_PolyPtr.ft4->x0 = x;
            g_PolyPtr.ft4->y0 = scrollY + j * 48 - 44;
            g_PolyPtr.ft4->x1 = x + 32;
            g_PolyPtr.ft4->y1 = scrollY + j * 48 - 44;
            g_PolyPtr.ft4->x2 = x;
            g_PolyPtr.ft4->y2 = scrollY + j * 48 + 4;
            g_PolyPtr.ft4->x3 = x + 32;
            g_PolyPtr.ft4->y3 = scrollY + j * 48 + 4;
            g_PolyPtr.ft4->u0 = u;
            g_PolyPtr.ft4->v0 = v;
            g_PolyPtr.ft4->u1 = u + 32;
            g_PolyPtr.ft4->v1 = v;
            g_PolyPtr.ft4->u2 = u;
            g_PolyPtr.ft4->v2 = v + 48;
            g_PolyPtr.ft4->u3 = u + 32;
            g_PolyPtr.ft4->v3 = v + 48;
            clutY = 482;
            if (g_CaitSithReels[i][(j - top) & 0xF] == 0) {
                clutY = 481;
            }
            g_PolyPtr.ft4->clut = GetClut(16, clutY);
            g_PolyPtr.ft4->tpage = GetTPage(0, 2, texX, texY);
            AddPrim(g_CurrentOT, g_PolyPtr.ft4);
            g_PolyPtr.ft4++;
        }
    }
    if (g_BattleReelInputDelay != 0) {
        g_BattleReelInputDelay--;
    }
    if ((g_Pad0KeysPressed & PAD_CIRCLE) && g_BattleReelInputDelay == 0 && !g_SavemapBusy) {
        switch (g_BattleReelsStoppedCount) {
        case 1:
            if (g_CaitSithReelsRigged) {
                g_CaitSithReelNudges[0] = 4;
            }
            break;
        case 2:
            if (g_CaitSithReelsRigged) {
                g_CaitSithReelNudges[1] = 4;
            }
            break;
        }
        if (g_BattleReelsStoppedCount == 0) {
            g_CaitSithReelsRigged = 0;
            switch (g_CaitSithReelResults[0]) {
            case 0:
                if (!(Savemap.time & 0x3F)) {
                    g_CaitSithReelsRigged = 1;
                }
                break;
            case 1:
            case 5:
                if (!(Savemap.time & 1)) {
                    g_CaitSithReelsRigged = 1;
                }
                break;
            case 3:
                if (!(Savemap.time & 3)) {
                    g_CaitSithReelsRigged = 1;
                }
                break;
            case 2:
            case 4:
                g_CaitSithReelsRigged = 1;
                break;
            }
        }
        g_BattleReelStopped[g_BattleReelsStoppedCount] = 1;
        if (g_BattleReelsStoppedCount < NUM_CAIT_SITH_REELS + 1) {
            if (g_BattleReelsStoppedCount == NUM_CAIT_SITH_REELS - 1) {
                BattlePlaySoundSlot3(SOUND_REEL_STOP);
            }
            g_BattleReelsStoppedCount++;
        }
    }
    for (i = 0; i < NUM_CAIT_SITH_REELS; i++) {
        top = g_BattleReelPositions[i] & (g_BattleReelFramesPerSymbol[g_BattleReelSpeed] - 1);
        top = ((g_BattleReelPositions[i] >> (g_BattleReelSpeed + 1)) & 0xF) + (top != 0);
        g_CaitSithReelResults[i] = g_CaitSithReels[i][(1 - top) & 0xF];
    }
    BattleMenuSetListClip(WIDGET_CAIT_SITH_SLOTS);
}

void BattleCaitSithSlotsStoreResult(void) {
    s32 i;
    s32 symbol;

    for (i = 0; i < NUM_CAIT_SITH_REELS; i++) {
        symbol = (1 - ((g_BattleReelPositions[i] >> (g_BattleReelSpeed + 1)) & 0xF)) & 0xF;
        g_BattleData.caitSithRolls[i] = g_CaitSithReels[i][symbol];
    }
}

// One reel for every Limit learned up to the level that is set
void BattleTifaSlotsReset(void) {
    s32 i;
    s32 limitCount;

    for (i = 0; i < NUM_TIFA_REELS; i++) {
        g_BattleReelStopped[i] = 0;
    }
    g_BattleReelInputDelay = 10;
    g_BattleReelSpeed = 2;
    g_BattleReelsStoppedCount = 0;
    switch (Savemap.party[CHAR_TIFA].limit_level) {
    case 1:
        limitCount = 3;
        break;
    case 2:
        limitCount = 6;
        break;
    case 3:
        limitCount = 9;
        break;
    case 4:
        limitCount = 10;
        break;
    }
    g_TifaReelCount = 0;
    for (i = 0; i < limitCount; i++) {
        if ((Savemap.party[CHAR_TIFA].limit_learn >> i) & 1) {
            g_TifaReelIds[g_TifaReelCount] = i;
            g_TifaReelCount++;
        }
    }
}

s32 BattleTifaSlotsGetState(void) {
    if (!g_BattleReelStopped[0]) {
        return REELS_SPINNING;
    }
    if (g_BattleReelsStoppedCount == g_TifaReelCount) {
        return REELS_STOPPED;
    }
    return REELS_STOPPING;
}

void BattleMenuDrawTifaSlots(void) {
    s32 i;
    s32 j;
    s32 left;
    s16 u;

    left = 160 - g_TifaReelCount * 16;
    SysMenuDrawReelShade(left, 3, g_TifaReelCount * 32, 50);
    for (i = 0; i < g_TifaReelCount; i++) {
        for (j = 0; j < 5; j++) {
            switch (g_TifaReels[g_TifaReelIds[i]][(j - g_BattleReelPositions[i] / 4) & 0xF]) {
            case TIFA_REEL_YEAH:
                u = 160;
                break;
            case TIFA_REEL_HIT:
                u = 192;
                break;
            case TIFA_REEL_MISS:
                u = 224;
                break;
            }
            SysMenuDrawTexturedRect(left + i * 32, j * 16 + (s16)((g_BattleReelPositions[i] & 3) * 4 - 12), u, 64, 32,
                                    16, 11, 0);
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), NULL);
    BattleMenuSetListClip(WIDGET_TIFA_SLOTS);
    // a stopped reel goes on to the next whole symbol
    for (i = 0; i < g_TifaReelCount; i++) {
        if (!g_BattleReelStopped[i]) {
            g_BattleReelPositions[i]++;
        } else if (g_BattleReelPositions[i] & 3) {
            g_BattleReelPositions[i]++;
        }
    }
    if (g_BattleReelInputDelay != 0) {
        g_BattleReelInputDelay--;
    }
    if ((g_Pad0KeysPressed & PAD_CIRCLE) && g_BattleReelInputDelay == 0 && !g_SavemapBusy) {
        g_BattleReelStopped[g_BattleReelsStoppedCount] = 1;
        if (g_BattleReelsStoppedCount < g_TifaReelCount) {
            if (++g_BattleReelsStoppedCount == g_TifaReelCount) {
                BattlePlaySoundSlot3(SOUND_REEL_STOP);
            }
        }
    }
}

void BattleTifaSlotsStoreResult(void) {
    s32 i;

    for (i = 0; i < g_TifaReelCount; i++) {
        g_BattleData.tifaReels[i] = g_TifaReels[g_TifaReelIds[i]][(2 - g_BattleReelPositions[i] / 4) & 0xF];
    }
}

void BattleHandicapResetInput(void) {
    g_HandicapInputFlag = 0;
    g_BattleReelInputDelay = 10;
}

// The reels to choose from are in the file loaded to the battle buffer: by seed, symbol and round.
void BattleHandicapLoadReel(void) {
    s32* reels = (s32*)BATTLE_UNPACK_BUFFER;
    s32 i;

    for (i = 0; i < 3; i++) {
        g_HandicapReels[g_HandicapRound * 3 + i] = reels[g_HandicapReelSeed * 21 + i * 7 + g_HandicapRound];
    }
}

s32 BattleHandicapIsReelStopped(void) { return g_HandicapReelStopped[g_HandicapRound]; }

static s32 BattleAbsS32(s32 value) { return value < 0 ? -value : value; }

// Symbol of a handicap reel, `row` symbols below the top of the window
#define HANDICAP_SYMBOL(round, row)                                                                                    \
    g_HandicapReels[(round) * 3 + BattleAbsS32(((row) - g_HandicapReelPositions[round] / 8) % 3)]

void BattleMenuDrawHandicap(void) {
    RECT texWindow;
    s32 i;
    s32 j;
    s32 reelCount;
    s32 left;
    s32 symbol;
    s32 points;
    s32 y;
    s32 scrollY;
    s32 u;
    s32 v;
    s32 top;
    s32 halfWidth;
    u8* text;

    switch (g_HandicapState) {
    case HANDICAP_STATE_MENU:
        Savemap.memory_bank_1[BANK1_ARENA_ROUND] = g_HandicapRound + 1;
        SysMenuDrawString(16, 8, g_HandicapTitleText, TEXT_WHITE);
        SysMenuDrawString(46, 28, g_HandicapOptionsText, TEXT_WHITE);
        points = Savemap.memory_bank_1[BANK1_BATTLE_POINTS] + (Savemap.memory_bank_1[BANK1_BATTLE_POINTS + 1] << 8) +
                 (Savemap.memory_bank_1[BANK1_BATTLE_POINTS + 2] << 16) +
                 (Savemap.memory_bank_1[BANK1_BATTLE_POINTS + 3] << 24);
#ifdef BATTLE_WINDOW_LOCALIZED
        SysMenuDrawString(176, 12, g_HandicapTexts[0], TEXT_CYAN);
#else
        SysMenuDraw8widthFont(208, 12, g_HandicapPointsText, TEXT_CYAN);
#endif
        SysMenuDrawDigitsWithoutLeadingZeroes(240, 28, points, 10, TEXT_WHITE);
        break;
    case HANDICAP_STATE_SPIN:
        // the reels of the earlier rounds stay in view
        reelCount = g_HandicapRound + 1;
        left = 160 - reelCount * 16;
        SysMenuDrawReelShade(left, 3, reelCount * 32, 50);
        for (i = 0; i < reelCount; i++) {
            for (j = 0; j < 4; j++) {
                top = g_HandicapReelPositions[i] / 8 + 1;
                symbol = HANDICAP_ID(g_HandicapReels[i * 3 + BattleAbsS32((j - top) % 3)]);
                y = j * 32;
                u = symbol % 5;
                v = symbol / 5;
                u *= 32;
                v *= 32;
                scrollY = (g_HandicapReelPositions[i] & 7) * 4 - 52;
                y += scrollY;
                SetSprt(g_PolyPtr.sprt);
                SetShadeTex(g_PolyPtr.sprt, 1);
                g_PolyPtr.sprt->x0 = left + i * 32;
                g_PolyPtr.sprt->y0 = y;
                g_PolyPtr.sprt->u0 = u;
                g_PolyPtr.sprt->v0 = v;
                g_PolyPtr.sprt->w = 32;
                g_PolyPtr.sprt->h = 32;
                g_PolyPtr.sprt->clut = GetClut(288, g_HandicapSymbolCluts[symbol] + MENU_CLUT_Y);
                AddPrim(g_CurrentOT, g_PolyPtr.sprt++);
            }
        }
        setRECT(&texWindow, 0, 0, 256, 256);
        // the texture page at (512, 256), 4bpp, subtractive. BUG: texWindow is passed by value
        SysMenuSetDrawMode(0, 1, 0x58, texWindow);
        BattleMenuSetListClip(WIDGET_HANDICAP);
        for (i = 0; i < reelCount; i++) {
            if (!g_HandicapReelStopped[i]) {
                g_HandicapReelPositions[i]++;
            } else if (g_HandicapReelPositions[i] & 7) {
                g_HandicapReelPositions[i]++;
            }
        }
        if (g_BattleReelInputDelay != 0) {
            g_BattleReelInputDelay--;
        }
        if ((g_Pad0KeysPressed & PAD_CIRCLE) && g_BattleReelInputDelay == 0 && !g_SavemapBusy) {
            g_HandicapReelStopped[g_HandicapRound] = 1;
            BattlePlaySoundSlot3(SOUND_REEL_STOP);
        }
        break;
    case HANDICAP_STATE_START:
#ifdef BATTLE_WINDOW_LOCALIZED
        text = g_HandicapTexts[1];
#else
        text = g_HandicapStartText;
#endif
        halfWidth = SysGetSingleStringWidth(text) / 2;
        SysMenuDrawString(160 - halfWidth, 22, text, g_BattleMenuFrameCount & 7);
        break;
    case HANDICAP_STATE_RESULT:
#ifdef BATTLE_WINDOW_LOCALIZED
        SysMenuDrawString(137, 28, g_HandicapLongNames[0], TEXT_WHITE);
        SysMenuDrawString(85, 12, g_HandicapLongNames[HANDICAP_ID(HANDICAP_SYMBOL(g_HandicapRound, 1)) + 1],
                          g_BattleMenuFrameCount & 7);
#else
        SysMenuDrawString(137, 28, g_HandicapNames[0], TEXT_WHITE);
        SysMenuDrawString(85, 12, g_HandicapNames[HANDICAP_ID(HANDICAP_SYMBOL(g_HandicapRound, 1)) + 1],
                          g_BattleMenuFrameCount & 7);
#endif
        break;
    case HANDICAP_STATE_INTRO:
#ifdef BATTLE_WINDOW_LOCALIZED
        text = g_HandicapTexts[2];
#else
        text = g_HandicapIntroText[0];
#endif
        halfWidth = SysGetSingleStringWidth(text) / 2;
        SysMenuDrawString(160 - halfWidth, 12, text, g_BattleMenuFrameCount & 7);
        break;
    case HANDICAP_STATE_DONE:
        break;
    }
}

// BUG: no value with an empty party
static s32 BattleMenuGetLastActivePartyId(void) {
    s32 i;
    s32 id;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            id = Savemap.partyID[i];
        }
    }
    return id;
}

// BUG: no value with an empty party
static s32 BattleMenuGetLastActivePartyIndex(void) {
    s32 i;
    s32 slot;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            slot = i;
        }
    }
    return slot;
}

static s32 BattleMenuIsMateriaColorBanned(u32 handicap, s32 color) {
    s32 banned = 0;

    switch (handicap) {
    case HANDICAP_NO_MAGIC_MATERIA:
        if (color == MATERIA_COLOR_MAGIC) {
            banned = 1;
        }
        break;
    case HANDICAP_NO_SUMMON_MATERIA:
        if (color == MATERIA_COLOR_SUMMON) {
            banned = 1;
        }
        break;
    case HANDICAP_NO_SUPPORT_MATERIA:
        if (color == MATERIA_COLOR_SUPPORT) {
            banned = 1;
        }
        break;
    case HANDICAP_NO_INDEPENDENT_MATERIA:
        if (color == MATERIA_COLOR_INDEPENDENT) {
            banned = 1;
        }
        break;
    case HANDICAP_NO_COMMAND_MATERIA:
        if (color == MATERIA_COLOR_COMMAND) {
            banned = 1;
        }
        break;
    case HANDICAP_NO_MATERIA:
        banned = 1;
        break;
    }
    return banned;
}

static void BattleMenuStripRestrictedMateria(s32 charId, s32 handicap) {
    s32 i;

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (Savemap.party[charId].materia_weapon[i] != MATERIA_EMPTY &&
            BattleMenuIsMateriaColorBanned(handicap, SysMenuGetMateriaColor(Savemap.party[charId].materia_weapon[i]))) {
            Savemap.party[charId].materia_weapon[i] = MATERIA_EMPTY;
        }
        if (Savemap.party[charId].materia_armor[i] != MATERIA_EMPTY &&
            BattleMenuIsMateriaColorBanned(handicap, SysMenuGetMateriaColor(Savemap.party[charId].materia_armor[i]))) {
            Savemap.party[charId].materia_armor[i] = MATERIA_EMPTY;
        }
    }
}

// Called before the next fight: adds the points of the last reel and applies its handicap, to the savemap where
// it can. The ones that change values derived from the equipment and the loss of the Item command are applied again
// for every round so far.
void BattleHandicapApply(void) {
    // GCC only matches with the const
    u8* const savedPoints = &Savemap.memory_bank_1[BANK1_BATTLE_POINTS];
    s32 round;
    s32 points;
    s32 handicap;
    s32 charId;
    s32 slot;
    s32 i;

    round = g_HandicapRound - 1;
    points = savedPoints[0] + (savedPoints[1] << 8) + (savedPoints[2] << 16) + (savedPoints[3] << 24);
    points += HANDICAP_POINTS(HANDICAP_SYMBOL(round, 1));
    savedPoints[0] = points;
    savedPoints[1] = points >> 8;
    savedPoints[2] = points >> 16;
    savedPoints[3] = points >> 24;
    handicap = HANDICAP_ID(HANDICAP_SYMBOL(round, 1));
    charId = BattleMenuGetLastActivePartyId();
    slot = BattleMenuGetLastActivePartyIndex();
    g_BattleStartFXFlags = 0;
    switch (handicap) {
    case HANDICAP_NO_MAGIC_MATERIA:
    case HANDICAP_NO_SUMMON_MATERIA:
    case HANDICAP_NO_SUPPORT_MATERIA:
    case HANDICAP_NO_INDEPENDENT_MATERIA:
    case HANDICAP_NO_COMMAND_MATERIA:
    case HANDICAP_NO_MATERIA:
        BattleMenuStripRestrictedMateria(charId, handicap);
        g_BattleMenuTables[slot][BATTLE_TABLE_COMMAND].column = 0;
        g_BattleMenuTables[slot][BATTLE_TABLE_COMMAND].row = 0;
        break;
    case HANDICAP_NO_ACCESSORY:
        Savemap.party[charId].accessory = ACCESSORY_NONE;
        break;
    case HANDICAP_HALF_DEXTERITY:
        Savemap.party[charId].dexterity >>= 1;
        break;
    case HANDICAP_TIME_DAMAGE:
        Savemap.party[charId].curHP -= SysGetHoursFromSeconds(Savemap.time) * 30;
        break;
    case HANDICAP_LEVEL_DOWN_5:
        Savemap.party[charId].level -= 5;
        break;
    case HANDICAP_LEVEL_DOWN_10:
        Savemap.party[charId].level -= 10;
        break;
    case HANDICAP_HALF_HP:
        Savemap.party[charId].hp_base >>= 1;
        break;
    case HANDICAP_HALF_MP:
        Savemap.party[charId].mp_base >>= 1;
        break;
    case HANDICAP_HALF_HP_MP:
        Savemap.party[charId].hp_base >>= 1;
        Savemap.party[charId].mp_base >>= 1;
        break;
    case HANDICAP_ZERO_MP:
        Savemap.party[charId].curMP = 0;
        break;
    case HANDICAP_HP_RESTORED:
        g_BattleStartFXFlags |= START_FX_RESTORE_HP;
        break;
    case HANDICAP_SMALL:
        g_BattleStartFXFlags |= START_FX_SMALL;
        break;
    case HANDICAP_POISON:
        g_BattleStartFXFlags |= START_FX_POISON;
        break;
    case HANDICAP_FROG:
        g_BattleStartFXFlags |= START_FX_FROG;
        break;
    }
    // unsigned: a value below zero has become a large one
    if (Savemap.party[charId].level > 100 || Savemap.party[charId].level == 0) {
        Savemap.party[charId].level = 1;
    }
    if (Savemap.party[charId].curHP > MAX_HP || Savemap.party[charId].curHP == 0) {
        Savemap.party[charId].curHP = 1;
    }
    SysInitPlayerStatFromEquip(slot);
    SysInitPlayerStatFromMateria((u8)slot);
    for (i = 0; i < g_HandicapRound; i++) {
        handicap = HANDICAP_ID(HANDICAP_SYMBOL(i, 1));
        switch (handicap) {
        case HANDICAP_NO_ITEM_COMMAND:
            g_BattleStartFXFlags |= START_FX_NO_ITEM_COMMAND;
            break;
        case HANDICAP_HALF_DEFENCE:
            g_ActiveCharacters[slot].physDefence >>= 1;
            break;
        case HANDICAP_HALF_ATTACK:
            g_ActiveCharacters[slot].physAttack >>= 1;
            break;
        case HANDICAP_HALF_ATTACK_PERCENT:
            g_ActiveCharacters[slot].weapon.attackPercent >>= 1;
            break;
        }
    }
    g_BattleShownHp[slot] = g_ActiveCharacters[slot].hp << 8;
    g_BattleShownMp[slot] = g_ActiveCharacters[slot].mp << 8;
    g_BattleMenuTables[slot][BATTLE_TABLE_COMMAND].column = 0;
    g_BattleMenuTables[slot][BATTLE_TABLE_COMMAND].row = 0;
}

#ifdef BATTLE_WINDOW_LOCALIZED
s32 BattleOtherPartyPromptAnswerWidth(void) { return SysGetSingleStringWidth(g_OtherPartyPromptTexts[1]); }

void BattleMenuDrawOtherPartyPrompt(void) {
    SysMenuDrawString(16, 8, g_OtherPartyPromptTexts[0], TEXT_WHITE);
    SysMenuDrawString(44, 28, g_OtherPartyPromptTexts[1], TEXT_WHITE);
    SysMenuDrawString(BattleOtherPartyPromptAnswerWidth() + 76, 28, g_OtherPartyPromptTexts[2], TEXT_WHITE);
}
#else
void BattleMenuDrawOtherPartyPrompt(void) {
    SysMenuDrawString(16, 8, g_OtherPartyPromptText[0], TEXT_WHITE);
    SysMenuDrawString(111, 28, g_OtherPartyPromptText[1], TEXT_WHITE);
    SysMenuDrawString(163, 28, g_OtherPartyPromptText[2], TEXT_WHITE);
}
#endif

void BattleMenuSetTargetMask(void) {
    switch (g_BattleTargetMaskType) {
    case TARGET_MASK_IN_REACH:
        g_BattleTargetMask = g_BattleData.shortRangeTargetMask;
        break;
    case TARGET_MASK_ALL:
        g_BattleTargetMask = g_BattleData.longRangeTargetMask;
        break;
    }
}

#define TARGET_IN_MASK(unit) ((g_BattleTargetMask >> (unit)) & 1)

#define NUM_TARGET_UNITS 12    // more than NUM_BATTLE_ACTOR; the last places never hold a target
#define TARGET_SEARCH_STEPS 20 // enough to pass every unit

// Where BattleMenuFindTargetInDirection looks
enum {
    DIRECTION_UP,
    DIRECTION_UP_RIGHT,
    DIRECTION_RIGHT,
    DIRECTION_DOWN_RIGHT,
    DIRECTION_DOWN,
    DIRECTION_DOWN_LEFT,
    DIRECTION_LEFT,
    DIRECTION_UP_LEFT,
};

// Moves on to the next unit that can be a target.
static void BattleMenuNextTarget(s32 mode) {
    s32 i;
    u16 mask = g_BattleTargetMask;

    if (mask == 0) {
        return;
    }
    switch (mode & (TARGET_MODE_PARTY | TARGET_MODE_ENEMY)) {
    case TARGET_MODE_ANY:
        if (g_BattleTargetUnit < START_ENEMY && (mask & ALLY_TEAM_MASK)) {
        party:
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetUnit = (g_BattleTargetUnit + 1) & 3;
                if (TARGET_IN_MASK(g_BattleTargetUnit)) {
                    break;
                }
            }
        } else {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetUnit++;
                if (g_BattleTargetUnit >= NUM_TARGET_UNITS) {
                    g_BattleTargetUnit = START_ENEMY;
                }
                if (TARGET_IN_MASK(g_BattleTargetUnit)) {
                    break;
                }
            }
            if (!TARGET_IN_MASK(g_BattleTargetUnit)) {
                goto party; // no enemy is left: the loop above, as the original has it only once
            }
        }
        break;
    case TARGET_MODE_PARTY:
        if (mask & ALLY_TEAM_MASK) {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetUnit = (g_BattleTargetUnit + 1) & 3;
                if (TARGET_IN_MASK(g_BattleTargetUnit)) {
                    break;
                }
            }
        }
        break;
    case TARGET_MODE_ENEMY:
        if (mask & ~ALLY_TEAM_MASK) {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetUnit++;
                if (g_BattleTargetUnit >= NUM_TARGET_UNITS) {
                    g_BattleTargetUnit = START_ENEMY;
                }
                if (TARGET_IN_MASK(g_BattleTargetUnit)) {
                    break;
                }
            }
        }
        break;
    }
    g_BattleTargetBlinkUnit = g_BattleTargetUnit;
    g_BattleTargetCursorUnit = g_BattleTargetUnit;
}

// BUG: no value for a unit in none of the zones
static s32 BattleMenuFindTargetZone(void) {
    s32 i;

    for (i = 0; i < NUM_ZONES; i++) {
        if ((1 << g_BattleTargetUnit) & g_BattleTargetMask & g_BattleData.unitZoneMask[i]) {
            return i;
        }
    }
    return 0;
}

// Where the target cursor starts. A manipulated enemy aims the other way round.
void BattleMenuInitTarget(void) {
    s32 commandState = BattleMenuWidgetGetState(WIDGET_COMMAND);

    BattleMenuSetTargetMask();
    if (g_BattleMenuTargetFlags & TARGET_MULTIPLE_DEFAULT) {
        if (!(g_BattleMenuTargetFlags & TARGET_ALL_ROWS)) {
            if (commandState == WIDGET_STATE_OPEN) {
                if (!(g_BattleMenuTargetFlags & TARGET_START_ENEMY_ROW)) {
                    g_BattleTargetMode = TARGET_MODE_PARTY;
                    g_BattleTargetUnit = g_BattleMenuPartySlot;
                } else {
                    g_BattleTargetMode = TARGET_MODE_ENEMY;
                    g_BattleTargetUnit = START_ENEMY;
                }
            } else if (g_BattleMenuTargetFlags & TARGET_START_ENEMY_ROW) {
                g_BattleTargetMode = TARGET_MODE_PARTY;
                g_BattleTargetUnit = 0;
            } else {
                g_BattleTargetMode = TARGET_MODE_ENEMY;
                g_BattleTargetUnit = START_ENEMY;
            }
            g_BattleTargetZone = BattleMenuFindTargetZone();
            g_BattleTargetMode |= TARGET_MODE_ALL;
        } else {
            g_BattleTargetMode = TARGET_MODE_ALL;
        }
    } else if (g_BattleMenuTargetFlags & TARGET_START_ENEMY_ROW) {
        if (commandState == WIDGET_STATE_OPEN) {
            if (g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) {
                g_BattleTargetMode = TARGET_MODE_ENEMY;
            } else {
                g_BattleTargetMode = TARGET_MODE_ANY;
            }
            g_BattleTargetUnit = START_ENEMY;
        } else {
            if (g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) {
                g_BattleTargetMode = TARGET_MODE_PARTY;
            } else {
                g_BattleTargetMode = TARGET_MODE_ANY;
            }
            g_BattleTargetUnit = 0;
        }
    } else if (commandState == WIDGET_STATE_OPEN) {
        if (g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) {
            g_BattleTargetMode = TARGET_MODE_PARTY;
        } else {
            g_BattleTargetMode = TARGET_MODE_ANY;
        }
        g_BattleTargetUnit = g_BattleMenuPartySlot;
    } else {
        if (g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) {
            g_BattleTargetMode = TARGET_MODE_ENEMY;
        } else {
            g_BattleTargetMode = TARGET_MODE_ANY;
        }
        g_BattleTargetUnit = g_BattleManipulatedEnemy; // BUG: lacks + START_ENEMY, this is a party member
    }
    if (!TARGET_IN_MASK(g_BattleTargetUnit)) {
        BattleMenuNextTarget(g_BattleTargetMode);
        g_BattleTargetZone = BattleMenuFindTargetZone();
    }
    g_BattleTargetBlinkUnit = g_BattleTargetUnit;
    g_BattleTargetCursorUnit = g_BattleTargetUnit;
}

// The nearest target on that side of the screen from `unit`, or `unit` itself.
static s16 BattleMenuFindTargetInDirection(s16 unit, s16 mode, s16 direction) {
    s16 units[NUM_TARGET_UNITS];
    s16 xs[NUM_TARGET_UNITS];
    s16 ys[NUM_TARGET_UNITS];
    s16 i;
    s16 count;
    s16 x;
    s16 y;
    s16 otherX;
    s16 otherY;
    s16 inDirection;
    s16 minDistance;
    s16 distance;
    s16 nearest;

    count = 0;
    x = g_BattleModelScreenPos[unit].prevX;
    y = g_BattleModelScreenPos[unit].prevY;
    for (i = 0; i < NUM_TARGET_UNITS; i++) {
        if (i == unit) {
            continue;
        }
        if (mode == TARGET_MODE_PARTY && i >= NUM_PARTY) {
            continue;
        }
        if (mode == TARGET_MODE_ENEMY && i < NUM_PARTY) {
            continue;
        }
        if (!TARGET_IN_MASK(i)) {
            continue;
        }
        otherX = g_BattleModelScreenPos[i].prevX;
        otherY = g_BattleModelScreenPos[i].prevY;
        switch (direction) {
        case DIRECTION_UP:
            inDirection = abs(x - otherX) <= abs(y - otherY) && y >= otherY;
            break;
        case DIRECTION_DOWN:
            inDirection = abs(x - otherX) <= abs(y - otherY) && otherY >= y;
            break;
        case DIRECTION_RIGHT:
            inDirection = abs(x - otherX) >= abs(y - otherY) && otherX >= x;
            break;
        case DIRECTION_LEFT:
            inDirection = abs(x - otherX) >= abs(y - otherY) && x >= otherX;
            break;
        case DIRECTION_UP_RIGHT:
            inDirection = y >= otherY && otherX >= x;
            break;
        case DIRECTION_UP_LEFT:
            inDirection = y >= otherY && x >= otherX;
            break;
        case DIRECTION_DOWN_RIGHT:
            inDirection = otherY >= y && otherX >= x;
            break;
        case DIRECTION_DOWN_LEFT:
            inDirection = otherY >= y && x >= otherX;
            break;
        }
        if (inDirection) {
            units[count] = i;
            xs[count] = otherX;
            ys[count] = otherY;
            count++;
        }
    }
    if (count == 0) {
        return unit;
    }
    minDistance = 32000;
    for (i = 0; i < count; i++) {
        distance = (abs(x - xs[i]) + abs(y - ys[i])) >> 1;
        if (distance < minDistance) {
            minDistance = distance;
            nearest = units[i];
        }
    }
    return nearest;
}

// Moves the target cursor with the pad. In a side attack or between two enemy groups Left and Right go from
// one group to the next; L1 and R1 switch between one target and the whole side.
void BattleMenuUpdateTarget(void) {
    u16* pad = &g_Pad0KeysRepeat; // GCC only matches with the pointer
    s32 keys = *pad >> 12;
    s16 direction;
    s32 i;
    u16 mask;

    switch (g_BattleTargetMode) {
    case TARGET_MODE_ALL_PARTY:
        if (g_Pad0KeysRepeat & (PAD_LEFT | PAD_RIGHT)) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            switch (g_BattleData.activeEncounter.setup.type) {
            case SETUP_SIDE_ATTACK:
            case SETUP_SIDE_ATTACK_2:
            case SETUP_SIDE_ATTACK_3:
            case SETUP_SIDE_ATTACK_4:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY)) {
                    if (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) {
                        if (g_Pad0KeysRepeat & PAD_RIGHT) {
                            if (g_BattleTargetZone != 0) {
                                if (g_BattleTargetMask & g_BattleData.unitZoneMask[1]) {
                                    g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                                    g_BattleTargetZone = 1;
                                }
                            } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                                g_BattleTargetZone = 2;
                            }
                        } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                            if (g_BattleTargetZone == 0) {
                                if (g_BattleTargetMask & g_BattleData.unitZoneMask[1]) {
                                    g_BattleTargetZone = 1;
                                    g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                                }
                            } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                                g_BattleTargetZone = 0;
                            }
                        }
                    }
                } else if (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) {
                    if (g_BattleTargetZone == 0) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                            g_BattleTargetZone = 2;
                        }
                    } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                        g_BattleTargetZone = 0;
                    }
                }
                break;
            case SETUP_PINCER:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) &&
                    (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION)) {
                    if (g_Pad0KeysRepeat & PAD_LEFT) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                            g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                            g_BattleTargetZone = 0;
                        }
                    } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                            g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                            g_BattleTargetZone = 2;
                        }
                    }
                }
                break;
            default:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) &&
                    (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION)) {
                    g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                }
                break;
            }
        }
        break;
    case TARGET_MODE_ALL_ENEMIES:
        if (g_Pad0KeysRepeat & (PAD_LEFT | PAD_RIGHT)) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            switch (g_BattleData.activeEncounter.setup.type) {
            case SETUP_SIDE_ATTACK:
            case SETUP_SIDE_ATTACK_2:
            case SETUP_SIDE_ATTACK_3:
            case SETUP_SIDE_ATTACK_4:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) &&
                    (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION)) {
                    if (g_Pad0KeysRepeat & PAD_RIGHT) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                            g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                            g_BattleTargetZone = 0;
                        }
                    } else if (g_Pad0KeysRepeat & PAD_LEFT) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                            g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                            g_BattleTargetZone = 2;
                        }
                    }
                }
                break;
            case SETUP_PINCER:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY)) {
                    if (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) {
                        if (g_Pad0KeysRepeat & PAD_LEFT) {
                            if (g_BattleTargetZone != 0) {
                                if (g_BattleTargetMask & g_BattleData.unitZoneMask[1]) {
                                    g_BattleTargetZone = 1;
                                    g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                                }
                            } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                                g_BattleTargetZone = 2;
                            }
                        } else if (g_Pad0KeysRepeat & PAD_RIGHT) {
                            if (g_BattleTargetZone == 0) {
                                if (g_BattleTargetMask & g_BattleData.unitZoneMask[1]) {
                                    g_BattleTargetZone = 1;
                                    g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                                }
                            } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                                g_BattleTargetZone = 0;
                            }
                        }
                    }
                } else if (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) {
                    if (g_BattleTargetZone == 0) {
                        if (g_BattleTargetMask & g_BattleData.unitZoneMask[2]) {
                            g_BattleTargetZone = 2;
                        }
                    } else if (g_BattleTargetMask & g_BattleData.unitZoneMask[0]) {
                        g_BattleTargetZone = 0;
                    }
                }
                break;
            default:
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY) &&
                    (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION)) {
                    g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                }
                break;
            }
        }
        break;
    }
    switch (g_BattleTargetMode) {
    case TARGET_MODE_ANY:
    case TARGET_MODE_PARTY:
    case TARGET_MODE_ENEMY:
        if (!TARGET_IN_MASK(g_BattleTargetUnit)) {
            BattleMenuNextTarget(g_BattleTargetMode);
        } else if (keys != 0) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            switch (keys) {
            case PAD_UP >> 12:
                direction = DIRECTION_UP;
                break;
            case PAD_DOWN >> 12:
                direction = DIRECTION_DOWN;
                break;
            case PAD_RIGHT >> 12:
                direction = DIRECTION_RIGHT;
                break;
            case PAD_LEFT >> 12:
                direction = DIRECTION_LEFT;
                break;
            case (PAD_UP | PAD_RIGHT) >> 12:
                direction = DIRECTION_UP_RIGHT;
                break;
            case (PAD_UP | PAD_LEFT) >> 12:
                direction = DIRECTION_UP_LEFT;
                break;
            case (PAD_DOWN | PAD_RIGHT) >> 12:
                direction = DIRECTION_DOWN_RIGHT;
                break;
            case (PAD_DOWN | PAD_LEFT) >> 12:
                direction = DIRECTION_DOWN_LEFT;
                break;
            }
            if (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) {
                g_BattleTargetUnit = BattleMenuFindTargetInDirection(g_BattleTargetUnit, g_BattleTargetMode, direction);
            }
        }
        g_BattleTargetCursorUnit = g_BattleTargetUnit;
        break;
    case TARGET_MODE_ALL:
        if (g_BattleTargetMask != 0) {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetBlinkUnit = (u8)(g_BattleTargetBlinkUnit + 1) % NUM_TARGET_UNITS;
                if (TARGET_IN_MASK(g_BattleTargetBlinkUnit)) {
                    break;
                }
            }
            g_BattleTargetCursorUnit = g_BattleTargetBlinkUnit;
            BattleMenuFindTargetZone();
        }
        break;
    case TARGET_MODE_ALL_PARTY:
        mask = g_BattleTargetMask;
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_PINCER:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
        case SETUP_SIDE_ATTACK_4:
            mask &= g_BattleData.unitZoneMask[g_BattleTargetZone];
            break;
        }
        if (mask & ALLY_TEAM_MASK) {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetBlinkUnit = (g_BattleTargetBlinkUnit + 1) & 3;
                if ((mask >> g_BattleTargetBlinkUnit) & 1) {
                    break;
                }
            }
            g_BattleTargetCursorUnit = g_BattleTargetBlinkUnit;
            BattleMenuFindTargetZone();
        }
        break;
    case TARGET_MODE_ALL_ENEMIES:
        mask = g_BattleTargetMask;
        switch (g_BattleData.activeEncounter.setup.type) {
        case SETUP_SIDE_ATTACK:
        case SETUP_PINCER:
        case SETUP_SIDE_ATTACK_2:
        case SETUP_SIDE_ATTACK_3:
        case SETUP_SIDE_ATTACK_4:
            mask &= g_BattleData.unitZoneMask[g_BattleTargetZone];
            break;
        }
        if (mask & ~ALLY_TEAM_MASK) {
            for (i = 0; i < TARGET_SEARCH_STEPS; i++) {
                g_BattleTargetBlinkUnit++;
                if (g_BattleTargetBlinkUnit >= NUM_TARGET_UNITS) {
                    g_BattleTargetBlinkUnit = START_ENEMY;
                }
                if ((mask >> g_BattleTargetBlinkUnit) & 1) {
                    break;
                }
            }
            g_BattleTargetCursorUnit = g_BattleTargetBlinkUnit;
            BattleMenuFindTargetZone();
        }
        break;
    case 8: // not a mode, but the original has the case
        break;
    }
    if (g_Pad0KeysRepeat & (PAD_L1 | PAD_R1)) {
        if ((g_BattleMenuTargetFlags & TARGET_TOGGLE_MULTIPLE) && (g_BattleMenuTargetFlags & TARGET_ENABLE_SELECTION) &&
            !(g_BattleMenuTargetFlags & TARGET_ALL_ROWS)) {
            BattlePlayMenuSound(MENU_SOUND_CURSOR);
            if (g_BattleTargetMode & TARGET_MODE_ALL) {
                g_BattleTargetMode &= ~TARGET_MODE_ALL;
                if (!(g_BattleMenuTargetFlags & TARGET_ONE_ROW_ONLY)) {
                    g_BattleTargetMode = TARGET_MODE_ANY;
                }
            } else {
                g_BattleTargetMode |= TARGET_MODE_ALL;
                if (g_BattleTargetMode == TARGET_MODE_ALL) {
                    if (g_BattleTargetCursorUnit < START_ENEMY) {
                        g_BattleTargetMode = TARGET_MODE_ALL_PARTY;
                    } else {
                        g_BattleTargetMode = TARGET_MODE_ALL_ENEMIES;
                    }
                }
                g_BattleTargetZone = BattleMenuFindTargetZone();
            }
        }
    }
}
