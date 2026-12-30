#ifndef BATTLE_MENU_H
#define BATTLE_MENU_H

// The battle menu: the strip of windows at the bottom of the screen, the lists it opens,
// the target cursor and the message banner. BATINI and BATRES use a few of the names too.
#include <savevars.h>
#include "battle/battle.h"
#include "main/sysmenu.h"

#define BATTLE_SCREEN_WIDTH 320
#define BATTLE_VIEW_HEIGHT 166 // the menu strip starts on this line of each frame buffer
#define BATTLE_MENU_HEIGHT 74
#define BATTLE_MENU_Y(db) ((db) == 0 ? 240 + BATTLE_VIEW_HEIGHT : BATTLE_VIEW_HEIGHT) // strip of the buffer being shown

#define TARGET_CURSOR_WIDTH 24
#define TARGET_CURSOR_HEIGHT 16

// The widgets. One of them at a time takes the input (g_BattleMenuModalWidgetId), any number is drawn.
typedef enum {
    WIDGET_NONE = -1,
    WIDGET_STATUS = 0, // names, HP, MP, gauges; as the modal widget: picking a target
    WIDGET_COMMAND = 1,
    WIDGET_CHANGE = 2,
    WIDGET_DEFEND = 3,
    WIDGET_ENEMY_SKILL = 4,
    WIDGET_ITEM = 5,
    WIDGET_MAGIC = 6,
    WIDGET_SUMMON = 7,
    WIDGET_OTHER_PARTY_PROMPT = 9, // leave the fight to the other party? yes or no
    WIDGET_MANIPULATE = 19,        // attacks of the manipulated enemy
    WIDGET_COIN = 20,
    WIDGET_TARGET_STATUS = 21, // the party's HP, MP or status while an item or a spell is aimed
    WIDGET_ACTION_NAME = 22,
    WIDGET_HELP = 23,
    WIDGET_LIMIT = 24,
    WIDGET_BANNER = 25,
    WIDGET_CAIT_SITH_SLOTS = 26,
    WIDGET_TIFA_SLOTS = 27,
    WIDGET_HANDICAP = 28, // Battle Square: handicap reels between two fights
    NUM_WIDGETS = 32,
} BattleMenuWidgetId;

typedef enum {
    WIDGET_STATE_CLOSED,
    WIDGET_STATE_OPENING,
    WIDGET_STATE_OPEN,
    WIDGET_STATE_CLOSING,
} BattleMenuWidgetState;

// g_BattleTargetMaskType: the units the target cursor can go to
enum {
    TARGET_MASK_IN_REACH,
    TARGET_MASK_ALL,
};

// g_BattleTargetMode: which side the target cursor is on, and whether it takes the whole side
typedef enum {
    TARGET_MODE_ANY = 0,
    TARGET_MODE_PARTY = 1,
    TARGET_MODE_ENEMY = 2,
    TARGET_MODE_ALL = 4, // flag; alone: everybody
    TARGET_MODE_ALL_PARTY = TARGET_MODE_ALL | TARGET_MODE_PARTY,
    TARGET_MODE_ALL_ENEMIES = TARGET_MODE_ALL | TARGET_MODE_ENEMY,
} BattleTargetMode;

// BattleTifaSlotsGetState, BattleCaitSithSlotsGetState
typedef enum {
    REELS_SPINNING,
    REELS_STOPPING,
    REELS_STOPPED,
} BattleReelState;

typedef enum {
    HANDICAP_STATE_MENU, // go on or stop
    HANDICAP_STATE_SPIN,
    HANDICAP_STATE_START, // "start" is shown
    HANDICAP_STATE_RESULT,
    HANDICAP_STATE_DONE,
    HANDICAP_STATE_INTRO,
} BattleHandicapState;

// Handicaps of the Battle Square reels
typedef enum {
    HANDICAP_NO_MAGIC_MATERIA,
    HANDICAP_NO_SUMMON_MATERIA,
    HANDICAP_NO_SUPPORT_MATERIA,
    HANDICAP_NO_INDEPENDENT_MATERIA,
    HANDICAP_NO_COMMAND_MATERIA,
    HANDICAP_NO_MATERIA,
    HANDICAP_NO_ACCESSORY,
    HANDICAP_NO_ITEM_COMMAND,
    HANDICAP_HALF_DEFENCE,
    HANDICAP_HALF_ATTACK,
    HANDICAP_HALF_DEXTERITY,
    HANDICAP_HALF_ATTACK_PERCENT,
    HANDICAP_SMALL,
    HANDICAP_POISON,
    HANDICAP_FROG,
    HANDICAP_TIME_DAMAGE, // 30 HP for every hour played
    HANDICAP_LEVEL_DOWN_5,
    HANDICAP_LEVEL_DOWN_10,
    HANDICAP_HALF_HP,
    HANDICAP_HALF_MP,
    HANDICAP_HALF_HP_MP,
    HANDICAP_ZERO_MP,
    HANDICAP_NONE,
    HANDICAP_HP_RESTORED,
} BattleHandicap;

// g_BattleStartFXFlags
enum {
    START_FX_SMALL = 0x02,
    START_FX_POISON = 0x04,
    START_FX_FROG = 0x08,
    START_FX_RESTORE_HP = 0x10,
    START_FX_NO_ITEM_COMMAND = 0x20,
};

// Savemap.memory_bank_1: Battle Points (four bytes) and the round being played
#define BANK1_BATTLE_POINTS 0x70
#define BANK1_ARENA_ROUND 0x74

// g_BattleTargetStatusKind
enum {
    TARGET_STATUS_HP,
    TARGET_STATUS_MP,
    TARGET_STATUS_CONDITION,
};

// BattleMenuDrawMpCost
enum {
    MP_COST_MAGIC,
    MP_COST_SUMMON,
    MP_COST_ENEMY_SKILL,
};

// Symbols of Tifa's reels, what the attack of the reel does
enum {
    TIFA_REEL_MISS, // it is left out
    TIFA_REEL_HIT,
    TIFA_REEL_YEAH, // a critical hit
};

// BattlePlayMenuSound
enum {
    MENU_SOUND_CURSOR = SFX_MENU_CURSOR_MOVE,
    MENU_SOUND_OPEN = SFX_MENU_CONFIRMED,
    MENU_SOUND_BAD = SFX_MENU_BAD,
    MENU_SOUND_BACK = SFX_MENU_BACK,
};

#define NUM_CAIT_SITH_REELS 3
#define NUM_TIFA_REELS 7 // one per limit break

#define SOUND_REEL_SPIN SFX_SLOT_SPIN
#define SOUND_REEL_STOP SFX_1E3

// Character codes
#define CHAR_DIGIT_0 0x33
#define CHAR_GIL_1 0x0C // katakana "giru"
#define CHAR_GIL_2 0x8A

#define CONFIG_BATTLE_HELP 0x4000 // Savemap.config

typedef struct {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
} BattleMenuBox;

// Geometry of a widget. While it opens, cur is the part that is drawn and offset centres it.
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 offsetX;
    s16 offsetY;
    s16 curW;
    s16 curH;
    s16 boxCount;
    BattleMenuBox boxes[16]; // windows of the frame
    u8* sprites;             // packed, see BattleFrameSpriteKind
} BattleMenuFrame;

// Places in g_BattleMenuTables, the cursor and scroll position of every list
enum {
    BATTLE_TABLE_COMMAND,
    BATTLE_TABLE_ITEM,
    BATTLE_TABLE_MAGIC,
    BATTLE_TABLE_SUMMON,
    BATTLE_TABLE_ENEMY_SKILL,
    BATTLE_TABLE_LIMIT,
    BATTLE_TABLE_COIN,
    BATTLE_TABLE_HANDICAP,
    BATTLE_TABLE_OTHER_PARTY_PROMPT,
    BATTLE_TABLE_MANIPULATE = 31,
    NUM_BATTLE_TABLES,
};

// The sprites of a frame are packed: a count (s16), then for each sprite its kind, palette row, u and v
// (bytes), x and y (s16), and for FRAME_SPRITE_ANY also w and h.
typedef enum {
    FRAME_SPRITE_8,
    FRAME_SPRITE_16,
    FRAME_SPRITE_ANY,
} BattleFrameSpriteKind;

typedef union {
    u8* b;
    s16* h;
} BattleSpriteCursor;

typedef struct {
    u8 u;
    u8 v;
} BattleReelSymbolUV;

// A symbol of the handicap reels: Battle Points in the low 24 bits, BattleHandicap in the high byte
#define HANDICAP_POINTS(symbol) ((symbol) & 0xFFFFFF)
#define HANDICAP_ID(symbol) ((symbol) >> 24)

extern BattleMenuFrame g_BattleMenuFrames[];
u8 g_BattleGilText[4916]; // "Gil" in the translated menus, supplied by main
extern void (*g_BattleMenuWidgetInit[NUM_WIDGETS])(void);
extern void (*g_BattleMenuWidgetUpdate[NUM_WIDGETS])(void);
extern u8 g_BattleWidgetState[NUM_WIDGETS]; // BattleMenuWidgetState
extern s16 g_BattleMenuModalWidgetId;
extern MenuTable g_BattleMenuTables[NUM_PARTY][NUM_BATTLE_TABLES];
extern u8 g_BattleManipulatedEnemy; // enemy slot the manipulate list is for
extern s32 g_BattleCursorMemory;    // config: lists keep their cursor
extern u8 g_BattleMenuOpenSoundPlayed;
extern s16 g_BattleMenuResetPending;
extern s16 g_BattleMenuBusy;
extern DVECTOR g_BattleHandCursorPos;
extern s16 g_BattleLimitCursorHidden;

// The action being put together
extern u8 g_BattleMenuCommandId;       // BattleCommand
extern u8 g_BattleMenuCursorAction;    // BattleCursorAction
extern s16 g_BattleMenuActionId;       // spell, item, ... of the command
extern s16 g_BattleMenuListIndex;      // place of the action in its list
extern s16 g_BattleTargetReturnWidget; // widget to go back to from picking a target

// The target cursor
extern u8 g_BattleTargetMaskType;
extern u8 g_BattleTargetMode;
extern u8 g_BattleTargetUnit;
extern u8 g_BattleTargetBlinkUnit;  // with several targets the cursor goes round them
extern u8 g_BattleTargetCursorUnit; // unit the cursor is drawn on
extern u8 g_BattleTargetZone;
extern s16 g_BattleTargetInvalid;
extern s16 g_BattleTargetStatusKind;

// W-Magic, W-Summon and W-Item share the same two steps.
// The first choice stays in g_WCommandFirst* until the second target
// is confirmed and the menu can queue both actions.
typedef enum {
    W_COMMAND_INACTIVE,
    W_COMMAND_FIRST_PICK,
    W_COMMAND_SECOND_PICK,
} BattleDoubleCommandStep;

extern u8 g_WCommandStep; // BattleDoubleCommandStep
extern u16 g_WCommandFirstActionId;
extern u16 g_WCommandFirstListIndex;
extern u8 g_WCommandFirstTargetMode;
extern u16 g_WCommandFirstTargetMask;
extern u8 g_WCommandFirstTargetUnit;
extern u8 g_WCommandFirstTargetZone;

// Drawing. The menu is redrawn on every VSync into the buffer on screen, so it has its own double buffer.
extern s32 g_BattleMenuDbIndex;
extern s32 g_BattleMenuLastDbIndex; // g_DbIndex the last time
extern volatile s32 g_BattleMenuFrameCount;
s32 g_BattleMenuBufferFlipped;
extern u8 g_BattleSkipScreenClear;
extern u8 g_BattleScreenFadeActive;
extern u8 g_BattleWidgetLayer; // widgets drawn so far, each has five OT entries
extern OT_TYPE g_BattleWidgetOt[][64];
extern OT_TYPE g_TargetCursorOt[][4];
extern DRAWENV g_BattleWidgetDrawEnv;
extern DR_ENV g_BattleWidgetDrEnv;
extern TILE g_BattleWidgetClearTiles[];
extern TILE g_BattleLimitTintTiles[];

// The target cursor is drawn over the finished picture: what is under it is saved and put back.
extern SPRT g_TargetCursorSprts[];
extern SPRT g_TargetCursorSaveSprts[][4];
extern SPRT g_TargetCursorRestoreSprts[];
extern TILE g_TargetCursorTiles[][6];
extern DRAWENV g_TargetCursorDrawEnvs[];
extern DR_ENV g_TargetCursorDrEnvs[];
extern DR_ENV g_TargetCursorSaveDrEnvs[];
extern DR_ENV g_TargetCursorSaveWrapDrEnvs[];
extern DR_ENV g_TargetCursorRestoreDrEnvs[];
extern s16 g_TargetCursorIcon; // 0 = pointing left, 1 = pointing right, 2 = crossed out
extern s32 g_TargetCursorDrawn;
extern s16 g_TargetCursorErase;
extern s32 g_TargetCursorSavedX;
extern s32 g_TargetCursorSavedY;

// Banner
extern u8 g_BattleBannerActive;
extern u16 g_BattleBannerMessageId;
extern s32 g_BattleActionNamePending;
extern s32 g_BattleActionNameCommand;
extern s32 g_BattleActionNameId;
extern const u8* g_BattleBannerText;
extern RECT g_BattleBannerTexWindows[3];
extern BattleSpriteCursor g_BattleBannerSpriteCursor;
extern BattleSpriteCursor g_BattleFrameSpriteCursor;
extern u8 g_BattleEmptyText[];
extern u8 g_BattleAmountText[];
extern u16 g_BattleAmountDivisors[5];

// HP and MP go to their new value step by step; values are << 8
extern s32 g_BattleShownHp[NUM_BATTLE_ACTOR];
extern s32 g_BattleShownMp[NUM_BATTLE_ACTOR];
extern s32 g_BattleHpBarValue[NUM_BATTLE_ACTOR];
extern s32 g_BattleHpBarFill[NUM_BATTLE_ACTOR];
extern s32 g_BattleMpBarValue[NUM_BATTLE_ACTOR];
extern s32 g_BattleMpBarFill[NUM_BATTLE_ACTOR];
extern u8 g_BattleHpBarModes[12]; // MenuHpMpBar.barMode: 0 = still, 1 = rising, 2 = falling
extern u8 g_BattleMpBarModes[12];
extern s16 g_AtbBarPulseColor;
extern s16 g_AtbBarPulseStep;
extern s16 g_ActiveCharsHPMPInited;
extern u16 g_BattleMenuLimitReadyMask;
extern u8 g_BattlePrevLimitReadyMask;
extern s32 g_BattlePartyShownStatusMasks[NUM_PARTY];
extern s32 g_BattleShownStatus[NUM_PARTY]; // status bit whose name is shown now
extern u8 g_BattleStatusNames[][5];
extern LimitGaugeColor g_BattleLimitBarColors[8];
extern s32 g_BattleTimerDivisors[4];

// Command and limit windows
extern u8 g_BattleCommandWindowWidths[]; // by number of columns
extern u8 g_BattleLimitWindowHeights[];
extern u8 g_BattleLimitTintHeights[];
extern u8 g_BattleLimitLevelDigitU[];
extern s16 g_BattleLimitCount;

// Coin
extern u8 g_BattleCoinTitleText[];
extern u8 g_BattleCoinAmountText[];
extern u8 g_BattleCoinRemainingText[];
extern u8 g_BattleCoinHeldText[];

// Reels of Tifa's and Cait Sith's Limits
extern s16 g_BattleReelPositions[];
extern u8 g_BattleReelStopped[10];
extern u8 g_BattleReelsStoppedCount;
extern u8 g_BattleReelInputDelay;
extern u8 g_BattleReelSpeed; // index into g_BattleReelFramesPerSymbol
extern u8 g_BattleReelFramesPerSymbol[];
extern u8 g_CaitSithReels[NUM_CAIT_SITH_REELS][16];
extern BattleReelSymbolUV g_CaitSithSymbolUVs[NUM_CAIT_SITH_REELS][8];
extern u8 g_CaitSithReelsRigged; // the reels slip to three of a kind
extern u8 g_CaitSithReelResults[4];
extern u8 g_CaitSithReelNudges[2]; // symbols reels 2 and 3 may still slip
extern u8 g_TifaReels[][16];
extern u8 g_TifaReelIds[];
extern u8 g_TifaReelCount;

// Battle Square
extern u8 g_HandicapState; // BattleHandicapState
extern u8 g_HandicapRound;
extern u8 g_HandicapReelSeed;
extern u8 g_HandicapFlag;
extern s8 g_HandicapInputFlag;
extern s32 g_HandicapReels[]; // three symbols a round
extern s16 g_HandicapReelPositions[];
extern u8 g_HandicapReelStopped[];
extern u8 g_HandicapSymbolCluts[];
extern u8 g_HandicapTitleText[];
extern u8 g_HandicapOptionsText[];
extern u8 g_HandicapPointsText[];
extern u8 g_HandicapStartText[];
extern u8 g_HandicapIntroText[2][16];
extern u8 g_HandicapNames[][17];
extern u8 g_OtherPartyPromptText[3][20];

// main
void InputUpdateBattleKeyStates(void);
void SysMenuDrawTexturedRect(s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
void SysMenuDraw8widthFont(s32 x, s32 y, const char* text, s32 color);
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 ch, s32 color);
void SysMenuDrawProgressBar(/* s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b */);
void SysMenuDrawReelShade(/* s16 x, s16 y, s16 w, s16 h */);
s32 SysKernGetConditionSubmenu(s32 textType, s32 id);

// battle_turn.c
void BattleVSyncUpdate(void);
void BattleAnswerDialog(s32 isYes);
s16 BattleTurnOrderGetFirst(void);

// battle_sys.c
extern s32 g_BattleEventLogCount;
extern u8 g_BattleVsyncMode;

void BattleInitDisplay(s32 w, s32 h, s32 screenZ, u8 r, u8 g, u8 b);
void BattleEndPause(void);
void BattleMenuInit(void);
s16 BattleMenuWidgetGetState(s16 id);
void BattleMenuWidgetOpen(s16 x, s16 y, s16 id);
void BattleBannerSetActionName(s16 command, s16 id);
void BattleBannerSetMessage(s16 stringId);
void BattleDrawCountdownTimer(OT_TYPE* ot, s32 x, s32 y, s32 seconds);
void BattleHandicapApply(void);

void BattleDrawEnemyMarker(s32 unit);        // retail only
s32 BattleOtherPartyPromptAnswerWidth(void); // translations only

// Functions of the widgets, see g_BattleMenuWidgetInit
void BattleMenuManipulateInit(void);
void BattleMenuManipulateUpdate(void);
void BattleMenuManipulateClose(void);
void BattleMenuNullInit(void);
void BattleMenuNullClose(void);
void BattleMenuNullUpdate(void);
void BattleMenuTargetStatusInit(void);
void BattleMenuTargetStatusUpdate(void);
void BattleMenuTargetStatusClose(void);
void BattleMenuStatusInit(void);
void BattleMenuStatusUpdate(void);
void BattleMenuStatusClose(void);
void BattleMenuCoinInit(void);
void BattleMenuCoinUpdate(void);
void BattleMenuCoinClose(void);
void BattleMenuCommandInit(void);
void BattleMenuCommandUpdate(void);
void BattleMenuCommandClose(void);
void BattleMenuItemInit(void);
void BattleMenuItemUpdate(void);
void BattleMenuItemClose(void);
void BattleMenuMagicInit(void);
void BattleMenuMagicUpdate(void);
void BattleMenuMagicClose(void);
void BattleMenuChangeInit(void);
void BattleMenuChangeUpdate(void);
void BattleMenuChangeClose(void);
void BattleMenuDefendInit(void);
void BattleMenuDefendUpdate(void);
void BattleMenuDefendClose(void);
void BattleMenuSummonInit(void);
void BattleMenuSummonUpdate(void);
void BattleMenuSummonClose(void);
void BattleMenuEnemySkillInit(void);
void BattleMenuEnemySkillUpdate(void);
void BattleMenuEnemySkillClose(void);
void BattleMenuLimitInit(void);
void BattleMenuLimitUpdate(void);
void BattleMenuLimitClose(void);
void BattleMenuTifaSlotsInit(void);
void BattleMenuTifaSlotsUpdate(void);
void BattleMenuTifaSlotsClose(void);
void BattleMenuCaitSithSlotsInit(void);
void BattleMenuCaitSithSlotsUpdate(void);
void BattleMenuCaitSithSlotsClose(void);
void BattleMenuHandicapInit(void);
void BattleMenuHandicapUpdate(void);
void BattleMenuHandicapClose(void);
void BattleMenuOtherPartyPromptInit(void);
void BattleMenuOtherPartyPromptUpdate(void);

#endif
