//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include "game.h"
#include <host/enhancements.h>
#include <savevars.h>
#include "main/main_private.h"
#include "main/overlay.h"
#include "main/cd.h"
#include "menu/menu_overlays.h"
#include "main/main_calls.h"

#define SCREEN_W 364 // the part shown; the draw buffers are 384 wide
#define SCREEN_H 224
// g_MenuSlidePos falls by 3 a frame from SLIDE_START to SLIDE_REST and rises again when the windows leave
#define SLIDE_REST 20   // the windows are in place
#define SLIDE_START 100 // the windows are off the screen
#define ROW_H 56        // party member window of the results
#define SLOT_H 60       // party member in the main menu
#define NOTICE_FRAMES 80
#define MAX_SECONDS 359999 // 99:59:59

// g_NoticeState
enum { NOTICE_NONE, NOTICE_OPENING, NOTICE_SHOWN, NOTICE_CLOSING };

// g_BattleResultState
enum {
    RESULT_EXP,
    RESULT_EXP_TO_REWARDS,
    RESULT_REWARDS,
    RESULT_FADE_OUT,
    RESULT_LAST_FRAME,
    RESULT_END,
};

// g_MainMenuState
enum { MAIN_MENU_END = -1, MAIN_MENU_OPENING, MAIN_MENU_OPEN, MAIN_MENU_CLOSING };

// g_MainMenuTableId: what the cursor of the main menu picks
enum { PICK_MENU, PICK_CHAR, PICK_ORDER };

// g_MenuEntryKinds
enum { ENTRY_NONE, ENTRY_MENU, ENTRY_CHAR_MENU };

#define MENU_ENTRY_ORDER 5
#define MENU_ENTRY_PHS 8

// Rows of the rewards table; the ones between are the items
enum { REWARD_ROW_TAKE_ALL = 0, REWARD_ROW_EXIT = 5 };

// Texts of the battle results screen, from the battle messages of the kernel
enum {
    RESULT_TEXT_EXP_TOTAL = 9,
    RESULT_TEXT_TITLE_EXP = 16,
    RESULT_TEXT_EXP = 19,
    RESULT_TEXT_AP = 20,
    RESULT_TEXT_TITLE_ITEMS = 21,
    RESULT_TEXT_TITLE_GIL = 22,
    RESULT_TEXT_GIL_WON = 24,
    RESULT_TEXT_GIL = 25,
    RESULT_TEXT_TAKE_ALL = 26,
    RESULT_TEXT_EXIT = 27,
    RESULT_TEXT_TAKEN = 28,
    RESULT_TEXT_NO_ITEMS = 29,
    RESULT_TEXT_NEW_LIMIT = 36,
    RESULT_TEXT_NEW_MATERIA = 37,
    RESULT_TEXT_LEVEL = 43,
    RESULT_TEXT_NEXT_LEVEL = 44,
};

// Notices of one party member on the battle results screen
typedef struct {
    u8 level;
    u8 materiaIndex; // next one to check, the weapon's then the armor's
    u8 materiaTimer;
    u8 levelTimer;
    u8 limitIndex; // next one to check
    u8 limitTimer;
} ResultSlot;

u16 g_MenuVisibleMask;
u16 g_MenuLockedMask;
s32 g_MainMenuTableId;
s32 g_MenuPartySlot; // party slot picked for the menu to open
s32 g_OrderSlotPicked;
s32 g_PartyLimitsPending; // the party changed
u8 g_BattleResultDone;
s32 g_MainMenuState;
u8 g_BattleResultFrame;
s16 g_MenuSlideStep;
s16 g_MenuFadeStep;
s32 g_OrderFirstSlot;
u8 g_MateriaMenuVisible;
s32 g_MenuRenderBufferIndex;
s32 g_PartyMenuSelectedMenuId; // row of the main menu, one less than its YamadaOvl
s32 g_PartyMenuPreviousMenuId; // the same
s32 g_PartyMenuListTransitionFactor;

#ifdef MENU_LOCALIZED
#define PARTY_LEVEL_DIGITS 2
#else
#define PARTY_LEVEL_DIGITS 4
#endif

#ifndef RESULT_LEVEL_X
#define RESULT_LEVEL_X 107
#define RESULT_NEXT_X 184
#define MAIN_LIMIT_X 250
#endif
#ifdef MENU_LOCALIZED
#define MAIN_LIMIT_Y 39
#else
#define MAIN_LIMIT_Y 40
#endif

#ifndef RETAIL_MAIN_MENU
// by Labels
u8 g_MenuLabels[][18] = {
    {0x29, 0x54, 0x45, 0x4D, 0xFF} /* "Item" */,
    {0x2D, 0x41, 0x47, 0x49, 0x43, 0xFF} /* "Magic" */,
    {0x2D, 0x41, 0x54, 0x45, 0x52, 0x49, 0x41, 0xFF} /* "Materia" */,
    {0x25, 0x51, 0x55, 0x49, 0x50, 0xFF} /* "Equip" */,
    {0x33, 0x54, 0x41, 0x54, 0x55, 0x53, 0xFF} /* "Status" */,
    {0x2F, 0x52, 0x44, 0x45, 0x52, 0xFF} /* "Order" */,
    {0x2C, 0x49, 0x4D, 0x49, 0x54, 0xFF} /* "Limit" */,
    {0x23, 0x4F, 0x4E, 0x46, 0x49, 0x47, 0xFF} /* "Config" */,
    {0x30, 0x28, 0x33, 0xFF} /* "PHS" */,
    {0x33, 0x41, 0x56, 0x45, 0xFF} /* "Save" */,
    {0x35, 0x53, 0x4F, 0xFF} /* "Uso" */,
    {0x22, 0x45, 0x47, 0x49, 0x4E, 0x4E, 0x45, 0x52, 0xFF} /* "Beginner" */,
    {0x35, 0x53, 0x4F, 0xFF} /* "Uso" */,
    {0x35, 0x53, 0x4F, 0xFF} /* "Uso" */,
    {0x34, 0x49, 0x4D, 0x45, 0xFF} /* "Time" */,
    {0x27, 0x49, 0x4C, 0xFF} /* "Gil" */,
    {0x54, 0x4F, 0x00, 0x54, 0x48, 0x45, 0x00, 0x4E, 0x45, 0x58, 0x54, 0x00, 0x4C, 0x45, 0x56, 0x45, 0x4C, 0xFF} /* "to the next level" */,
    {0x2C, 0x49, 0x4D, 0x49, 0x54, 0x00, 0x4C, 0x45, 0x56, 0x45, 0x4C, 0xFF} /* "Limit level" */,
    {0x34, 0x55, 0x54, 0x4F, 0x52, 0x49, 0x41, 0x4C, 0xFF} /* "Tutorial" */,
    {0x35, 0x4E, 0x44, 0x45, 0x52, 0xFF} /* "Under" */,
    {0x2C, 0x25, 0x36, 0x25, 0x2C, 0x00, 0x35, 0x30, 0xFF} /* "LEVEL UP" */,
    {0x26, 0x55, 0x52, 0x59, 0xFF} /* "Fury" */,
    {0x33, 0x41, 0x44, 0x4E, 0x45, 0x53, 0x53, 0xFF} /* "Sadness" */,
};
#endif
// Unused in the original.
void* g_ItemDataTables[5] = {g_ItemTable, g_WeaponTable, g_ArmorTable, g_AccessoryTable, g_MateriaData};
s32 g_ItemDataSizes[5] = {0xE00, 0x1600, 0x480, 0x200, 0x7D0};
u8 g_NoticeWindowColors[NUM_MENU_COLOR] = {112, 0, 176, 112, 0, 128, 112, 0, 80, 112, 0, 32};
#ifndef HP_LABEL
#define HP_LABEL "ＨＰ"
#define MP_LABEL "ＭＰ"
#endif
#ifndef LEVEL_LABEL
#define LEVEL_LABEL "ＬＶ"
#endif
enum { STAT_LABEL_HP, STAT_LABEL_MP, STAT_LABEL_LV };
u8 g_PartyStatLabels[][8] = {
    {0xBB, 0xC3, TEXT_END}, // HP, in the narrow font
    {0xC0, 0xC3, TEXT_END}, // MP
    {0xBF, 0xC9, TEXT_END}, // LV
};
static void SysMenuInitInput(void);
static void SysMenuDrawMainMenu(s32 frame);

// by YamadaOvl; the main menu does not open the ones from YAMA_NAMEMENU on, their entries only fill the tables
static void OpenFormMenu(void) { FORMMENU_Init(0); }
static void OpenSaveMenu(void) { SAVEMENU_Init(0); }
void (*g_MenuInitFuncs[21])(void) = {
    SysMenuInitInput,
    ITEMMENU_Init,
    MGICMENU_Init,
    MATERIA_Init,
    EQIPMENU_Init,
    STATMENU_Init,
    CHNGMENU_Init,
    LIMTMENU_Init,
    CNFGMENU_Init,
    OpenFormMenu,
    OpenSaveMenu,
    PATYMENU_Init,
    BGINMENU_Init,
    LIMTMENU_Init,
    ITEMMENU_Init,
    EQIPMENU_Init,
    ITEMMENU_Init,
    ITEMMENU_Init,
    ITEMMENU_Init,
    ITEMMENU_Init,
    ITEMMENU_Init,
};
void (*g_MenuFuncs[21])(s32 frame) = {
    (void (*)(s32))SysMenuDrawMainMenu,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))MGICMENU_Main,
    (void (*)(s32))MATERIA_Update,
    (void (*)(s32))EQIPMENU_Update,
    (void (*)(s32))STATMENU_Main,
    (void (*)(s32))CHNGMENU_Main,
    (void (*)(s32))LIMTMENU_Update,
    (void (*)(s32))CNFGMENU_Main,
    (void (*)(s32))FORMMENU_Update,
    (void (*)(s32))SAVEMENU_HandleSave,
    (void (*)(s32))PATYMENU_Main,
    (void (*)(s32))BGINMENU_Main,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))EQIPMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
    (void (*)(s32))ITEMMENU_Update,
};
// YamadaOvl of each entry of the main menu
u8 g_MenuEntryIds[12] = {
    YAMA_ITEMMENU, YAMA_MGICMENU, YAMA_EQIPMENU_MATERIA, YAMA_EQIPMENU_EQUIP, YAMA_STATMENU, YAMA_CHNGMENU,
    YAMA_LIMTMENU, YAMA_CNFGMENU, YAMA_FORMMENU,         YAMA_SAVEMENU,       YAMA_PATYMENU,
};
u8 g_MenuEntryKinds[20] = {
    ENTRY_MENU,      ENTRY_CHAR_MENU, ENTRY_CHAR_MENU, ENTRY_CHAR_MENU, ENTRY_CHAR_MENU, ENTRY_MENU,
    ENTRY_CHAR_MENU, ENTRY_MENU,      ENTRY_MENU,      ENTRY_MENU,      ENTRY_MENU,      ENTRY_MENU,
};
u8 g_RewardCursorY[] = {62, 83, 202}; // take all, items, exit
s32 g_ClockUnits[6] = {36000, 3600, 600, 60, 10, 1};
LimitGaugeColor g_LimitBarColors[8] = {LIMIT_GAUGE_COLORS};
u8 g_MateriaRanks[92] = {MATERIA_RANKS};
s32 g_LevelSnapshotCharIds[8] = {
    CHAR_CLOUD, CHAR_BARRET, CHAR_TIFA, CHAR_RED, CHAR_YUFFIE, CHAR_CAITSITH, CHAR_VINCENT, CHAR_CID,
};
u8 g_MateriaColors[] = {
    MATERIA_COLOR_INDEPENDENT, MATERIA_COLOR_SUPPORT, MATERIA_COLOR_COMMAND, MATERIA_COLOR_MAGIC, MATERIA_COLOR_SUMMON,
    0, 0, 0,
};
u8 g_MateriaColorIndexes[16] = {0, 0, 2, 2, 0, 1, 2, 2, 2, 3, 3, 4, 4, 0, 0, 0};
s32 g_MemcardInitialized = 0;
s32 g_PrevMenuId = 0; // YamadaOvl
s32 g_MenuId = 0;     // YamadaOvl
s16 g_BattleResultState = 0;
u8 g_BattleResultCounting = 0; // a button was pressed, the exp and AP run
u8 g_NoticeState = 0;
u8 g_NoticeColor = TEXT_RED;
s32 g_NoticeTimer = 0;
u8 g_NoticeHasPosition = 0; // else it is centred
u8 g_NoticeFrame = 0;       // of the opening and closing
s16 g_NoticeX = 180;
s16 g_NoticeY = 104;
u8* g_MenuOvlDst = PSX_RAM(0x801D0000);
s32 g_MenuListHeight = 132;
s32 g_MenuGridSelected = -1; // unused in the original
MenuListState g_PartyMenuListState = MENU_LIST_OPEN;

static s32 g_RewardMenuHasItems;
static OT_TYPE* g_MenuOT;
static s16 g_MenuSlidePos;
static s16 g_MenuFadeLevel;
static s16 g_BattleResultStarted;
static u8 g_BattleResultFadingIn;
static u8* g_NoticeText;
static u8 g_ObtainedMateriaCount;
static u8 g_ShownMateriaId;
static u8 g_ShownMateriaCount;
static u8 g_ShownMateriaTimer;
static s32 g_MenuListReturnFrame;
static TILE g_MenuFadeTiles[5];
static OT_TYPE g_BattleResultOTs[2][20];
static MenuTable g_RewardMenuTable;
static u8 g_ObtainedMateria[48];
static ResultSlot g_ResultSlots[NUM_PARTY];
static OT_TYPE g_MenuOrderingTables[2][20];

void SysMenuNop(void) {}

u8 SysMenuIsWindowActive(void) { return g_NoticeState; }

// Shows a line of text in a small window over the menu
void SysMenuRequestAddWindow(const char* text, s32 palette) {
    g_NoticeState = NOTICE_OPENING;
    g_NoticeColor = palette;
#ifdef RETAIL_PAL
    // English PAL only; DE, FR, and ES use 40 frames.
    g_NoticeTimer = 50;
#else
    g_NoticeTimer = 40;
#endif
    g_NoticeText = text;
    g_NoticeFrame = 1;
}

void SysMenuSetPosAddWindow(s16 enabled, s16 x, s16 y) {
    g_NoticeHasPosition = enabled;
    if (enabled) {
        g_NoticeX = x;
        g_NoticeY = y;
    } else {
        g_NoticeState = NOTICE_NONE;
    }
}

void SysMenuDrawAddWindow(void) {
    MenuRect rect;
    s32 x;
    s32 y;
    s32 textWidth;
    s32 w;
    u32 h;

    if (g_NoticeState == NOTICE_NONE) {
        return;
    }
    textWidth = SysGetSingleStringWidth(g_NoticeText);
    switch (g_NoticeState) {
    case NOTICE_OPENING:
        w = textWidth / 3 * g_NoticeFrame;
        h = g_NoticeFrame * 8;
        if (g_NoticeHasPosition == 0) {
            x = 180;
            y = 104;
            SysMenuSetWindowRect(&rect, x - w / 2, y - h / 2, w, h);
        } else {
            x = g_NoticeX;
            y = g_NoticeY;
            SysMenuSetWindowRect(&rect, x + (textWidth + 16) / 2 - w / 2, y + 12 - h / 2, w, h);
        }
        g_NoticeFrame++;
        if (g_NoticeFrame == 3) {
            g_NoticeFrame = 2;
            g_NoticeState = NOTICE_SHOWN;
        }
        break;
    case NOTICE_SHOWN:
        if (g_NoticeHasPosition == 0) {
            x = 180;
            SysMenuDrawString(x - textWidth / 2, 98, g_NoticeText, g_NoticeColor);
            SysMenuSetWindowRect(&rect, x - textWidth / 2 - 8, 92, textWidth + 16, 24);
        } else {
            x = g_NoticeX;
            y = g_NoticeY;
            SysMenuDrawString(x + 8, y + 6, g_NoticeText, g_NoticeColor);
            SysMenuSetWindowRect(&rect, x, y, textWidth + 16, 24);
        }
        if (g_NoticeTimer != 0) {
            g_NoticeTimer--;
        }
        if (g_NoticeTimer < 20 && SystemCdromReadChain() == CDOP_IDLE) {
            if ((g_NoticeHasPosition == 0 && g_NoticeTimer == 0) || InputReadPad0Raw() != 0) {
                g_NoticeState = NOTICE_CLOSING;
            }
        }
        break;
    case NOTICE_CLOSING:
        w = textWidth / 3 * g_NoticeFrame;
        h = g_NoticeFrame * 8;
        if (g_NoticeHasPosition == 0) {
            x = 180;
            y = 104;
            SysMenuSetWindowRect(&rect, x - w / 2, y - h / 2, w, h);
        } else {
            x = g_NoticeX;
            y = g_NoticeY;
            SysMenuSetWindowRect(&rect, x + (textWidth + 16) / 2 - w / 2, y + 12 - h / 2, w, h);
        }
        g_NoticeFrame--;
        if (g_NoticeFrame == 0) {
            g_NoticeState = NOTICE_NONE;
        }
        break;
    }
    SysMenuStoreWindowColor();
    MENU_SetWindowColors(g_NoticeWindowColors);
    SysMenuDrawWindow(&rect);
    SysMenuRestoreWindowColor();
}

static void SysMenuSound(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundId;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

static void SysMenuPlaySoundSlot2(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

static void SysMenuPlaySoundSlot1(u16 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT1;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

static void SysMenuNop2(void) {} // unused in the original

u16 SysMenuGetInventoryRestrictionMask(s32 itemId) {
    if (itemId < INV_TYPE_ITEM_END) {
        return g_ItemTable[itemId].restrictionMask;
    }
    if (itemId < INV_TYPE_WEAPON_END) {
        return g_WeaponTable[itemId - INV_TYPE_WEAPON_START].restrictionMask;
    }
    if (itemId < INV_TYPE_ARMOR_END) {
        return g_ArmorTable[itemId - INV_TYPE_ARMOR_START].restrictionMask;
    }
    return g_AccessoryTable[itemId - INV_TYPE_ACCESSORY_START].restrictionMask;
}

// The id goes through the table twice, which does no harm: 0 to 8 stay as they are
s32 SysGetPlayerBaseAttackDefense(s32 partyId, s32 kind) {
    s32 value = 0;
    s32 charId;

    charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];
    switch (kind) {
    case EQUIP_ATTACK:
        value = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[charId]].weapon].attack;
        break;
    case EQUIP_DEFENCE:
        value = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[charId]].armor].defense;
        break;
    case EQUIP_MAGIC_ATTACK:
        value = 0;
        break;
    case EQUIP_MAGIC_DEFENCE:
        value = 0;
        break;
    }
    return value;
}

static void SysAddStats(s32 partyId, s32 statId, u8 amount) {
    switch (statId) {
    case STAT_STRENGTH:
        g_ActiveCharacters[partyId].strength += amount;
        break;
    case STAT_VITALITY:
        g_ActiveCharacters[partyId].vitality += amount;
        break;
    case STAT_MAGIC:
        g_ActiveCharacters[partyId].magic += amount;
        break;
    case STAT_SPIRIT:
        g_ActiveCharacters[partyId].spirit += amount;
        break;
    case STAT_DEXTERITY:
        g_ActiveCharacters[partyId].dexterity += amount;
        break;
    case STAT_LUCK:
        g_ActiveCharacters[partyId].luck += amount;
        break;
    }
}

// Values of ArmorRecord.elementalEffect and AccessoryRecord.elementalEffect
enum { ELEMENT_ABSORB, ELEMENT_NULLIFY, ELEMENT_HALVE };

static void SysAddElementalDefense(s32 partyId, s32 effect, u16 mask) {
    switch (effect) {
    case ELEMENT_ABSORB:
        g_ActiveCharacters[partyId].absorbedElements |= mask;
        break;
    case ELEMENT_NULLIFY:
        g_ActiveCharacters[partyId].nullifiedElements |= mask;
        break;
    case ELEMENT_HALVE:
        g_ActiveCharacters[partyId].halvedElements |= mask;
        break;
    }
}

static void SysAddAttackType(s32 partyId, u16 elements) {
    g_ActiveCharacters[partyId].physicalAttackElements |= elements;
}

// Original bug: ids from 32 on do not fit in the mask, the shift takes 32 to 64 as 0 to 31 and 0
static void SysAddStatusAttackBit(s32 partyId, s32 statusId) {
    if (statusId <= 64) {
        g_ActiveCharacters[partyId].physicalAttackStatuses |= 1 << statusId;
    }
}

// The same bug
static void SysAddStatusProtectBit(s32 partyId, s32 statusId) {
    if (statusId <= 64) {
        g_ActiveCharacters[partyId].immuneStatuses |= 1 << statusId;
    }
}

static void SysAddStatusProtect(s32 partyId, s32 statusMask) {
    g_ActiveCharacters[partyId].immuneStatuses |= statusMask;
}

// The save is indexed by character, equipment bonuses by current party slot.
#define EQUIPPED_STAT(id, slot, stat) \
    ((Savemap.party[id].stat + Savemap.party[id].stat##_bonus) + g_ActiveCharacters[slot].stat)

void SysInitPlayerStatFromEquip(s32 partySlot) {
    ArmorRecord* armor;
    AccessoryRecord* accessory;
    s32 charId;
    s32 i;
    s32 strength;
    s32 dexterity;
    s32 vitality;
    s32 spirit;
    s32 magic;
    s32 luck;

    if (Savemap.partyID[partySlot] == CHAR_EMPTY) {
        return;
    }

    charId = g_BattleCharIdToCharId[Savemap.partyID[partySlot]];

    g_ActiveCharacters[partySlot].physicalAttackElements = 0;
    g_ActiveCharacters[partySlot].halvedElements = 0;
    g_ActiveCharacters[partySlot].nullifiedElements = 0;
    g_ActiveCharacters[partySlot].absorbedElements = 0;
    g_ActiveCharacters[partySlot].physicalAttackStatuses = 0;
    g_ActiveCharacters[partySlot].immuneStatuses = 0;
    g_ActiveCharacters[partySlot].weapon = g_WeaponTable[Savemap.party[charId].weapon];
    g_ActiveCharacters[partySlot].hp = Savemap.party[charId].curHP;
    g_ActiveCharacters[partySlot].mp = Savemap.party[charId].curMP;
    g_ActiveCharacters[partySlot].maxHp = Savemap.party[charId].hp_base;
    g_ActiveCharacters[partySlot].maxMp = Savemap.party[charId].mp_base;
    // SysAddStats accumulates equipment bonuses in byte fields. The wider
    // totals below then include the base stats and permanent Source bonuses.
    g_ActiveCharacters[partySlot].strength = 0;
    g_ActiveCharacters[partySlot].dexterity = 0;
    g_ActiveCharacters[partySlot].vitality = 0;
    g_ActiveCharacters[partySlot].spirit = 0;
    g_ActiveCharacters[partySlot].magic = 0;
    g_ActiveCharacters[partySlot].luck = 0;

    for (i = 0; i < LEN(g_ActiveCharacters[partySlot].weapon.statBonusId); i++) {
        SysAddStats(partySlot, g_ActiveCharacters[partySlot].weapon.statBonusId[i],
                    g_ActiveCharacters[partySlot].weapon.statBonusValue[i]);
    }
    SysAddAttackType(partySlot, g_ActiveCharacters[partySlot].weapon.attackElement);
    SysAddStatusAttackBit(partySlot, g_ActiveCharacters[partySlot].weapon.statusAttack);

    armor = SysGetArmorAddressById(Savemap.party[charId].armor);
    for (i = 0; i < LEN(armor->statBonusId); i++) {
        SysAddStats(partySlot, armor->statBonusId[i], armor->statBonusValue[i]);
    }
    SysAddElementalDefense(partySlot, armor->elementalEffect, armor->elementalMask);
    SysAddStatusProtectBit(partySlot, armor->statusDefense);

    if (Savemap.party[charId].accessory != ACCESSORY_NONE) {
        accessory = SysGetAccessoryAddressById(Savemap.party[charId].accessory);
        for (i = 0; i < LEN(accessory->statBonusId); i++) {
            SysAddStats(partySlot, accessory->statBonusId[i], accessory->statBonusValue[i]);
        }
        SysAddElementalDefense(partySlot, accessory->elementalEffect, accessory->elementalMask);
        SysAddStatusProtect(partySlot, accessory->statusProtect);
    }

    strength = EQUIPPED_STAT(charId, partySlot, strength);
    dexterity = EQUIPPED_STAT(charId, partySlot, dexterity);
    vitality = EQUIPPED_STAT(charId, partySlot, vitality);
    spirit = EQUIPPED_STAT(charId, partySlot, spirit);
    magic = EQUIPPED_STAT(charId, partySlot, magic);
    luck = EQUIPPED_STAT(charId, partySlot, luck);

    if ((Savemap.party[charId].accessory + INV_TYPE_ACCESSORY_START) == ITEM_CURSE_RING) {
        // The ring adds these on top of its two ordinary accessory bonuses.
        strength += 15;
        dexterity += 15;
        vitality += 15;
        spirit += 15;
        magic += 15;
        luck += 10;
    }

    // Cap these totals before SysInitPlayerStatFromMateria applies percentages.
    if (strength > STAT_MAX) {
        strength = STAT_MAX;
    }
    if (dexterity > STAT_MAX) {
        dexterity = STAT_MAX;
    }
    if (vitality > STAT_MAX) {
        vitality = STAT_MAX;
    }
    if (spirit > STAT_MAX) {
        spirit = STAT_MAX;
    }
    if (magic > STAT_MAX) {
        magic = STAT_MAX;
    }
    if (luck > STAT_MAX) {
        luck = STAT_MAX;
    }

    g_ActiveCharacters[partySlot].strength = strength;
    g_ActiveCharacters[partySlot].dexterity = dexterity;
    g_ActiveCharacters[partySlot].vitality = vitality;
    g_ActiveCharacters[partySlot].spirit = spirit;
    g_ActiveCharacters[partySlot].magic = magic;
    g_ActiveCharacters[partySlot].luck = luck;
}

#undef EQUIPPED_STAT

// Draws the status block of a character: name, level, HP and MP with their bars, and the
// Fury and Sadness tags. Low values are yellow, the name and the numbers are red when the character is down
void SysMenuDrawCharStatus(s32 x, s32 y, s32 charId) {
    RECT tw;
    MenuHpMpBar bar;
    s32 dead;
    s32 hpColor;
    s32 mpColor;

    bar.x = x + 18;
    bar.y = y + 31;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = Savemap.party[charId].curHP;
    bar.fillValue = Savemap.party[charId].curHP;
    bar.max = Savemap.party[charId].hp_max;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 128;
    bar.b = 255;
    SysMenuDrawHpMpBar(&bar);
    bar.x = x + 18;
    bar.y = y + 41;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = Savemap.party[charId].curMP;
    bar.fillValue = Savemap.party[charId].curMP;
    bar.max = Savemap.party[charId].mp_max;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 255;
    bar.b = 128;
    SysMenuDrawHpMpBar(&bar);
    hpColor = TEXT_YELLOW;
    dead = Savemap.party[charId].curHP == 0;
    if (Savemap.party[charId].hp_max / 4 < Savemap.party[charId].curHP) {
        hpColor = TEXT_WHITE;
    }
    mpColor = TEXT_YELLOW;
    if (Savemap.party[charId].mp_max / 4 < Savemap.party[charId].curMP) {
        mpColor = TEXT_WHITE;
    }
#ifdef MENU_LOCALIZED
    if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
        SysMenuDrawString(x + 36, y + 11, g_MenuLabels[LABEL_SADNESS], TEXT_PURPLE);
    }
    if (Savemap.party[charId].status_flags & STATUS_FURY) {
        SysMenuDrawString(x + 36, y + 11, g_MenuLabels[LABEL_FURY], TEXT_PURPLE);
    }
#endif
    SysMenuDrawString(x, y, Savemap.party[charId].name, dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 13, g_PartyStatLabels[STAT_LABEL_LV], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 13, Savemap.party[charId].level, PARTY_LEVEL_DIGITS,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 24, g_PartyStatLabels[STAT_LABEL_HP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 23, Savemap.party[charId].curHP, 4, dead ? TEXT_RED : hpColor);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 23, Savemap.party[charId].hp_max, 4,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 34, g_PartyStatLabels[STAT_LABEL_MP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 33, Savemap.party[charId].curMP, 4, dead ? TEXT_RED : mpColor);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 33, Savemap.party[charId].mp_max, 4,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDrawTexturedRect(x + 46, y + 33, 216, 0, 4, 8, 1, 0);
    SysMenuDrawTexturedRect(x + 46, y + 23, 216, 0, 4, 8, 1, 0);
#ifndef MENU_LOCALIZED
    if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
        SysMenuDraw8widthFont(x + 50, y + 13, g_MenuLabels[LABEL_SADNESS], TEXT_PURPLE);
    }
    if (Savemap.party[charId].status_flags & STATUS_FURY) {
        SysMenuDraw8widthFont(x + 50, y + 13, g_MenuLabels[LABEL_FURY], TEXT_PURPLE);
    }
#endif
    setRECT(&tw, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &tw);
}

// The same for a party slot, with the HP and MP of g_ActiveCharacters, which count the materia
void SysMenuDrawPartyStatus(s32 x, s32 y, s32 partyId) {
    RECT tw;
    MenuHpMpBar bar;
    s32 dead;
    s32 hpColor;
    s32 mpColor;
    s32 charId;

    charId = g_BattleCharIdToCharId[Savemap.partyID[partyId]];

    bar.x = x + 18;
    bar.y = y + 31;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = g_ActiveCharacters[partyId].hp;
    bar.fillValue = g_ActiveCharacters[partyId].hp;
    bar.max = g_ActiveCharacters[partyId].maxHp;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 128;
    bar.b = 255;
    SysMenuDrawHpMpBar(&bar);
    bar.x = x + 18;
    bar.y = y + 41;
    bar.w = 60;
    bar.h = 1;
    bar.barValue = g_ActiveCharacters[partyId].mp;
    bar.fillValue = g_ActiveCharacters[partyId].mp;
    bar.max = g_ActiveCharacters[partyId].maxMp;
    bar.barMode = 0;
    bar.r = 0;
    bar.g = 255;
    bar.b = 128;
    SysMenuDrawHpMpBar(&bar);
    dead = g_ActiveCharacters[partyId].hp == 0;
    if (g_ActiveCharacters[partyId].maxHp / 4 < g_ActiveCharacters[partyId].hp) {
        hpColor = TEXT_WHITE;
    } else {
        hpColor = TEXT_YELLOW;
    }
    if (g_ActiveCharacters[partyId].maxMp / 4 < g_ActiveCharacters[partyId].mp) {
        mpColor = TEXT_WHITE;
    } else {
        mpColor = TEXT_YELLOW;
    }
#ifdef MENU_LOCALIZED
    if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
        SysMenuDrawString(x + 36, y + 11, g_MenuLabels[LABEL_SADNESS], TEXT_PURPLE);
    }
    if (Savemap.party[charId].status_flags & STATUS_FURY) {
        SysMenuDrawString(x + 36, y + 11, g_MenuLabels[LABEL_FURY], TEXT_PURPLE);
    }
#endif
    SysMenuDrawString(x, y, Savemap.party[charId].name, dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 13, g_PartyStatLabels[STAT_LABEL_LV], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 13, Savemap.party[charId].level, PARTY_LEVEL_DIGITS,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 24, g_PartyStatLabels[STAT_LABEL_HP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 23, g_ActiveCharacters[partyId].hp, 4, dead ? TEXT_RED : hpColor);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 23, g_ActiveCharacters[partyId].maxHp, 4,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDraw8widthFont(x, y + 34, g_PartyStatLabels[STAT_LABEL_MP], TEXT_CYAN);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 18, y + 33, g_ActiveCharacters[partyId].mp, 4, dead ? TEXT_RED : mpColor);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 50, y + 33, g_ActiveCharacters[partyId].maxMp, 4,
                                          dead ? TEXT_RED : TEXT_WHITE);
    SysMenuDrawTexturedRect(x + 46, y + 33, 216, 0, 4, 8, 1, 0);
    SysMenuDrawTexturedRect(x + 46, y + 23, 216, 0, 4, 8, 1, 0);
#ifndef MENU_LOCALIZED
    if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
        SysMenuDraw8widthFont(x + 50, y + 13, g_MenuLabels[LABEL_SADNESS], TEXT_PURPLE);
    }
    if (Savemap.party[charId].status_flags & STATUS_FURY) {
        SysMenuDraw8widthFont(x + 50, y + 13, g_MenuLabels[LABEL_FURY], TEXT_PURPLE);
    }
#endif
    setRECT(&tw, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &tw);
}

void SysMenuCreateDrawenvDispenv(DRAWENV* drawEnv, DISPENV* dispEnv) {
    VSync(0);
    SetDefDrawEnv(drawEnv, 0, 0, 384, 472);
    drawEnv[0].dfe = 1;
    drawEnv[0].isbg = 1;
    PutDrawEnv(drawEnv);
    VSync(0);
    SetDefDrawEnv(drawEnv, 0, 8, 384, SCREEN_H);
    SetDefDrawEnv(&drawEnv[1], 0, 240, 384, SCREEN_H);
    SetDefDispEnv(&dispEnv[0], 0, 232, SCREEN_W, 240);
    SetDefDispEnv(&dispEnv[1], 0, 0, SCREEN_W, 240);
#ifdef MENU_PAL_VIDEO
    dispEnv[1].screen.y = 24;
    dispEnv[0].screen.y = 24;
#endif
    drawEnv[1].isbg = 1;
    drawEnv[0].isbg = 1;
    drawEnv[1].dfe = 1;
    drawEnv[0].dfe = 1;
    drawEnv[1].dtd = 1;
    drawEnv[0].dtd = 1;
    drawEnv[0].r0 = 0;
    drawEnv[0].g0 = 0;
    drawEnv[0].b0 = 0;
    drawEnv[1].r0 = 0;
    drawEnv[1].g0 = 0;
    drawEnv[1].b0 = 0;
    drawEnv[0].tpage = drawEnv[1].tpage = getTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y);
    VSync(0);
    PutDispEnv(dispEnv);
    PutDrawEnv(drawEnv);
    SetDispMask(1);
}

static void SysMenuSetOvlDst(u8* dst) { g_MenuOvlDst = dst; } // unused in the original

static void LoadMenuOvl(s32 yamaOvlId) {
    SystemLoadFileBySector(g_MenuFiles[yamaOvlId * 2 + FILE_SECTOR], g_MenuFiles[yamaOvlId * 2 + FILE_SIZE],
                           (u32*)g_MenuOvlDst, NULL);
    SystemCdromReadChain();
}

// The two equipment menus are in one file
void SysMenuLoadMenuFileById(s32 yamaOvlId) {
    s32 prev;

    prev = g_MenuId;
    g_MenuId = yamaOvlId;
    g_PrevMenuId = prev;
    if (yamaOvlId != YAMA_NONE && (prev < YAMA_EQIPMENU_MATERIA || prev > YAMA_EQIPMENU_EQUIP ||
                                   yamaOvlId < YAMA_EQIPMENU_MATERIA || yamaOvlId > YAMA_EQIPMENU_EQUIP)) {
        LoadMenuOvl(yamaOvlId);
    }
}

const char* SysGetMateriaName(s32 materiaId) { return SysKernGetString(STRING_MATERIA, materiaId, KERNEL_NAME); }

const char* SysGetItemName(s32 itemId) { return SysKernGetString(STRING_ITEM, itemId, KERNEL_NAME); }

// One frame of the results page with the gil and items won
static void SysMenuUpdateRewards(void) {
    RECT rect;
    MenuRect win;
    s16 prev;
    s16 dir;
    s32 x;
    s16 y;
    TILE* tile;
    s16 i;

    if (g_BattleResultState == RESULT_REWARDS && (g_Pad0KeysRepeat & (PAD_CIRCLE | PAD_START)) &&
        g_MenuFadeLevel == 0 && g_RewardMenuTable.row == REWARD_ROW_EXIT) {
        SysMenuSound(SFX_MENU_CURSOR_MOVE);
        if (g_BattleRewards.gil) {
            Savemap.gil += g_BattleRewards.gil;
            g_BattleRewards.gil = 0;
        }
        g_BattleResultState = RESULT_FADE_OUT;
        g_MenuFadeStep = -g_MenuFadeStep;
    }
    g_MenuFadeLevel += g_MenuFadeStep;
    if (g_MenuFadeLevel <= 0 && g_BattleResultState != RESULT_FADE_OUT) {
        g_BattleResultState = RESULT_REWARDS;
        g_MenuFadeLevel = 0;
        if (g_BattleResultFadingIn) {
            g_BattleResultFadingIn = 0;
        }
        if (g_RewardMenuHasItems) {
            prev = g_RewardMenuTable.row;
            SysMenuHandleButtons(&g_RewardMenuTable);
            dir = g_RewardMenuTable.row - prev;
            while (g_RewardMenuTable.row != REWARD_ROW_TAKE_ALL && g_RewardMenuTable.row != REWARD_ROW_EXIT &&
                   g_BattleRewards.items[g_RewardMenuTable.row - 1].id == -1) {
                g_RewardMenuTable.row += dir;
            }
            // Original redundant mask kept for matching codegen.
            if (g_Pad0KeysPressed & (g_Pad0KeysPressed & (PAD_CIRCLE | PAD_START))) {
                if (g_RewardMenuTable.row == REWARD_ROW_TAKE_ALL) {
                    SysMenuSound(SFX_MENU_CURSOR_MOVE);
                    for (i = 0; i < LEN(g_BattleRewards.items); i++) {
                        g_BattleRewards.items[i].taken = 1;
                    }
                    g_RewardMenuTable.row = REWARD_ROW_EXIT;
                } else if (g_RewardMenuTable.row != REWARD_ROW_EXIT) {
                    SysMenuSound(SFX_MENU_CURSOR_MOVE);
                    g_BattleRewards.items[g_RewardMenuTable.row - 1].taken ^= 1;
                }
            }
        }
        if (g_BattleRewards.gil) {
            g_BattleRewards.gil--;
            Savemap.gil++;
            if (g_BattleResultFrame & 2) {
                SysMenuPlaySoundSlot2(SFX_HID_5_GIL_BIP);
            }
        }
    } else {
        tile = g_MenuFadeTiles;
        SetTile(&tile[g_MenuRenderBufferIndex]);
        SetSemiTrans(&tile[g_MenuRenderBufferIndex], 1);
        setXY0(&tile[g_MenuRenderBufferIndex], 0, 0);
        setWH(&tile[g_MenuRenderBufferIndex], 384, SCREEN_H);
        setRGB0(&tile[g_MenuRenderBufferIndex], g_MenuFadeLevel, g_MenuFadeLevel, g_MenuFadeLevel);
        AddPrim(g_MenuOT, &tile[g_MenuRenderBufferIndex]);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), &rect);
        if (g_MenuFadeLevel >= 256 && g_BattleResultState == RESULT_FADE_OUT) {
            g_MenuFadeLevel = 255;
            g_BattleResultState = RESULT_LAST_FRAME;
        }
    }
    SysMenuDrawTexturedRect(336, 40, 248, 16, 8, 8, TEXT_WHITE, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(266, 40, Savemap.gil, 10, TEXT_WHITE);
    SysMenuDrawTexturedRect(160, 40, 248, 16, 8, 8, TEXT_WHITE, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(111, 40, g_BattleRewards.gil, 7, TEXT_WHITE);
    if (g_RewardMenuHasItems) {
        if (g_RewardMenuTable.row == REWARD_ROW_TAKE_ALL) {
            x = 0;
            y = g_RewardCursorY[0];
        } else if (g_RewardMenuTable.row == REWARD_ROW_EXIT) {
            x = 0;
            y = g_RewardCursorY[2];
        } else {
            x = 20;
            y = g_RewardCursorY[1] + (g_RewardMenuTable.row - 1) * 32;
        }
        SysMenuDrawTexturedRect(x, y, 224, 8, 24, 16, 1, 1);
        for (i = 0; i < LEN(g_BattleRewards.items); i++) {
            if (g_BattleRewards.items[i].id != -1) {
                SysMenuDrawDigitsWithoutLeadingZeroes(156, i * 32 + 85, g_BattleRewards.items[i].quantity, 2,
                                                      g_BattleRewards.items[i].taken ? TEXT_GREY : TEXT_WHITE);
                if (g_BattleRewards.items[i].taken) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(332, i * 32 + 85, g_BattleRewards.items[i].quantity, 2,
                                                          TEXT_WHITE);
                }
            }
        }
    }
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), &rect);
    SysMenuDrawString(32, 38, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_GIL_WON, KERNEL_NAME), TEXT_WHITE);
    SysMenuDrawString(200, 38, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_GIL, KERNEL_NAME), TEXT_WHITE);
    if (g_RewardMenuHasItems) {
        SysMenuDrawString(16, 12, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_TITLE_ITEMS, KERNEL_NAME),
                          TEXT_WHITE);
        SysMenuDrawString(24, 62, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_TAKE_ALL, KERNEL_NAME),
                          TEXT_WHITE);
        SysMenuDrawString(192, 62, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_TAKEN, KERNEL_NAME), TEXT_WHITE);
        SysMenuDrawString(24, 202, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_EXIT, KERNEL_NAME), TEXT_WHITE);
        for (i = 0; i < LEN(g_BattleRewards.items); i++) {
            if (g_BattleRewards.items[i].id != -1) {
                SysMenuDrawString(48, i * 32 + 83,
                                  SysKernGetString(STRING_ITEM, g_BattleRewards.items[i].id, KERNEL_NAME),
                                  g_BattleRewards.items[i].taken ? TEXT_GREY : TEXT_WHITE);
                if (g_BattleRewards.items[i].taken) {
                    SysMenuDrawString(224, i * 32 + 83,
                                      SysKernGetString(STRING_ITEM, g_BattleRewards.items[i].id, KERNEL_NAME),
                                      TEXT_WHITE);
                }
            }
        }
    } else {
        SysMenuDrawString(16, 12, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_TITLE_GIL, KERNEL_NAME),
                          TEXT_WHITE);
        SysMenuDrawString(24, 62, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_NO_ITEMS, KERNEL_NAME),
                          TEXT_WHITE);
    }
    SysMenuSetWindowRect(&win, 0, 0, SCREEN_W, 32);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, 0, 32, 184, 24);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, 176, 32, 188, 24);
    SysMenuDrawWindow(&win);
    if (g_RewardMenuHasItems) {
        SysMenuSetWindowRect(&win, 0, 56, 184, 168);
        SysMenuDrawWindow(&win);
        SysMenuSetWindowRect(&win, 176, 56, 188, 168);
        SysMenuDrawWindow(&win);
    } else {
        SysMenuSetWindowRect(&win, 0, 56, SCREEN_W, 168);
        SysMenuDrawWindow(&win);
    }
}

static void SysMenuDrawLevelUpNotice(s32 x, s32 y) {
    RECT rect;
    MenuRect window;

#ifdef RESULT_FIT_NOTICE
    s32 width = SysGetSingleStringWidth(g_MenuLabels[LABEL_LEVEL_UP]);
#endif
#ifdef RESULT_JAPANESE
    SysMenuDraw8widthFont(x + 8, y + 6, g_MenuLabels[LABEL_LEVEL_UP], TEXT_YELLOW);
#endif
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#ifndef RESULT_JAPANESE
    SysMenuDrawString(x + 8, y + 6, g_MenuLabels[LABEL_LEVEL_UP], TEXT_YELLOW);
#endif
#ifdef RESULT_FIT_NOTICE
    SysMenuSetWindowRect(&window, x, y, width + 16, 20);
#else
    SysMenuSetWindowRect(&window, x, y, 80, 20);
#endif
    SysMenuDrawWindow(&window);
}

static void SysMenuDrawMateriaLevelUp(s32 x, s32 y, s32 materiaId) {
    RECT rect;
    MenuRect window;

    SysMenuDrawTexturedRect(x + 8, y + 5, 128, 32, 16, 16, SysMenuGetMateriaColor(materiaId), 0);
#ifdef RESULT_JAPANESE
    SysMenuDraw8widthFont(x + 56, y + 18, g_MenuLabels[LABEL_LEVEL_UP], TEXT_YELLOW);
#endif
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawString(x + 24, y + 5, SysGetMateriaName(materiaId), TEXT_WHITE);
#ifndef RESULT_JAPANESE
    SysMenuDrawString(x + 56, y + 18, g_MenuLabels[LABEL_LEVEL_UP], TEXT_YELLOW);
#endif
    SysMenuSetWindowRect(&window, x, y, 130, 32);
    SysMenuDrawWindow(&window);
}

// French puts the announcement above the name. The other versions put it below.
#ifdef RETAIL_PAL_FR
#define RESULT_NAME_Y 18
#define RESULT_NOTICE_Y 5
#define RESULT_MATERIA_X 8
#define RESULT_LIMIT_X 8
#else
#define RESULT_NAME_Y 5
#define RESULT_NOTICE_Y 18
#define RESULT_MATERIA_X 32
#define RESULT_LIMIT_X 47
#endif
#ifdef RESULT_JAPANESE
#define NEW_LIMIT_TEXT g_MenuLabels[LABEL_NEW_LIMIT]
#define NEW_MATERIA_TEXT g_MenuLabels[LABEL_NEW_MATERIA]
#else
#define NEW_LIMIT_TEXT SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_NEW_LIMIT, KERNEL_NAME)
#define NEW_MATERIA_TEXT SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_NEW_MATERIA, KERNEL_NAME)
#endif

static void SysMenuDrawNewMateria(s32 x, s32 y) {
    RECT rect;
    MenuRect window;

    SysMenuDrawTexturedRect(x + 8, y + RESULT_NAME_Y, 128, 32, 16, 16, SysMenuGetMateriaColor(g_ShownMateriaId), 0);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawString(x + RESULT_MATERIA_X, y + RESULT_NOTICE_Y, NEW_MATERIA_TEXT, TEXT_WHITE);
    SysMenuDrawString(x + 24, y + RESULT_NAME_Y, SysGetMateriaName(g_ShownMateriaId), TEXT_WHITE);
    SysMenuSetWindowRect(&window, x, y, 130, 35);
    SysMenuDrawWindow(&window);
}

static void SysMenuDrawNewLimit(s32 x, s32 y, s32 partyId, s32 limitIndex) {
    RECT unused;
    MenuRect window;

    SysMenuDrawString(x + RESULT_LIMIT_X, y + RESULT_NOTICE_Y, NEW_LIMIT_TEXT, TEXT_WHITE);
    SysMenuDrawString(x + 8, y + RESULT_NAME_Y,
                      SysKernGetString(STRING_LIMIT,
                                       SysGetLimitCmdId(g_BattleCharIdToCharId[Savemap.partyID[partyId]], limitIndex),
                                       KERNEL_NAME),
                      TEXT_YELLOW);
    SysMenuSetWindowRect(&window, x, y, 130, 35);
    SysMenuDrawWindow(&window);
}

// The two menus pass promoted integers. menudraw.c narrows the coordinates and colour components on entry.
void SysMenuDrawProgressBar();

// One frame of the results page with the exp and AP won
static void SysMenuUpdateExpResult(void) {
    RECT rect;
    MenuRect win;
    s32 busy;
    s32 titleY;
    s32 expX;
    s32 apX;
    s32 expY;
    s32 apY;
    s16 color;
    s16 i;
    s16 y;
    u8 charId;
    s32 materiaId;

    if (g_BattleResultCounting) {
        busy = SysResultsExpUpdate(g_Pad0KeysPressed);
    }
    titleY = 32 - g_MenuSlidePos * 32 / SLIDE_REST;
    expX = 184 - g_MenuSlidePos * 184 / SLIDE_REST;
    apX = g_MenuSlidePos * 176 / SLIDE_REST;
    expY = 32;
    apY = 32;
    if (g_BattleResultCounting) {
        if (g_ShownMateriaTimer == 0 && g_ShownMateriaCount < g_ObtainedMateriaCount) {
            SysMenuPlaySoundSlot1(SFX_1E1);
            g_ShownMateriaTimer = 150;
            g_ShownMateriaId = g_ObtainedMateria[g_ShownMateriaCount];
            g_ShownMateriaCount++;
        }
        if (g_ShownMateriaTimer) {
            SysMenuDrawNewMateria(117, titleY + 12);
            g_ShownMateriaTimer--;
        }
    }
    SysMenuDrawTexturedRect(expX + 158, expY + 8, 248, 8, 8, 8, TEXT_WHITE, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(expX + 95, expY + 8, g_BattleRewards.exp, 9, TEXT_WHITE);
    SysMenuDrawTexturedRect(apX + 158, apY + 8, 248, 8, 8, 8, TEXT_WHITE, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(apX + 95, apY + 8, g_BattleRewards.ap, 9, TEXT_WHITE);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
    SysMenuDrawString(16, titleY + 12, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_TITLE_EXP, KERNEL_NAME),
                      TEXT_WHITE);
    SysMenuDrawString(expX + 32, expY + 6, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_EXP, KERNEL_NAME),
                      TEXT_WHITE);
    SysMenuDrawString(apX + 48, apY + 6, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_AP, KERNEL_NAME),
                      TEXT_WHITE);
    SysMenuSetWindowRect(&win, 0, titleY, SCREEN_W, 32);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, expX, expY, 184, 24);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, apX, apY, 188, 24);
    SysMenuDrawWindow(&win);
    for (i = 0; i < NUM_PARTY; i++) {
        charId = g_BattleCharIdToCharId[Savemap.partyID[i]]; // original bug: past the table for an empty slot
        y = (i * ROW_H + ROW_H) * g_MenuSlidePos / SLIDE_REST;
        if (Savemap.partyID[i] != CHAR_EMPTY && g_BattleRewards.levels[i].level) {
            if (g_ResultSlots[i].level != g_BattleRewards.levels[i].level) {
                SysMenuSound(SFX_LEVEL_UP);
                g_ResultSlots[i].levelTimer = NOTICE_FRAMES;
            }
            if (g_ResultSlots[i].levelTimer) {
                SysMenuDrawLevelUpNotice(36, y + 30);
                g_ResultSlots[i].levelTimer--;
            }
            g_ResultSlots[i].level = g_BattleRewards.levels[i].level;
            if (g_BattleResultCounting) {
                if (g_ResultSlots[i].materiaTimer == 0) {
                    // The mask lists weapon then armor slots. Advance past the chosen bit before displaying
                    // its notice, so the drawing code below uses materiaIndex - 1.
                nextMateria: // a loop here and below compiles to other code
                    if (g_ResultSlots[i].materiaIndex != NUM_MATERIA_ROW * 2) {
                        if ((g_MateriaLevelUpMasks[i] >> g_ResultSlots[i].materiaIndex) & 1) {
                            SysMenuPlaySoundSlot1(SFX_1E1);
                            g_ResultSlots[i].materiaTimer = NOTICE_FRAMES;
                            g_MateriaLevelUpMasks[i] &= ~(1 << g_ResultSlots[i].materiaIndex);
                            g_ResultSlots[i].materiaIndex++;
                        } else {
                            g_ResultSlots[i].materiaIndex++;
                            goto nextMateria; // keeps original branch layout
                        }
                    }
                }
                if (g_ResultSlots[i].limitTimer == 0 && g_ResultSlots[i].materiaTimer == 0) {
                nextLimit:
                    if (g_ResultSlots[i].limitIndex != 10) {
                        if ((g_BattleRewards.levels[i].newLimitBreaks >> g_ResultSlots[i].limitIndex) & 1) {
                            SysMenuPlaySoundSlot1(SFX_1E1);
                            g_ResultSlots[i].limitTimer = NOTICE_FRAMES;
                            g_ResultSlots[i].limitIndex++;
                        } else {
                            g_ResultSlots[i].limitIndex++;
                            goto nextLimit; // keeps original branch layout
                        }
                    }
                }
            }
            if (g_ResultSlots[i].materiaTimer) {
                if (g_ResultSlots[i].materiaIndex <= NUM_MATERIA_ROW) {
                    materiaId = MATERIA_ID(Savemap.party[charId].materia_weapon[g_ResultSlots[i].materiaIndex - 1]);
                } else {
                    materiaId = MATERIA_ID(
                        Savemap.party[charId].materia_armor[g_ResultSlots[i].materiaIndex - (NUM_MATERIA_ROW + 1)]);
                }
                SysMenuDrawMateriaLevelUp(117, y + 4, materiaId);
                g_ResultSlots[i].materiaTimer--;
            }
            if (g_ResultSlots[i].limitTimer) {
                SysMenuDrawNewLimit(117, y + 4, i, g_ResultSlots[i].limitIndex - 1);
                g_ResultSlots[i].limitTimer--;
            }
#ifndef RESULT_JAPANESE
            color = TEXT_RED;
#endif
            if (g_ActiveCharacters[i].hp) {
                if (g_ActiveCharacters[i].hp < g_ActiveCharacters[i].maxHp / 4) {
                    color = TEXT_YELLOW;
                } else {
                    color = TEXT_WHITE;
                }

#ifdef RESULT_JAPANESE
            } else {
                color = TEXT_RED;
#endif
            }
#ifdef RESULT_JAPANESE
            SysMenuDrawString(226, y + 11, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_EXP_TOTAL, KERNEL_NAME),
                              color);
#else
            SysMenuDrawString(RESULT_LEVEL_X, y + 34,
                              SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_LEVEL, KERNEL_NAME), color);
            SysMenuDrawString(RESULT_NEXT_X, y + 34,
                              SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_NEXT_LEVEL, KERNEL_NAME), color);
            SysMenuDrawString(226, y + 9, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_EXP_TOTAL, KERNEL_NAME),
                              color);
#endif
            SysMenuDrawString(88, y + 11, Savemap.party[charId].name, color);
            SysMenuDrawProgressBar(281, y + 25, g_BattleRewards.levels[i].levelProgressBar, 6, 128, 32, 32);
            SysMenuDrawTexturedRect(280, y + 24, 136, 8, 64, 8, TEXT_WHITE, 0);
            SysMenuDrawTexturedRect(338, y + 12, 248, 8, 8, 8, color, 0);
            SysMenuDrawTexturedRect(338, y + 36, 248, 8, 8, 8, color, 0);
            SysMenuDrawDigitsWithoutLeadingZeroes(267, y + 12, g_BattleRewards.levels[i].xp, 10, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(267, y + 36, g_BattleRewards.levels[i].xpNextLevel, 10, color);
            SysMenuDrawDigitsWithoutLeadingZeroes(145, y + 36, g_BattleRewards.levels[i].level, 2, color);
#ifdef RESULT_JAPANESE
            SysMenuDraw8widthFont(117, y + 36, SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_LEVEL, KERNEL_NAME),
                                  color);
            SysMenuDraw8widthFont(184, y + 36,
                                  SysKernGetString(STRING_BATTLE_MESSAGE, RESULT_TEXT_NEXT_LEVEL, KERNEL_NAME), color);
#endif
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
            SysMenuDrawPartyPortrait(22, y + 4, i);
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        }
        SysMenuSetWindowRect(&win, 0, y, SCREEN_W, ROW_H);
        SysMenuDrawWindow(&win);
    }
    if (g_MenuSlidePos == SLIDE_REST && g_BattleResultCounting && g_Pad0KeysPressed && busy == 0) {
        g_BattleResultFadingIn = 1;
        g_MenuFadeStep = -6;
        g_BattleResultState = RESULT_EXP_TO_REWARDS;
        g_MenuFadeLevel = 255;
        g_MenuSlideStep = -g_MenuSlideStep;
    }
    g_MenuSlidePos += g_MenuSlideStep;
    if (g_BattleResultState == RESULT_EXP && g_MenuSlidePos < SLIDE_REST) {
        g_MenuSlidePos = SLIDE_REST;
        if (g_Pad0KeysPressed) {
            g_BattleResultCounting = 1;
            for (i = 0; i < LEN(g_BattleRewards.items); i++) {
                g_BattleRewards.items[i].taken = 0;
            }
        }
    }
    if (g_MenuSlidePos > SLIDE_START) {
        g_MenuSlidePos = SLIDE_START;
    }
    if (g_BattleResultCounting && busy && (g_BattleResultFrame & 2)) {
        SysMenuPlaySoundSlot2(SFX_ASCENDING_CHIME);
    }
}

// One frame of the battle results screen, called from the VSync callback
void SysMenuDrawBattleResult(void) {
    RECT rect;
    TILE* tile;

    if (DrawSync(1)) {
        return;
    }
    PutDispEnv(&g_MenuDispEnvs[g_MenuRenderBufferIndex]);
    PutDrawEnv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
    if (g_BattleResultStarted == 0) {
        g_BattleResultStarted = 1;
        ResetGraph(1);
        SysMenuLoadCharacterClutFromRam(g_PartyPortraitClut);
    } else {
        DrawOTag(g_MenuOT);
    }
    g_MenuRenderBufferIndex ^= 1;
    if (g_BattleResultState == RESULT_END) {
        g_BattleResultDone = 0xFF;
        SysMenuFinishBattleResult();
        g_VSyncRenderMode = VSYNC_RENDER_NONE;
    }
    InputUpdateKeyStates();
    g_MenuOT = g_BattleResultOTs[g_MenuRenderBufferIndex];
    ClearOTag(g_MenuOT, LEN(g_BattleResultOTs[0]));
    SysMenuSetPoly(g_MenuPolyBuffers[g_MenuRenderBufferIndex]);
    SysMenuSetOtag(g_MenuOT);
    switch (g_BattleResultState) {
    case RESULT_EXP:
        SysMenuUpdateExpResult();
        break;
    case RESULT_EXP_TO_REWARDS:
        SysMenuUpdateExpResult();
    case RESULT_REWARDS:
    case RESULT_FADE_OUT:
        SysMenuUpdateRewards();
        break;
    case RESULT_LAST_FRAME:
        tile = g_MenuFadeTiles;
        SetTile(&tile[g_MenuRenderBufferIndex]);
        SetSemiTrans(&tile[g_MenuRenderBufferIndex], 1);
        setXY0(&tile[g_MenuRenderBufferIndex], 0, 0);
        setWH(&tile[g_MenuRenderBufferIndex], 384, SCREEN_H);
        setRGB0(&tile[g_MenuRenderBufferIndex], g_MenuFadeLevel, g_MenuFadeLevel, g_MenuFadeLevel);
        AddPrim(g_MenuOT, &tile[g_MenuRenderBufferIndex]);
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), &rect);
        g_BattleResultState = RESULT_END;
        break;
    }
    g_BattleResultFrame++;
}

void SysMenuInitBattleResult(void) {
    s32 i;
    s32 unused[2];

    g_BattleResultStarted = 0;
#ifdef MENU_LOCALIZED
    g_MenuDrawModePerString = 1;
#else
    g_MenuDrawModePerString = 0;
#endif
    SysResultsExpUpdate(0);
    g_ShownMateriaCount = 0;
    g_ShownMateriaTimer = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        g_ResultSlots[i].level = g_BattleRewards.levels[i].level;
        g_ResultSlots[i].materiaIndex = 0;
        g_ResultSlots[i].materiaTimer = 0;
        g_ResultSlots[i].levelTimer = 0;
        g_ResultSlots[i].limitIndex = 0;
        g_ResultSlots[i].limitTimer = 0;
    }
    g_MenuSlidePos = SLIDE_START;
    g_MenuRenderBufferIndex = 0;
    g_BattleResultState = RESULT_EXP;
    g_BattleResultCounting = 0;
    g_BattleResultDone = 0;
    g_MenuSlideStep = -3;
    SysMenuCreateDrawenvDispenv(g_MenuDrawEnvs, g_MenuDispEnvs);
    g_RewardMenuHasItems = 0;
    g_MenuOT = g_BattleResultOTs[g_MenuRenderBufferIndex];
    for (i = 0; i < LEN(g_BattleRewards.items); i++) {
        if (g_BattleRewards.items[i].id != -1) {
            g_RewardMenuHasItems = 1;
        }
    }
    g_RewardMenuTable.column = 0;
    g_RewardMenuTable.row = g_RewardMenuHasItems == 0 ? REWARD_ROW_EXIT : REWARD_ROW_TAKE_ALL;
    g_RewardMenuTable.colOffset = 0;
    g_RewardMenuTable.rowOffset = 0;
    g_RewardMenuTable.numColumns = 1;
    g_RewardMenuTable.numRowsPerPage = 6;
    g_RewardMenuTable.numTotalColumns = 1;
    g_RewardMenuTable.numTotalRows = 6;
    g_RewardMenuTable.wrapModeX = WRAP_NONE;
    g_RewardMenuTable.wrapModeY = WRAP_SAME;
    g_RewardMenuTable.scrollAnimX = 0;
    g_RewardMenuTable.scrollAnimY = 0;
    g_RewardMenuTable.scrolling = SCROLL_NONE;
    SetDispMask(1);
    VSync(40);
}

void SysMenuFinishBattleResult(void) {
    SysAddBattleEarnedItems();
    PutDispEnv(&g_MenuDispEnvs[g_MenuRenderBufferIndex]);
    PutDrawEnv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
}

s32 SysMenuGetMenuListState(void) { return g_PartyMenuListState; }

void SysMenuSetMenuListAnimation(s32 state, s32 menuId) {
    s32 previous = g_PartyMenuSelectedMenuId;

    g_PartyMenuListState = state;
    g_PartyMenuSelectedMenuId = menuId - 1;
    g_PartyMenuPreviousMenuId = previous;
    switch (state) {
    case MENU_LIST_OPEN:
        break;
    case MENU_LIST_CLOSING:
        g_PartyMenuListTransitionFactor = 16;
        break;
    case MENU_LIST_SWITCHING:
        g_PartyMenuListTransitionFactor = 16;
        break;
    case MENU_LIST_LEAVING_MENU:
        g_PartyMenuTables[PICK_MENU].row = previous;
        g_MenuListReturnFrame = 0;
        g_PartyMenuListTransitionFactor = 16;
        break;
    }
}

// Draws the list of menus in the corner. It shrinks to the name of the chosen menu while
// the screen fades to that menu
void SysMenuDrawMenuList(s32 buf) {
    RECT rect;
    MenuRect win;
    s32 busy;
    s32 i;
    s32 y;
    s32 level;
    s32 rowY;
    s32 closeStep, openStep; // height of a row at this point of the animation, in 1/16ths
    s32 closeY, openY;

    busy = SystemCdromReadChain();
    rect.y = 5;
    rect.w = SCREEN_W;
    rect.x = 0;
    rect.h = 219;
    SysMenuSetDrawenv(&g_MenuDrawEnvs[buf], &rect);
    y = 0;
    switch (g_PartyMenuListState) {
    case MENU_LIST_CLOSING:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
        } else if (busy == 0) {
            g_MenuInitFuncs[g_MenuId]();
            g_PartyMenuListState = MENU_LIST_FADE_IN_MENU;
        }
        closeStep = g_PartyMenuListTransitionFactor * 12;
        closeY = g_PartyMenuSelectedMenuId * closeStep / 16;
        closeY += 11;
        SysMenuDrawString(294, closeY, g_MenuLabels[g_PartyMenuSelectedMenuId], TEXT_WHITE);
        g_MenuListHeight = g_PartyMenuListTransitionFactor * 108 / 16 + 24;
        break;
    case MENU_LIST_SWITCHING:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
        } else {
            g_PartyMenuListState = MENU_LIST_FADE_IN_MENU;
            g_MenuInitFuncs[g_MenuId]();
        }
        SysMenuDrawString(294, 11, g_MenuLabels[g_PartyMenuPreviousMenuId], TEXT_WHITE);
        g_MenuListHeight = 24;
        break;
    case MENU_LIST_FADE_IN_MENU:
        if (g_PartyMenuListTransitionFactor < 15) {
            g_PartyMenuListTransitionFactor++;
        } else {
            g_PartyMenuListState = MENU_LIST_CLOSED;
        }
    case MENU_LIST_CLOSED:
        g_MenuListHeight = 24;
        SysMenuDrawString(294, 11, g_MenuLabels[g_PartyMenuSelectedMenuId], TEXT_WHITE);
        break;
    case MENU_LIST_OPEN:
        g_MenuListHeight = 132;
        if (g_MainMenuState != MAIN_MENU_OPEN) {
            y = g_MenuSlidePos * 5 - 100;
        }
        for (i = 0; i < 10; i++) {
            if ((g_MenuVisibleMask >> i) & 1) {
                rowY = i * 12 + 11;
                SysMenuDrawString(294, y + rowY, g_MenuLabels[i],
                                  ((g_MenuLockedMask >> i) & 1) ? TEXT_GREY : TEXT_WHITE);
            }
        }
        break;
    case MENU_LIST_LEAVING_MENU:
        if (g_PartyMenuListTransitionFactor != 0) {
            g_PartyMenuListTransitionFactor--;
            if (g_PartyMenuListTransitionFactor == 0 && g_MainMenuState == MAIN_MENU_CLOSING) {
                g_MainMenuState = MAIN_MENU_END;
                g_PartyMenuListState = MENU_LIST_OPEN;
            }
        } else {
            g_PartyMenuListState = MENU_LIST_OPENING;
        }
        SysMenuDrawString(294, 11, g_MenuLabels[g_PartyMenuPreviousMenuId], TEXT_WHITE);
        g_MenuListHeight = 24;
        break;
    case MENU_LIST_OPENING:
        if (g_PartyMenuListTransitionFactor < 15) {
            g_PartyMenuListTransitionFactor++;
        } else {
            g_PartyMenuListState = MENU_LIST_OPEN;
        }
        openStep = g_MenuListReturnFrame * 12;
        openY = g_PartyMenuPreviousMenuId * openStep / 16;
        openY += 11;
        SysMenuDrawString(294, openY, g_MenuLabels[g_PartyMenuPreviousMenuId], TEXT_WHITE);
        g_MenuListHeight = g_MenuListReturnFrame * 108 / 16 + 24;
        g_MenuListReturnFrame++;
        break;
    }
    if (g_MainMenuState == MAIN_MENU_OPEN) {
        rect.x = 282;
        rect.y = y + 8;
        rect.w = 86;
        rect.h = g_MenuListHeight - 6;
        SysMenuSetDrawenv(&g_MenuDrawEnvs[buf], &rect);
    }
    SysMenuSetWindowRect(&win, 278, y + 5, 86, g_MenuListHeight);
    SysMenuDrawWindow(&win);
    if (g_PartyMenuListState >= MENU_LIST_CLOSING) {
        level = 255 - g_PartyMenuListTransitionFactor * 16;
        SetTile(&g_MenuFadeTiles[g_MenuRenderBufferIndex]);
        SetSemiTrans(&g_MenuFadeTiles[g_MenuRenderBufferIndex], 1);
        setXY0(&g_MenuFadeTiles[g_MenuRenderBufferIndex], 0, 0);
        setWH(&g_MenuFadeTiles[g_MenuRenderBufferIndex], 384, SCREEN_H);
        setRGB0(&g_MenuFadeTiles[g_MenuRenderBufferIndex], level, level, level);
        AddPrim(g_MenuOT, &g_MenuFadeTiles[g_MenuRenderBufferIndex]);
    }
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), &rect);
    rect.y = 5;
    rect.w = SCREEN_W;
    rect.h = 219;
    rect.x = 0;
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
}

static void SysMenuInitInput(void) {
    g_MainMenuTableId = PICK_MENU;
    SysMenuSetCursorMovement(&g_PartyMenuTables[PICK_MENU], 0, 0, 1, 10, 0, 0, 1, 10, 0, 0, WRAP_NONE, WRAP_SAME,
                             SCROLL_NONE);
    SysMenuSetCursorMovement(&g_PartyMenuTables[PICK_CHAR], 0, 0, 1, NUM_PARTY, 0, 0, 1, NUM_PARTY, 0, 0, WRAP_NONE,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_PartyMenuTables[PICK_ORDER], 0, 0, 1, NUM_PARTY, 0, 0, 1, NUM_PARTY, 0, 0, WRAP_NONE,
                             WRAP_SAME, SCROLL_NONE);
}

s32 SysGetHoursFromSeconds(s32 seconds) {
    if (seconds > MAX_SECONDS) {
        seconds = MAX_SECONDS;
    }
    return (seconds / g_ClockUnits[0]) * 10 + (seconds % g_ClockUnits[0]) / g_ClockUnits[1];
}

s32 SysGetMinutesFromSeconds(s32 seconds) {
    s32 tens;

    if (seconds > MAX_SECONDS) {
        seconds = MAX_SECONDS;
    }
    seconds %= g_ClockUnits[0];
    seconds %= g_ClockUnits[1];
    tens = seconds / g_ClockUnits[2];
    seconds = seconds % g_ClockUnits[2] / g_ClockUnits[3];
    return tens * 10 + seconds;
}

static s32 SysGetSecondsFromSeconds(s32 seconds) {
    s32 tens;

    if (seconds > MAX_SECONDS) {
        seconds = MAX_SECONDS;
    }
    seconds %= g_ClockUnits[0];
    seconds %= g_ClockUnits[1];
    seconds %= g_ClockUnits[2];
    seconds %= g_ClockUnits[3];
    tens = seconds / g_ClockUnits[4];
    seconds = seconds % g_ClockUnits[4] / g_ClockUnits[5];
    return tens * 10 + seconds;
}

void SysMenuClose(void) { g_MainMenuState = MAIN_MENU_CLOSING; }

// Input and drawing of the main menu page
static void SysMenuDrawMainMenu(s32 frame) {
    MenuRect win;
    RECT rect;
    ActiveCharacterData swap;
    s32 x;
    s32 y;
    s32 i;
    s32 slotY;
    s32 avatarX;
    s32 k;
    s32 r, g, b;
    u8 id;
    u8 charId;

    if (g_PartyLimitsPending) {
        SysMenuLoadPartyLimits();
    }
    g_MenuVisibleMask = Savemap.memory_bank_1[BANK1_MENU_VISIBLE_LO];
    g_MenuVisibleMask |= Savemap.memory_bank_1[BANK1_MENU_VISIBLE_HI] << 8;
    g_MenuLockedMask = Savemap.memory_bank_1[BANK1_MENU_LOCKED_LO];
    g_MenuLockedMask |= Savemap.memory_bank_1[BANK1_MENU_LOCKED_HI] << 8;
    if (HostSaveAnywhere()) {
        g_MenuLockedMask &= ~(1 << (YAMA_SAVEMENU - 1));
    }
    if (Savemap.memory_bank_3[BANK3_EQUIPMENT_LOCKED] & EQUIPMENT_LOCKED) {
        g_MenuLockedMask |= (1 << (YAMA_ITEMMENU - 1)) | (1 << (YAMA_LIMTMENU - 1));
    }
    if (SysMenuGetMenuListState() == MENU_LIST_OPEN && g_MainMenuState == MAIN_MENU_OPEN) {
        SysMenuHandleButtons(&g_PartyMenuTables[g_MainMenuTableId]);
        switch (g_MainMenuTableId) {
        case PICK_MENU:
            if ((g_Pad0KeysPressed & PAD_CIRCLE) && ((g_MenuVisibleMask >> g_PartyMenuTables[PICK_MENU].row) & 1) &&
                !((g_MenuLockedMask >> g_PartyMenuTables[PICK_MENU].row) & 1)) {
                if (g_PartyMenuTables[PICK_MENU].row == MENU_ENTRY_ORDER) {
                    g_MainMenuTableId = PICK_ORDER;
                    g_OrderSlotPicked = 0;
                } else {
                    SysMenuSound(SFX_MENU_CURSOR_MOVE);
                    switch (g_MenuEntryKinds[g_PartyMenuTables[PICK_MENU].row]) {
                    case ENTRY_NONE:
                        break;
                    case ENTRY_MENU:
                        SysMenuSetMenuListAnimation(MENU_LIST_CLOSING,
                                                    g_MenuEntryIds[g_PartyMenuTables[PICK_MENU].row]);
                        SysMenuLoadMenuFileById(g_MenuEntryIds[g_PartyMenuTables[PICK_MENU].row]);
                        if (g_PartyMenuTables[PICK_MENU].row == MENU_ENTRY_PHS) {
                            SysMenuSound(SFX_1C3);
                        }
                        break;
                    case ENTRY_CHAR_MENU:
                        g_MainMenuTableId = PICK_CHAR;
                        break;
                    }
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                SysMenuSound(SFX_MENU_BACK);
                g_MenuSlideStep = 3;
                g_MainMenuState = MAIN_MENU_CLOSING;
            }
            break;
        case PICK_CHAR:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (Savemap.partyID[g_PartyMenuTables[PICK_CHAR].row] == CHAR_EMPTY) {
                    SysMenuSound(SFX_MENU_BAD);
                } else {
                    SysMenuSound(SFX_MENU_CURSOR_MOVE);
                    SysMenuSetMenuListAnimation(MENU_LIST_CLOSING, g_MenuEntryIds[g_PartyMenuTables[PICK_MENU].row]);
                    SysMenuLoadMenuFileById(g_MenuEntryIds[g_PartyMenuTables[PICK_MENU].row]);
                    g_MainMenuTableId = PICK_MENU;
                    g_MenuPartySlot = g_PartyMenuTables[PICK_CHAR].row;
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                SysMenuSound(SFX_MENU_BACK);
                g_MainMenuTableId = PICK_MENU;
            }
            break;
        case PICK_ORDER:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (g_OrderSlotPicked == 0) {
                    SysMenuSound(SFX_MENU_CURSOR_MOVE);
                    g_OrderSlotPicked++;
                    g_OrderFirstSlot = g_PartyMenuTables[PICK_ORDER].row;
                } else {
                    g_OrderSlotPicked = 0;
                    if (g_OrderFirstSlot == g_PartyMenuTables[PICK_ORDER].row) {
                        // the same one twice: to the other battle row
                        if (Savemap.partyID[g_OrderFirstSlot] != CHAR_EMPTY) {
                            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_OrderFirstSlot]]].order ^= 1;
                            SysMenuSound(SFX_MENU_CURSOR_MOVE);
                        }
                    } else {
                        SysMenuSound(SFX_MENU_CURSOR_MOVE);
                        id = Savemap.partyID[g_OrderFirstSlot];
                        Savemap.partyID[g_OrderFirstSlot] = Savemap.partyID[g_PartyMenuTables[PICK_ORDER].row];
                        Savemap.partyID[g_PartyMenuTables[PICK_ORDER].row] = id;
                        swap = g_ActiveCharacters[g_PartyMenuTables[PICK_ORDER].row];
                        g_ActiveCharacters[g_PartyMenuTables[PICK_ORDER].row] = g_ActiveCharacters[g_OrderFirstSlot];
                        g_ActiveCharacters[g_OrderFirstSlot] = swap;
                        // the portraits: CLUTs through RAM, images through a free part of VRAM
                        setRECT(&rect, MENU_CLUT_X,
                                MENU_CLUT_Y + PARTY_PORTRAIT_CLUT(g_PartyMenuTables[PICK_ORDER].row), 256, 1);
                        StoreImage(&rect, &g_PartyPortraitClut[g_OrderFirstSlot * 128]);
                        setRECT(&rect, MENU_CLUT_X, MENU_CLUT_Y + PARTY_PORTRAIT_CLUT(g_OrderFirstSlot), 256, 1);
                        StoreImage(&rect, &g_PartyPortraitClut[g_PartyMenuTables[PICK_ORDER].row * 128]);
                        setRECT(&rect, MENU_TPAGE_X, MENU_TPAGE_Y + PARTY_PORTRAIT_V(g_OrderFirstSlot), 24, 48);
                        MoveImage(&rect, 832, 256);
                        DrawSync(0);
                        setRECT(&rect, MENU_TPAGE_X, MENU_TPAGE_Y + PARTY_PORTRAIT_V(g_PartyMenuTables[PICK_ORDER].row),
                                24, 48);
                        MoveImage(&rect, MENU_TPAGE_X, MENU_TPAGE_Y + PARTY_PORTRAIT_V(g_OrderFirstSlot));
                        DrawSync(0);
                        setRECT(&rect, 832, 256, 24, 48);
                        MoveImage(&rect, MENU_TPAGE_X,
                                  MENU_TPAGE_Y + PARTY_PORTRAIT_V(g_PartyMenuTables[PICK_ORDER].row));
                        DrawSync(0);
                        SysMenuLoadCharacterClutFromRam(g_PartyPortraitClut);
                        DrawSync(0);
                    }
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                SysMenuSound(SFX_MENU_BACK);
                if (g_OrderSlotPicked) {
                    g_OrderSlotPicked--;
                } else {
                    g_MainMenuTableId = PICK_MENU;
                }
            }
            break;
        }
    }
    if (SysMenuGetMenuListState() == MENU_LIST_OPEN && g_MainMenuState == MAIN_MENU_OPEN) {
        switch (g_MainMenuTableId) {
        case PICK_MENU:
            SysMenuDrawCursor(267, g_PartyMenuTables[PICK_MENU].row * 12 + 13);
            break;
        case PICK_ORDER:
            if ((frame & 2) && g_OrderSlotPicked) {
                SysMenuDrawCursor(-4, g_OrderFirstSlot * SLOT_H + 43);
            }
        case PICK_CHAR:
            if (frame & 2) {
                SysMenuDrawCursor(267, g_PartyMenuTables[PICK_MENU].row * 12 + 13);
            }
            SysMenuDrawCursor(0, g_PartyMenuTables[g_MainMenuTableId].row * SLOT_H + 47);
            break;
        }
    }
    setRECT(&rect, 0, 5, SCREEN_W, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    y = 284 - g_MenuSlidePos * 84 / SLIDE_REST;
    SysMenuDrawString(192, y + 6, &Savemap.memory_bank_4[BANK4_PLACE_NAME], TEXT_WHITE); // name of the place
    SysMenuSetWindowRect(&win, 184, y, 180, 24);
    SysMenuDrawWindow(&win);
    x = 462 - g_MenuSlidePos * 184 / SLIDE_REST;
#ifdef MENU_LOCALIZED
    SysMenuDrawString(x + 4, 170, g_MenuLabels[LABEL_TIME], TEXT_WHITE);
    SysMenuDrawString(x + 5, 184, g_MenuLabels[LABEL_GIL], TEXT_WHITE);
#else
#ifndef RESULT_JAPANESE
    SysMenuDrawString(x + 4, 172, g_MenuLabels[LABEL_TIME], TEXT_WHITE);
    SysMenuDrawString(x + 5, 186, g_MenuLabels[LABEL_GIL], TEXT_WHITE);
#endif
#endif
#if defined(RETAIL_PAL_ES)
    // The Spanish clock omits seconds.
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 45, 172, SysGetHoursFromSeconds(Savemap.time), 2, TEXT_WHITE);
    SysMenuDrawSingleFontLetter(x + 58, 173, FONT_COLON,
                                Savemap.game_timer_fraction >= 0x8000 ? TEXT_GREY : TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(x + 64, 172, SysGetMinutesFromSeconds(Savemap.time), 2, TEXT_WHITE);
#else
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 31, 172, SysGetHoursFromSeconds(Savemap.time), 2, TEXT_WHITE);
    SysMenuDrawSingleFontLetter(x + 44, 173, FONT_COLON,
                                Savemap.game_timer_fraction >= 0x8000 ? TEXT_GREY : TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(x + 50, 172, SysGetMinutesFromSeconds(Savemap.time), 2, TEXT_WHITE);
#ifdef MENU_LOCALIZED
    SysMenuDrawSingleFontLetter(x + 62, 173, FONT_COLON, TEXT_WHITE);
#endif
    SysMenuDrawDigitsWithLeadingZeroes(x + 67, 172, SysGetSecondsFromSeconds(Savemap.time), 2, TEXT_WHITE);
#endif
#ifdef RESULT_JAPANESE
    SysMenuDraw8widthFont(x + 4, 172, g_MenuLabels[LABEL_TIME], TEXT_WHITE);
#endif
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 11, 186, Savemap.gil, 10, TEXT_WHITE);
#ifdef RESULT_JAPANESE
    SysMenuDraw8widthFont(x + 5, 186, g_MenuLabels[LABEL_GIL], TEXT_WHITE);
#endif
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuSetWindowRect(&win, x, 164, 86, 36);
    SysMenuDrawWindow(&win);
    x = g_MenuSlidePos * 184 / SLIDE_REST - 184;
    y = 17;
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            charId = g_BattleCharIdToCharId[Savemap.partyID[i]];
            slotY = i * SLOT_H + 18;
            avatarX = ((Savemap.party[charId].order ^ 1) & 1) * 24;
            SysMenuDrawPartyStatus(x + 102, i * SLOT_H + 31, i);
            SysMenuDrawPartyPortrait(x + avatarX + 22, i * SLOT_H + 29, i);
            SysMenuDrawProgressBar(x + 203, i * SLOT_H + 46, Savemap.party[charId].level_progress_bar, 6, 128, 32, 32);
            if (Savemap.party[charId].limit_charge == LIMIT_GAUGE_FULL) {
                k = (frame >> 1) & 7;
                r = g_LimitBarColors[k].r;
                g = g_LimitBarColors[k].g;
                b = g_LimitBarColors[k].b;
            } else if (Savemap.party[charId].status_flags & STATUS_SADNESS) {
                r = g_LimitBarColors[LIMIT_COLOR_SADNESS].r;
                g = g_LimitBarColors[LIMIT_COLOR_SADNESS].g;
                b = g_LimitBarColors[LIMIT_COLOR_SADNESS].b;
            } else if (Savemap.party[charId].status_flags & STATUS_FURY) {
                r = g_LimitBarColors[LIMIT_COLOR_FURY].r;
                g = g_LimitBarColors[LIMIT_COLOR_FURY].g;
                b = g_LimitBarColors[LIMIT_COLOR_FURY].b;
            } else {
                r = 128;
                g = 32;
                b = 80;
            }
            SysMenuDrawProgressBar(x + 203, slotY + 49, Savemap.party[charId].limit_charge * LEVEL_BAR_WIDTH / 256, 6,
                                   r, g, b);
            SysMenuDrawTexturedRect(x + 202, slotY + 27, 136, 8, 64, 8, TEXT_WHITE, 0);
            SysMenuDrawTexturedRect(x + 202, slotY + 48, 136, 8, 64, 8, TEXT_WHITE, 0);
#ifdef RESULT_JAPANESE
            SysMenuDraw8widthFont(x + 186, slotY + 19, g_MenuLabels[LABEL_NEXT_LEVEL], TEXT_WHITE);
            SysMenuDraw8widthFont(x + 186, slotY + 40, g_MenuLabels[LABEL_LIMIT_LEVEL], TEXT_WHITE);
#endif
            SysMenuDrawDigitsWithoutLeadingZeroes(x + MAIN_LIMIT_X, slotY + MAIN_LIMIT_Y,
                                                  Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].limit_level,
                                                  1, TEXT_WHITE);
            setRECT(&rect, 0, 0, 256, 256);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
#ifndef RESULT_JAPANESE
            SysMenuDrawString(x + 186, slotY + 16, g_MenuLabels[LABEL_NEXT_LEVEL], TEXT_WHITE);
            SysMenuDrawString(x + 186, slotY + 37, g_MenuLabels[LABEL_LIMIT_LEVEL], TEXT_WHITE);
#endif
        }
    }
    SysMenuSetWindowRect(&win, x, y, 300, 190);
    SysMenuDrawWindow(&win);
    switch (g_MainMenuState) {
    case MAIN_MENU_OPENING:
        g_MenuSlidePos += g_MenuSlideStep;
        if (g_MenuSlidePos < SLIDE_REST) {
            g_MenuSlidePos = SLIDE_REST;
            g_MainMenuState = MAIN_MENU_OPEN;
        }
        break;
    case MAIN_MENU_CLOSING:
        g_MenuSlidePos += g_MenuSlideStep;
        if (g_MenuSlidePos > SLIDE_START) {
            g_MainMenuState = MAIN_MENU_END;
        }
        break;
    }
}

static void SysMenuShowFirstBuffer(void) {
    PutDispEnv(&g_MenuDispEnvs[0]);
    PutDrawEnv(&g_MenuDrawEnvs[1]);
}

// Runs the party menu until it is closed. A tutorial script plays the buttons itself,
// under a blinking label
s32 SysMenuShow(u8* tutorial) {
    s32 unused[2];
    u32 clut[0x1C0];
    MenuRect rect;
    u16 i;
    s32 frame;
    s32 state;
    s32 prevWidescreen = HostWidescreen();

    HostWidescreenSetScene(0);
    g_PartyMenuListState = MENU_LIST_OPEN;
    g_MainMenuState = MAIN_MENU_OPENING;
    g_PartyMenuPreviousMenuId = 0;
    g_PartyMenuSelectedMenuId = 0;
    g_PrevMenuId = YAMA_NONE;
    g_MenuId = YAMA_NONE;
    g_MenuDrawModePerString = 0;
    if (tutorial == NULL) {
        SysMenuSetPosAddWindow(0, 0, 0);
        g_TutorialActive = 0;
    } else {
        TutorialInit(tutorial);
        g_TutorialActive = 1;
    }
    // one bit per menu; the one tested here is in the low byte
    i = Savemap.memory_bank_1[BANK1_MENU_VISIBLE_LO];
    i |= Savemap.memory_bank_1[BANK1_MENU_VISIBLE_HI] << 8;
    if (i & (1 << (YAMA_EQIPMENU_MATERIA - 1))) {
        g_MateriaMenuVisible = 1;
    } else {
        g_MateriaMenuVisible = 0;
    }
    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY) {
            SysInitPlayerStatFromEquip(i);
            SysInitPlayerStatFromMateria((u8)i);
            SysCalcTotalLureGilPreempVal();
        }
    }
    SysMenuCreateDrawenvDispenv(g_MenuDrawEnvs, g_MenuDispEnvs);
    frame = 0;
    g_MenuSlidePos = SLIDE_START;
    g_MenuSlideStep = -3;
    SysMenuStoreCharacterClutToRam(clut);
    SysMenuLoadCharacterClutFromRam(g_PartyPortraitClut);
    g_MainMenuState = MAIN_MENU_OPENING;
    SysMenuInitInput();
    g_MenuRenderBufferIndex = 0;
    do {
        InputUpdateKeyStates();
        SysMenuSetPoly(g_MenuPolyBuffers[g_MenuRenderBufferIndex]);
        g_MenuOT = g_MenuOrderingTables[g_MenuRenderBufferIndex];
        ClearOTag(g_MenuOT, LEN(g_MenuOrderingTables[0]));
        SysMenuSetOtag(g_MenuOT);
        if (g_TutorialActive != 0 && g_MainMenuState != MAIN_MENU_END && (frame & 0x10)) {
            SysMenuDrawString(40, 206, g_MenuLabels[LABEL_TUTORIAL], TEXT_GREEN);
            SysMenuSetWindowRect(&rect, 32, 200, SysGetSingleStringWidth(g_MenuLabels[LABEL_TUTORIAL]) + 16, 24);
            SysMenuDrawWindow(&rect);
        }
        SysMenuDrawAddWindow();
        state = SysMenuGetMenuListState();
        if (state == MENU_LIST_CLOSING || state == MENU_LIST_SWITCHING || state == MENU_LIST_LEAVING_MENU) {
            g_MenuFuncs[g_PrevMenuId](frame);
        } else {
            g_MenuFuncs[g_MenuId](frame);
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&g_MenuDispEnvs[g_MenuRenderBufferIndex]);
        PutDrawEnv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
        DrawOTag(g_MenuOT);
        frame++;
        g_MenuRenderBufferIndex ^= 1;
    } while (g_MainMenuState != MAIN_MENU_END);
    SysMenuLoadCharacterClutFromRam(clut);
    SysMenuShowFirstBuffer();
    g_TutorialActive = 0;
    VSync(4);
    if (prevWidescreen) {
        HostWidescreenSetScene(1);
    }
    return 0;
}

void HandleNameMenu(s32 charId) {
    LoadMenuOvl(YAMA_NAMEMENU);
    do {
    } while (SystemCdromReadChain());
    VSync(30);
    NAMEMENU_Main(charId);
}

void HandlePartySelectMenu(s32 mode) {
    LoadMenuOvl(YAMA_FORMMENU_EVENT);
    do {
    } while (SystemCdromReadChain());
    FORMMENU_Main(mode);
}

void HandleShopMenu(s32 shopId) {
    LoadMenuOvl(YAMA_SHOPMENU);
    do {
    } while (SystemCdromReadChain());
    SHOPMENU_Main(shopId);
}

#ifdef RETAIL_MAIN_MENU
int HandleTitle(void) {
#else
static int HandleTitle(void) {
#endif
    LoadMenuOvl(YAMA_SAVEMENU_TITLE);
    do {
    } while (SystemCdromReadChain());
    return SAVEMENU_Title();
}

void HandleSaveMenu(void) {
    LoadMenuOvl(YAMA_SAVEMENU);
    do {
    } while (SystemCdromReadChain());
    SAVEMENU_Main();
}

void HandleStealBestMateria(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_StealBestMateria();
}

void HandleReturnStolenMateria(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_ReturnStolenMateria();
}

void HandleUnequipCharacterMateria(s32 charId) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_UnequipMateriaAndAccessory(charId);
}

void HandleRestoreCharacterMateria(s32 charId) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_RestoreCharacterEquipment(charId);
}

void HandleBackupCharacterMateria(s32 charId) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_BackupCharacterEquipment(charId);
}

void HandleLoadCoinTexture(void) {
    LoadMenuOvl(YAMA_ITEMMENU);
    do {
    } while (SystemCdromReadChain());
    ITEMMENU_LoadCoinTexture();
}

// EVTCMD_JENOVA_SYNTH_COPY_LEVELS: copies the levels of the characters available for the party, Aerith left out,
// to memory_bank_2 from 0xC4 on. The battle script of Jenova SYNTHESIS counts how many of these are 99 to scale the
// HP of Safer Sephiroth
void SnapshotPartyLevels(void) {
    s32 i;
    u16* present;
    for (i = 0, present = &Savemap.phs_visibility_mask; i < 8; i++) {
        if ((*present >> g_LevelSnapshotCharIds[i]) & 1) {
            Savemap.memory_bank_2[0xC4 + i] = Savemap.party[g_LevelSnapshotCharIds[i]].level;
        }
    }
}

void HandleScalePartyHp(void) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_ScalePartyHp();
}

void HandleMasterMateriaCheck(s32 kind) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_CheckMasterMateria(kind);
}

void HandleAddMasterMateria(s32 kind) {
    LoadMenuOvl(YAMA_BGINMENU);
    do {
    } while (SystemCdromReadChain());
    BGINMENU_AddMasterMateria(kind);
}

// Test launcher: the buttons held pick the shop, the title and save menus with the last
// items of the inventory filled, the party select or all the name entries; else it is
// the party menu
void SysMenuTestLauncher(void) {
    s32 keys = InputReadPadsRaw();
    s32 i;
    s32 j;
    s32 last;

    if (keys & PAD_L1) {
        HandleShopMenu(0);
    } else if (keys & PAD_R1) {
        HandleTitle();
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 6; j++) {
                last = MAX_INVENTORY_COUNT - 1 - i * 6;
                Savemap.inventory[last - j] = INV_ENTRY(MAX_INVENTORY_STACK, j + ITEM_POWER_SOURCE);
            }
        }
        HandleSaveMenu();
    } else if (keys & PAD_L2) {
        HandlePartySelectMenu(0);
    } else if (keys & PAD_R2) {
        for (i = 0; i < NUM_CHARACTERS; i++) {
            HandleNameMenu(i);
        }
        HandleNameMenu(100);
    } else {
        Savemap.memory_bank_1[BANK1_MENU_VISIBLE_LO] = 0xFF;
        Savemap.memory_bank_1[BANK1_MENU_VISIBLE_HI] = 0xFF;
        SysMenuShow(NULL);
    }
}

// Takes a number of one item out of the inventory. Returns the entry taken, or
// INV_EMPTY if there is none
u16 SysMenuRemoveItem(u16 item) {
    s32 id;
    u16 ret;
    s32 i;
    s32 count;
    u16 entry;
    s32 have;

    id = INV_ID(item);
    ret = INV_EMPTY;
    count = INV_COUNT(item);
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        entry = Savemap.inventory[i];
        if (entry != INV_EMPTY && id == INV_ID(entry)) {
            have = INV_COUNT(entry);
            if (count < have) {
                ret = INV_ENTRY(count, item);
                Savemap.inventory[i] = INV_ENTRY(have - count, id);
            } else {
                ret = entry;
                Savemap.inventory[i] = INV_EMPTY;
            }
            return ret;
        }
    }
    return ret;
}

// Returns the inventory entry of an item, or INV_EMPTY
u16 SysMenuSearchItem(s32 item) {
    u16 ret;
    s32 i;
    u16 entry;

    item = INV_ID(item);
    ret = INV_EMPTY;
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        entry = Savemap.inventory[i];
        if (entry != INV_EMPTY && item == INV_ID(entry)) {
            return entry;
        }
    }
    return ret;
}

static void SysMenuPlaySfx19F(void) { SysMenuSound(SFX_19F); } // unused in the original

void SysMenuAddItem(u16 item) {
    s32 id = INV_ID(item);
    s32 count = INV_COUNT(item);
    s32 i;
    u16 entry;

    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        entry = Savemap.inventory[i];
        if (entry != INV_EMPTY && id == INV_ID(entry)) {
            count += INV_COUNT(entry);
            if (count > MAX_INVENTORY_STACK) {
                count = MAX_INVENTORY_STACK;
            }
            Savemap.inventory[i] = INV_ENTRY(count, id);
            return;
        }
    }
    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        if (Savemap.inventory[i] == INV_EMPTY) {
            Savemap.inventory[i] = item;
            return;
        }
    }
}

// Returns -1, or the materia if there is no room for it
s32 SysMenuAddMateria(s32 materia) {
    s32 i;

    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == MATERIA_EMPTY) {
            Savemap.materia[i] = materia;
            if (SysMenuGetMateriaColor(MATERIA_ID(materia)) == MATERIA_COLOR_SUMMON) {
                Savemap.memory_bank_1[BANK1_MAGIC_TYPES_SHOWN] |= MATERIA_FOUND_SUMMON;
            }
            if (MATERIA_ID(materia) == MATERIA_ENEMY_SKILL) {
                Savemap.memory_bank_1[BANK1_MAGIC_TYPES_SHOWN] |= MATERIA_FOUND_ENEMY_SKILL;
            }
            return -1;
        }
    }
    return materia;
}

void SysResetObtainedMateria(void) { g_ObtainedMateriaCount = 0; }

static void SysPushObtainedMateria(u8 materiaId) {
    g_ObtainedMateria[g_ObtainedMateriaCount] = materiaId;
    g_ObtainedMateriaCount++;
}

// When there is no room, the least valuable materia makes place. Original bug: then the new one is neither
// announced on the results screen nor noted in BANK1_MAGIC_TYPES_SHOWN
void SysAddMateriaReplacingLowest(s32 materia) {
    s32 i;
    s32 lowestMateria;
    u32 lowestRank;
    u8 materiaId;

    materiaId = materia;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == MATERIA_EMPTY) {
            Savemap.materia[i] = materia;
            if (SysMenuGetMateriaColor(materiaId) == MATERIA_COLOR_SUMMON) {
                Savemap.memory_bank_1[BANK1_MAGIC_TYPES_SHOWN] |= MATERIA_FOUND_SUMMON;
            }
            if (materiaId == MATERIA_ENEMY_SKILL) {
                Savemap.memory_bank_1[BANK1_MAGIC_TYPES_SHOWN] |= MATERIA_FOUND_ENEMY_SKILL;
            }
            SysPushObtainedMateria(materiaId);
            return;
        }
    }
    lowestMateria = -1;
    lowestRank = 0xFF;
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (g_MateriaRanks[MATERIA_ID(Savemap.materia[i])] < lowestRank) {
            lowestRank = g_MateriaRanks[MATERIA_ID(Savemap.materia[i])];
            lowestMateria = Savemap.materia[i];
        }
    }
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == lowestMateria) {
            Savemap.materia[i] = materia;
            return;
        }
    }
}

// Both FIELD opcodes pass the packed materia and a mode. Every build ignores them.
// FIELD reads the return register of the empty search as a byte. Its value is undefined.
void SysMenuRemoveMateria(s32 materia, u8 mode) {}

void SysMenuSearchMateria(void) {}

// Always Cloud, whoever leads the party. Only the retail world map calls it.
s32 SysGetCloudLevel(s32 unused) { return Savemap.party[CHAR_CLOUD].level; }

// Returns the materia slots of the armor worn in a party slot, (u8*)0xFF if the slot is empty
u8* GetPartySlotArmorMateriaSlots(s32 partyId) {
    u8 battleCharId;
    u8* slots;

    battleCharId = Savemap.partyID[partyId];
    slots = (u8*)0xFF;
    if (battleCharId != CHAR_EMPTY) {
        u32 charId = g_BattleCharIdToCharId[battleCharId];
        slots = g_ArmorTable[Savemap.party[charId].armor].materiaSlot;
    }
    return slots;
}

// The same for the weapon
u8* GetPartySlotWeaponMateriaSlots(s32 partyId) {
    u8 battleCharId;
    u8* slots;

    battleCharId = Savemap.partyID[partyId];
    slots = (u8*)0xFF;
    if (battleCharId != CHAR_EMPTY) {
        u32 charId = g_BattleCharIdToCharId[battleCharId];
        slots = g_WeaponTable[Savemap.party[charId].weapon].materiaSlot;
    }
    return slots;
}

ArmorRecord* SysGetArmorAddressById(s32 armorId) { return &g_ArmorTable[armorId]; }

AccessoryRecord* SysGetAccessoryAddressById(s32 accessoryId) { return &g_AccessoryTable[accessoryId]; }

ActiveCharacterData* SysGetPartyPlayerStructureAddressByPartyId(s32 partyId) {
    if (Savemap.partyID[partyId] != CHAR_EMPTY) {
        return &g_ActiveCharacters[partyId];
    }
    return (ActiveCharacterData*)0xFF;
}

static void SysMenuNop3(void) {} // unused in the original

u8* GetCharacterName(s32 battleCharId) { return Savemap.party[g_BattleCharIdToCharId[battleCharId]].name; }

// The HP and MP functions change a party member and copy the result to the savemap
void SystemMenuRemoveHpByPartyId(s32 partyId, s32 amount) {
    s32 battleCharId = Savemap.partyID[partyId];
    s32 charId;
    s32 hp;

    if (battleCharId != CHAR_EMPTY) {
        charId = g_BattleCharIdToCharId[battleCharId];
        hp = g_ActiveCharacters[partyId].hp - amount;
        if (hp < 0) {
            g_ActiveCharacters[partyId].hp = 0;
        } else {
            g_ActiveCharacters[partyId].hp = hp;
        }
        Savemap.party[charId].curHP = g_ActiveCharacters[partyId].hp;
    }
}

void SystemMenuAddHpByPartyId(s32 partyId, s32 amount) {
    s32 battleCharId = Savemap.partyID[partyId];
    s32 charId;

    if (battleCharId != CHAR_EMPTY) {
        charId = g_BattleCharIdToCharId[battleCharId];
        g_ActiveCharacters[partyId].hp += amount;
        if (g_ActiveCharacters[partyId].hp > g_ActiveCharacters[partyId].maxHp) {
            g_ActiveCharacters[partyId].hp = g_ActiveCharacters[partyId].maxHp;
        }
        Savemap.party[charId].curHP = g_ActiveCharacters[partyId].hp;
    }
}

void SystemMenuRemoveMpByPartyId(s32 partyId, s32 amount) {
    s32 battleCharId = Savemap.partyID[partyId];
    s32 charId;
    s32 mp;

    if (battleCharId != CHAR_EMPTY) {
        charId = g_BattleCharIdToCharId[battleCharId];
        mp = g_ActiveCharacters[partyId].mp - amount;
        if (mp < 0) {
            g_ActiveCharacters[partyId].mp = 0;
        } else {
            g_ActiveCharacters[partyId].mp = mp;
        }
        Savemap.party[charId].curMP = g_ActiveCharacters[partyId].mp;
    }
}

void SystemMenuAddMpByPartyId(s32 partyId, s32 amount) {
    s32 battleCharId = Savemap.partyID[partyId];
    s32 charId;

    if (battleCharId != CHAR_EMPTY) {
        charId = g_BattleCharIdToCharId[battleCharId];
        g_ActiveCharacters[partyId].mp += amount;
        if (g_ActiveCharacters[partyId].mp > g_ActiveCharacters[partyId].maxMp) {
            g_ActiveCharacters[partyId].mp = g_ActiveCharacters[partyId].maxMp;
        }
        Savemap.party[charId].curMP = g_ActiveCharacters[partyId].mp;
    }
}

// Returns how much was taken
u32 SystemMenuRemovePartyGold(u32 amount) {
    u32 gil = Savemap.gil;

    if (gil < amount) {
        Savemap.gil = 0;
        return gil;
    }
    Savemap.gil = gil - amount;
    return amount;
}

void SystemMenuAddPartyGold(u32 amount) {
    u32 gil = Savemap.gil;
    u32 sum = gil + amount;

    if (sum < gil) {
        Savemap.gil = -1;
    } else {
        Savemap.gil = sum;
    }
}

s32 SystemMenuGetPartyGold(void) { return Savemap.gil; }

// The part of font pages 4 and 5 that SysMenuLoadAvatars overwrites with portraits
void SysMenuStoreFontPageVram(u32* image) {
    RECT rect;

    setRECT(&rect, 832, 388, 48, 120);
    StoreImage(&rect, image);
}

void SysMenuRestoreFontPageVram(u32* image) {
    RECT rect;

    setRECT(&rect, 832, 388, 48, 120);
    LoadImage(&rect, image);
}

// The rows that the CLUTs of the portraits are loaded to, one for each character
void SysMenuStoreAvatarClutVram(u32* image) {
    RECT rect;

    setRECT(&rect, 384, 0, 256, 9);
    StoreImage(&rect, image);
}

void SysMenuRestoreAvatarClutVram(u32* image) {
    RECT rect;

    setRECT(&rect, 384, 0, 256, 9);
    LoadImage(&rect, image);
}

void SysMenuLoadCharacterClutFromRam(u32* image) {
    RECT rect;

    setRECT(&rect, MENU_CLUT_X, MENU_CLUT_Y + PARTY_PORTRAIT_CLUT(0), 256, NUM_PARTY);
    LoadImage(&rect, image);
}

void SysMenuStoreCharacterClutToRam(u32* image) {
    RECT rect;

    setRECT(&rect, MENU_CLUT_X, MENU_CLUT_Y + PARTY_PORTRAIT_CLUT(0), 256, NUM_PARTY);
    StoreImage(&rect, image);
}

void MENU_LoadTim(u32* addr, s32 px, s32 py, s32 cx, s32 cy) {
    TIM_IMAGE tim;

    OpenTIM(addr);
    while (ReadTIM(&tim)) {
        if (tim.caddr) {
            tim.crect->x = cx;
            tim.crect->y = cy;
            LoadImage(tim.crect, tim.caddr);
            DrawSync(0);
        }
        if (tim.paddr) {
            tim.prect->x = px;
            tim.prect->y = py;
            LoadImage(tim.prect, tim.paddr);
            DrawSync(0);
        }
    }
}

// Loads the portraits of all the characters, to columns of five
void SysMenuLoadAvatars(void) {
    u8 dummy[8]; // unused, preserves stack layout
    u8 buf[0x1000];
    u32* dst;
    s32 i;
    s32* sectorOff;
    s32* length;
    s32 cx, cy;

    i = 0;
    dst = (u32*)buf;
    sectorOff = &g_AvatarFiles[FILE_SECTOR];
    length = &g_AvatarFiles[FILE_SIZE];
    for (; i < NUM_CHARACTERS; i++) {
        SysCdromLoadFile(sectorOff[i * 2], length[i * 2], dst, 0);
        cx = 832 + (i / 5) * 24;
        cy = 256 + (i % 5) * 48;
        MENU_LoadTim(dst, cx, cy, 384, i);
        DrawSync(0);
    }
}

void SysMenuLoadPartyPortraits(void) {
    RECT rect;
    s32 i;
    s32 portraitId;

    DrawSync(0);
    for (i = 0; i < NUM_PARTY; i++) {
        portraitId = Savemap.partyID[i];
        // Original quirk: partyID is u8 so portraitId == -1 is never true.
        if (portraitId == -1) {
            continue;
        }
        rect.w = 24;
        rect.h = 48;
        rect.x = 832;
        rect.y = 256;
        if (portraitId > 4) {
            rect.x = 856;
        } else {
            rect.x = 832;
        }
        rect.y = rect.y + (portraitId % 5) * 48;
        MoveImage(&rect, MENU_TPAGE_X, MENU_TPAGE_Y + PARTY_PORTRAIT_V(i));
        DrawSync(0);
        rect.x = 384;
        rect.y = portraitId;
        rect.w = 256;
        rect.h = 1;
        MoveImage(&rect, MENU_CLUT_X, MENU_CLUT_Y + PARTY_PORTRAIT_CLUT(i));
        DrawSync(0);
    }
    SysMenuStoreCharacterClutToRam(g_PartyPortraitClut);
    DrawSync(0);
}

// Unused in the original.
static void SysMenuNop4(void) {}

s32 SysMenuGetMateriaColor(s32 materiaId) {
    return g_MateriaColors[g_MateriaColorIndexes[g_MateriaData[materiaId & 0xFF].materiaType & 0xF]];
}

void SysMenuLoadPartyLimits(void) {
    do {
    } while (SystemCdromReadChain());
    LoadMenuOvl(YAMA_LIMTMENU);
    do {
    } while (SystemCdromReadChain());
    LIMTMENU_SetPartyLimits();
    g_PartyLimitsPending = 0;
}

void SysMenuLoadParty(void) {
    RECT rect;
    u32 clutBackup[0x480];
    u32 buf[0x400];
    s32 i;
    s32 battleCharId;
    s32* sectorOff;
    s32* length;

    do {
    } while (SystemCdromReadChain());
    DrawSync(0);
    SysMenuStoreAvatarClutVram(clutBackup);
    DrawSync(0);
    i = 0;
    sectorOff = &g_AvatarFiles[FILE_SECTOR];
    length = &g_AvatarFiles[FILE_SIZE];
    for (; i < NUM_PARTY; i++) {
        battleCharId = Savemap.partyID[i];
        if (battleCharId == CHAR_EMPTY) {
            continue;
        }
        SysInitPlayerStatFromEquip(i);
        SysInitPlayerStatFromMateria((u8)i);
        SysCalcTotalLureGilPreempVal();
        SysCdromLoadFile(sectorOff[battleCharId * 2], length[battleCharId * 2], buf, 0);
        MENU_LoadTim(buf, MENU_TPAGE_X, MENU_TPAGE_Y + PARTY_PORTRAIT_V(i), 384, i);
        DrawSync(0);
    }
    setRECT(&rect, 384, 0, 256, 3);
    StoreImage(&rect, g_PartyPortraitClut);
    DrawSync(0);
    SysMenuRestoreAvatarClutVram(clutBackup);
    DrawSync(0);
    VSync(6);
    do {
    } while (BreakDraw() == BREAK_DRAW_BUSY);
    do {
    } while (IsIdleGPU(1));
}

void SysMenuInit(void) {
    s32 i;
    u8* settings;
    u8* button;

    g_PartyLimitsPending = 0;
    InputInit();
    SysMenuLoadPartyLimits();
    HandleLoadCoinTexture();
    SysMenuLoadParty();
    i = LEN(Savemap.button_config) - 1;
    settings = &Savemap.battle_speed;
    button = &Savemap.button_config[LEN(Savemap.button_config) - 1];
    *settings = 128;
    Savemap.battle_msg_speed = 128;
    Savemap.field_msg_speed = 128;
    Savemap.config = 0x41; // stereo, recommended ATB
    for (; i >= 0; i--) {
        *button-- = i;
    }
}

// Party members with the Cat's Bell get 3 HP. Until the HP is full it is kept even
void SysUpdateCatsBell(void) {
    s32 i;
    s16 hp;

    for (i = 0; i < NUM_PARTY; i++) {
        if (Savemap.partyID[i] != CHAR_EMPTY &&
            Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[i]]].accessory + INV_TYPE_ACCESSORY_START ==
                ITEM_CATS_BELL) {
            SystemMenuAddHpByPartyId(i, 3);
            hp = g_ActiveCharacters[i].hp;
            if (hp != g_ActiveCharacters[i].maxHp) {
                g_ActiveCharacters[i].hp = hp & ~1;
                // Original quirk: indexes party[] directly without g_BattleCharIdToCharId.
                Savemap.party[Savemap.partyID[i]].curHP &= ~1;
            }
        }
    }
}
