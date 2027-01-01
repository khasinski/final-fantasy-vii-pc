//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"
#define MAX_EQUIP_ITEMS 48
#define NUM_GROWTH_TEXTS 4 // the row after them is for an unknown growth; the Spanish table ends before it
// Rows of the lists that are shown at once
#define EQUIP_LIST_ROWS 8
#define MATERIA_LIST_ROWS 10
#define SPELL_LIST_ROWS 3

#define MAGIC_COLUMNS 3
#define ENEMY_SKILL_COLUMNS 2

typedef enum {
    EQUIP_STATE_SLOT, // choosing what to change
    EQUIP_STATE_LIST, // choosing the new item
} EquipState;

typedef enum {
    EQUIP_KIND_WEAPON,
    EQUIP_KIND_ARMOR,
    EQUIP_KIND_ACCESSORY,
} EquipKind;

// States of the materia menu and their cursors in g_MateriaMenuTables. The last two are only cursors: the exchange
// screen is the one state MATERIA_STATE_EXCHANGE.
typedef enum {
    MATERIA_STATE_PANEL = 0,     // "Check" or "Arrange"
    MATERIA_STATE_SLOT = 1,      // the slots of the weapon and the armor
    MATERIA_STATE_INVENTORY = 3, // the materia to put into the slot
    MATERIA_STATE_COMMAND = 4,   // "Check": the commands of the character
    MATERIA_STATE_MAGIC = 5,     // and the spells behind them
    MATERIA_STATE_SUMMON = 6,
    MATERIA_STATE_ENEMY_SKILL = 7,
    MATERIA_STATE_ARRANGE = 8, // choosing a MateriaArrangeRow
    MATERIA_STATE_DISCARD = 9, // the materia to throw away
    MATERIA_STATE_DISCARD_CONFIRM = 10,
    MATERIA_STATE_EXCHANGE = 11,  // its cursor is the one of the inventory
    MATERIA_STATE_EXCHANGE_SLOTS, // one slot of a character
    MATERIA_STATE_EXCHANGE_ROW,   // all slots of the weapon, the armor or both
} MateriaState;

// Rows of the cursor of MATERIA_STATE_PANEL
enum { MATERIA_PANEL_CHECK, MATERIA_PANEL_ARRANGE };

typedef enum {
    MATERIA_SLOTS_WEAPON,
    MATERIA_SLOTS_ARMOR,
} MateriaSlotsRow;

typedef enum {
    SPELL_MAGIC,
    SPELL_SUMMON,
    SPELL_ENEMY_SKILL,
} SpellType;

typedef struct {
    SVECTOR normals[3];
    SVECTOR vertices[3];
} MateriaModelFace;

typedef struct {
    s32 count;
    MateriaModelFace faces[1];
    POLY_FT3 polys[2][1]; // for both frame buffers
} MateriaModel;

void MATERIA_Exit(void);
static void MateriaIdle(void);
static void MateriaModelInit();

#ifndef MENU_LOCALIZED
#define EQUIP_SLOT_LABEL SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_SLOTS, KERNEL_NAME)
#define EQUIP_GROWTH_LABEL SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_GROWTH, KERNEL_NAME)
#define EQUIP_ACCESSORY_X 198
#endif
#ifdef MENU_LOCALIZED
#include "../../../retail/eqipmenu/labels.inc"
#else
u8 g_EquipText[24][14] = {
    {0x05, 0x3F, 0x4D, 0xD5, 0xFF} /* "ぶ　き：" */,
    {0x09, 0x69, 0x0F, 0xD5, 0xFF} /* "ぼうぐ：" */,
    {0x6A, 0x4E, 0x5A, 0x54, 0x88, 0xD5, 0xFF} /* "アクセサリ：" */,
    {0x6A, 0x4E, 0x5A, 0x54, 0x88, 0xD5, 0xFF} /* "アクセサリ：" */,
    {0x61, 0x4B, 0x87, 0xFF} /* "ちから" */,
    {0x59, 0x01, 0x91, 0x55, 0xFF} /* "すばやさ" */,
    {0x5F, 0x6D, 0x89, 0xA3, 0x4F, 0xFF} /* "たいりょく" */,
    {0x5B, 0x6D, 0x57, 0x99, 0xFF} /* "せいしん" */,
    {0x7D, 0x89, 0xA3, 0x4F, 0xFF} /* "まりょく" */,
    {0x69, 0x99, 0xFF} /* "うん" */,
    {0x53, 0x69, 0x11, 0x4D, 0x89, 0xA3, 0x4F, 0xFF} /* "こうげきりょく" */,
    {0x83, 0x6D, 0x61, 0xA1, 0x69, 0x89, 0x63, 0xFF} /* "めいちゅうりつ" */,
    {0x09, 0x69, 0x0D, 0xA3, 0x89, 0xA3, 0x4F, 0xFF} /* "ぼうぎょりょく" */,
    {0x4B, 0x6D, 0x43, 0x89, 0x63, 0xFF} /* "かいひりつ" */,
    {0x7D, 0x49, 0x69, 0x53, 0x69, 0x11, 0x4D, 0xFF} /* "まほうこうげき" */,
    {0x7D, 0x49, 0x69, 0x09, 0x69, 0x0D, 0xA3, 0xFF} /* "まほうぼうぎょ" */,
    {0x7D, 0x49, 0x69, 0x4B, 0x6D, 0x43, 0x89, 0x63, 0xFF} /* "まほうかいひりつ" */,
    {0x7C, 0x64, 0x88, 0x6A, 0x6B, 0x73, 0xFF} /* "マテリアあな" */,
    {0x7C, 0x64, 0x88, 0x6A, 0x5B, 0x6D, 0x61, 0xA3, 0x69, 0xFF} /* "マテリアせいちょう" */,
    {0x73, 0x57, 0xFF} /* "なし" */,
    {0x63, 0x69, 0x17, 0xA3, 0x69, 0xFF} /* "つうじょう" */,
    {0x35, 0x01, 0x6D, 0xFF} /* "２ばい" */,
    {0x36, 0x01, 0x6D, 0xFF} /* "３ばい" */,
    {0x69, 0x99, 0x53, 0xFF} /* "うんこ" */,
};
#endif
s32 g_EquipColor[3] = {0, 0, 0xFF00}; // unused in the original
typedef enum {
    EQUIP_WND_HEADER = 0,
    EQUIP_WND_DESC = 1,
    EQUIP_WND_SLOTS = 2,
    EQUIP_WND_STATS = 3,
    EQUIP_WND_LIST = 4,
} EquipWindow;

typedef enum {
    MATERIA_WND_HEADER = 0,
    MATERIA_WND_DESC = 1,
    MATERIA_WND_INFO = 2,
    MATERIA_WND_LIST = 3,
    MATERIA_WND_PANEL = 4,
    MATERIA_WND_ARRANGE = 5,
    MATERIA_WND_DISCARD = 6,
} MateriaWindow;

typedef enum {
    MATERIA_ARRANGE_SORT = 0,
#ifdef MENU_EXCHANGE
    MATERIA_ARRANGE_EXCHANGE = 1,
    MATERIA_ARRANGE_REMOVE_ALL = 2,
    MATERIA_ARRANGE_DISCARD = 3,
#else
    MATERIA_ARRANGE_REMOVE_ALL = 1,
    MATERIA_ARRANGE_DISCARD = 2,
#endif
} MateriaArrangeRow;

MenuRect g_EquipWindows[5] = {
    {0, 5, 364, 56},
    {0, 61, 364, 24},
    {0, 81, 230, 52},
    {0, 125, 230, 96},
    {226, 81, 138, 140},
};
#ifdef MENU_LOCALIZED
#include "../../../retail/materia_labels.inc"
#define g_MateriaLockedText g_MateriaDiscardText[3]
#else
// question, yes, no
u8 g_MateriaDiscardText[3][16] = {
    {0x49, 0x99, 0x67, 0x69, 0x75, 0x3D, 0x59, 0x65, 0x65, 0x6D, 0x6D, 0x25, 0x59, 0x4B, 0xAF, 0xFF} /* "ほんとうに、すてていいですか？" */,
    {0x41, 0x6D, 0xFF} /* "はい" */,
    {0x6D, 0x6D, 0x6F, 0xFF} /* "いいえ" */,
};
u8 g_MateriaLockedText[16] = {0x5A, 0x44, 0xA6, 0x8E, 0x58, 0xDD, 0xCE, 0xCE, 0xCE, 0xCE, 0xCE, 0xCE, 0xDE, 0xFF} /* "セフィロス「・・・・・・」" */;
#include "../materia_labels.inc"
#endif
#ifdef MENU_EXCHANGE
s32 g_MateriaExchangeActive = 0;
#endif
s32 g_MateriaState = -1;
// commands, spells, MP cost
MenuRect g_MateriaCommandWindows[3] = {
    {28, 100, 0, 56},
    {28, 160, 251, 56},
    {0, 0, 69, 56},
};
// by the number of command columns less one
s16 g_MateriaCommandWidths[14] = {
    60, 104, 152, 192, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255,
};
MenuRect g_MateriaWindows[] = {
    {0, 5, 364, 68},
    {0, 73, 364, 24},
    {0, 93, 222, 128},
    {218, 93, 146, 128},
    {0, 93, 364, 128},
#ifdef MENU_EXCHANGE
    {148, 22, ARRANGE_WIDTH, 56},
#ifdef MENU_LOCALIZED
    {56, 17, 224, 51},
#else
    {88, 17, 172, 51},
#endif
#else
    {148, 22, 64, 44},
    {88, 17, 172, 51},
    {0, 0, 0, 0},
#endif
};
#ifdef MENU_EXCHANGE
MenuRect g_ExchangeWindows[4] = {
    {0, 5, 300, 24},
    {0, 29, 364, 24},
    {218, 53, 146, 168},
    {199, 53, 19, 168},
};
s32 g_ExchangeFocus = 0;
s32 g_ExchangeRow = 0;
s32 g_ExchangeTop = 0;
s32 g_ExchangeScroll = 0;
s32 g_ExchangeScrolling = 0;
s32 g_ExchangePicked = 0;
s32 g_ExchangeUnused[2] = {0, 0}; // never read
#endif
u16 g_MateriaModelAngle[6] = {0, 0, 0, 0, 0, 0};
s32 g_MateriaModelZ[3] = {1024, 0, 4096};
u8 g_EquipItemList[424];        // what the character can wear, from 0 for each kind
MenuTable g_EquipMenuTables[4]; // by EquipState
s32 g_EquipPartySlot;
s32 g_EquipState;
s32 g_EquipChanged;
MenuScrollbar g_EquipScrollbar;
s32 g_EquipItemCount;
MateriaInfo* g_MateriaMenuInfo;
s32 g_MateriaCharId;
#if defined(EQUIP_OWN_POLYS) && !defined(__psyz)
extern _Alignas(16) u8 g_MateriaPolyBuffer[2][HOST_PACKETS(0x3500)]; // for both frame buffers
#else
_Alignas(16) u8 g_MateriaPolyBuffer[2][HOST_PACKETS(0x3500)];
#endif
#ifdef MENU_EXCHANGE
typedef struct {
    u8 info[128];
    MenuTable cursors[16];
} MateriaMenuWork;

MateriaMenuWork g_MateriaMenuWork;
#define g_MateriaMenuTables g_MateriaMenuWork.cursors
#define g_MateriaInfoBuffer g_MateriaMenuWork.info
#else
u8 g_MateriaInfoBuffer[128];
MenuTable g_MateriaMenuTables[16];
#endif
s32 g_MateriaPartySlot;
u8 g_MateriaWork[4]; // unused in the original
s32 g_MateriaSelectedId;
s32 g_MateriaFrame;
SavePartyMember* g_MateriaParty;
ActiveCharCommandMenu* g_MateriaCommands;
MenuScrollbar g_MateriaScrollbar;
u8 g_MateriaBuffer[32916]; // unused in the original

#define PlaySfx EquipPlaySfx
#include "../menu_sound.inc"
#undef PlaySfx

// Unused in the original.
static void EquipStub(void) { SysMenuNop(); }

#define DrawEmptySlots EquipDrawMateriaSlots
#include "../empty_slots.inc"
#undef DrawEmptySlots

// Lists what the character can wear of one kind.
static void EquipBuildItemList(s32 kind) {
    s32 i;
    s32 n;
    s32 id;
    u16 item;

    switch (kind) {
    case EQUIP_KIND_WEAPON:
        for (i = 0, n = 0; i < MAX_INVENTORY_COUNT; i++) {
            item = Savemap.inventory[i];
            if (item != INV_EMPTY) {
                id = INV_ID(item);
                if (id >= INV_TYPE_WEAPON_START && id < INV_TYPE_WEAPON_END) {
                    id -= INV_TYPE_WEAPON_START;
                    if ((g_WeaponTable[id].equipMask >> Savemap.partyID[g_EquipPartySlot]) & 1) {
                        g_EquipItemList[n++] = id;
                    }
                }
            }
        }
        break;
    case EQUIP_KIND_ARMOR:
        for (i = 0, n = 0; i < MAX_INVENTORY_COUNT; i++) {
            item = Savemap.inventory[i];
            if (item != INV_EMPTY) {
                id = INV_ID(item);
                if (id >= INV_TYPE_ARMOR_START && id < INV_TYPE_ARMOR_END) {
                    id -= INV_TYPE_ARMOR_START;
                    if ((g_ArmorTable[id].equipMask >> Savemap.partyID[g_EquipPartySlot]) & 1) {
                        g_EquipItemList[n++] = id;
                    }
                }
            }
        }
        break;
    case EQUIP_KIND_ACCESSORY:
        for (i = 0, n = 0; i < MAX_INVENTORY_COUNT; i++) {
            item = Savemap.inventory[i];
            if (item != INV_EMPTY) {
                id = INV_ID(item);
                // Original checks +64 instead of NUM_ACCESSORIES (32); harmless for valid item ids.
                if (id >= INV_TYPE_ACCESSORY_START && id < INV_TYPE_ACCESSORY_START + 64) {
                    id -= INV_TYPE_ACCESSORY_START;
                    if ((g_AccessoryTable[id].equipMask >> Savemap.partyID[g_EquipPartySlot]) & 1) {
                        g_EquipItemList[n++] = id;
                    }
                }
            }
        }
        break;
    }
    g_EquipItemCount = n;
    for (; n < MAX_EQUIP_ITEMS; n++) {
        g_EquipItemList[n] = 0xFF;
    }
}

void EQIPMENU_Init(void) {
    g_EquipState = EQUIP_STATE_SLOT;
    g_EquipChanged = 0;
    g_EquipPartySlot = g_MenuPartySlot;
    SysMenuSetCursorMovement(&g_EquipMenuTables[EQUIP_STATE_SLOT], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE, WRAP_SAME,
                             SCROLL_NONE);
    SysMenuSetCursorMovement(&g_EquipMenuTables[EQUIP_STATE_LIST], 0, 0, 1, EQUIP_LIST_ROWS, 0, 0, 1, 16, 0, 0,
                             WRAP_NONE, WRAP_NONE, SCROLL_NONE);
}

// Unused in the original.
static void EquipDummy(void) {}

static inline s32 EquipStatColor(s32 current, s32 next) {
    if (current < next) {
        return TEXT_YELLOW;
    }
    if (next < current) {
        return TEXT_RED;
    }
    return TEXT_WHITE;
}

// Draws the values of the weapon and the armor and, while an item is being
// chosen, those of the new one. The magic attack is always shown as 0.
static void EquipDrawStats(s32 x, s32 y) {
    s32 i;
    s32 id;
    s32 oldAttack, oldHit, oldDefense, oldEvade, oldMagicAttack, oldMagicDefense, oldMagicEvade;
    s32 attack, hit, defense, evade, magicAttack, magicDefense, magicEvade;
    s32 n;

    id = Savemap.partyID[g_EquipPartySlot];
#ifdef MENU_LOCALIZED
    for (i = 0; i < 7; i++) {
        SysMenuDrawString(x, y + i * 12 - 3, g_EquipText[EQUIP_TEXT_STATS + i], TEXT_CYAN);
    }
#endif
    for (i = 0; i < 7; i++) {
#ifndef MENU_LOCALIZED
        SysMenuDraw8widthFont(x, y + i * 12, g_EquipText[EQUIP_TEXT_STATS + i], TEXT_CYAN);
#endif
        SysMenuDrawSingleFontLetter(x + 116, y + i * 12, FONT_ARROW, TEXT_CYAN);
    }
    attack = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[id]].weapon].attack;
    oldAttack = attack;
    hit = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[id]].weapon].attackPercent;
    oldHit = hit;
    defense = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[id]].armor].defense;
    oldDefense = defense;
    evade = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[id]].armor].defensePercent;
    oldEvade = evade;
    magicDefense = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[id]].armor].magicDefense;
    oldMagicDefense = magicDefense;
    magicEvade = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[id]].armor].magicDefensePercent;
    oldMagicEvade = magicEvade;
    magicAttack = 0;
    oldMagicAttack = magicAttack;
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y, attack, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 12, hit, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 24, defense, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 36, evade, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 48, magicAttack, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 60, magicDefense, 3, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 88, y + 72, magicEvade, 3, TEXT_WHITE);
    if (g_EquipState != EQUIP_STATE_SLOT) {
        if (g_EquipMenuTables[EQUIP_STATE_SLOT].row != EQUIP_KIND_ACCESSORY) {
            switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
            case EQUIP_KIND_WEAPON:
                n = g_EquipItemList[CURSOR_ROW(g_EquipMenuTables[EQUIP_STATE_LIST])];
                attack = g_WeaponTable[n].attack;
                hit = g_WeaponTable[n].attackPercent;
                break;
            case EQUIP_KIND_ARMOR:
                n = g_EquipItemList[CURSOR_ROW(g_EquipMenuTables[EQUIP_STATE_LIST])];
                defense = g_ArmorTable[n].defense;
                evade = g_ArmorTable[n].defensePercent;
                magicDefense = g_ArmorTable[n].magicDefense;
                magicEvade = g_ArmorTable[n].magicDefensePercent;
                break;
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y, attack, 3, EquipStatColor(oldAttack, attack));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 12, hit, 3, EquipStatColor(oldHit, hit));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 24, defense, 3, EquipStatColor(oldDefense, defense));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 36, evade, 3, EquipStatColor(oldEvade, evade));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 48, magicAttack, 3,
                                              EquipStatColor(oldMagicAttack, magicAttack));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 60, magicDefense, 3,
                                              EquipStatColor(oldMagicDefense, magicDefense));
        SysMenuDrawDigitsWithoutLeadingZeroes(x + 130, y + 72, magicEvade, 3,
                                              EquipStatColor(oldMagicEvade, magicEvade));
    }
}

// Like the other functions here that are s32 without a return statement it returns nothing of use.
s32 EQIPMENU_Update(s32 frame) {
    RECT unused; // only takes up stack space
    RECT rect;
    SavePartyMember* chars;
    s32 i;
    s32 n;
    s32 item;
    s32 equipmentValue; // Growth row while drawing, previous item ID when swapping.
    s32 x, y;
    const char* name;
    s32 id;
    u8* slots;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
#if defined(EQUIP_OWN_POLYS) && !defined(__psyz)
    SysMenuSavePoly();
    SysMenuSetPoly(g_MateriaPolyBuffer[g_MenuRenderBufferIndex]);
#endif
    id = g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]];
    chars = Savemap.party;
    if (g_EquipState == EQUIP_STATE_LIST) {
        if (g_EquipItemCount > EQUIP_LIST_ROWS) {
            g_EquipScrollbar.visibleRows = EQUIP_LIST_ROWS;
            g_EquipScrollbar.totalRows = g_EquipItemCount;
            g_EquipScrollbar.topRow = g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset;
            g_EquipScrollbar.track.x = 352;
            g_EquipScrollbar.track.y = 85;
            g_EquipScrollbar.track.w = 10;
            g_EquipScrollbar.track.h = 133;
            SysMenuDrawScrollbar(&g_EquipScrollbar);
        }
        SysMenuDebugMark(9);
        n = EQUIP_LIST_ROWS;
        if (g_EquipItemCount <= EQUIP_LIST_ROWS) {
            n = g_EquipItemCount;
        }
        if (g_EquipMenuTables[EQUIP_STATE_LIST].scrolling != 0) {
            n++;
        }
        for (i = 0; i < n; i++) {
            switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
            case EQUIP_KIND_WEAPON:
                item = g_EquipItemList[i + g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset] + INV_TYPE_WEAPON_START;
                break;
            case EQUIP_KIND_ARMOR:
                item = g_EquipItemList[i + g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset] + INV_TYPE_ARMOR_START;
                break;
            case EQUIP_KIND_ACCESSORY:
                item = g_EquipItemList[i + g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset] + INV_TYPE_ACCESSORY_START;
                break;
            }
            name = SysGetItemName(item);
            x = i * 16;
            y = g_EquipMenuTables[EQUIP_STATE_LIST].scrollAnimY * 4 + 90;
            SysMenuDrawString(246, x + y, name, TEXT_WHITE);
        }
    }
    setRECT(&rect, 178, 85, 186, 133);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    switch (g_EquipState) {
    case EQUIP_STATE_SLOT:
        SysMenuDrawCursor(124, (g_EquipMenuTables[EQUIP_STATE_SLOT].row * 16 + 13));
        if (g_EquipMenuTables[EQUIP_STATE_SLOT].row != EQUIP_KIND_ACCESSORY) {
            SysMenuDrawString(16, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, EQUIP_SLOT_LABEL, TEXT_CYAN);
            SysMenuDrawString(16, g_EquipWindows[EQUIP_WND_SLOTS].y + 30, EQUIP_GROWTH_LABEL, TEXT_CYAN);
            switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
            case EQUIP_KIND_WEAPON:
                item = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].weapon;
                EquipDrawMateriaSlots(92, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, g_WeaponTable[item].materiaSlot);
                equipmentValue = g_WeaponTable[item].materiaGrowth;
                break;
            case EQUIP_KIND_ARMOR:
                item = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].armor;
                EquipDrawMateriaSlots(92, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, g_ArmorTable[item].materiaSlot);
                equipmentValue = g_ArmorTable[item].materiaGrowth;
                break;
            }
            if (equipmentValue >= NUM_GROWTH_TEXTS) {
                equipmentValue = NUM_GROWTH_TEXTS;
            } else if (equipmentValue < 0) {
                equipmentValue = NUM_GROWTH_TEXTS;
            }
            SysMenuDrawString(146 - SysGetSingleStringWidth(g_EquipText[EQUIP_TEXT_GROWTH + equipmentValue]) / 2,
                              g_EquipWindows[EQUIP_WND_SLOTS].y + 30, g_EquipText[EQUIP_TEXT_GROWTH + equipmentValue],
                              TEXT_WHITE);
        }
        break;
    case EQUIP_STATE_LIST:
        if (frame & 2) {
            SysMenuDrawCursor(124, (g_EquipMenuTables[EQUIP_STATE_SLOT].row * 16 + 13));
        }
        SysMenuDrawCursor(221, g_EquipMenuTables[EQUIP_STATE_LIST].row * 16 + 92);
        if (g_EquipMenuTables[EQUIP_STATE_SLOT].row != EQUIP_KIND_ACCESSORY) {
            SysMenuDrawString(16, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, EQUIP_SLOT_LABEL, TEXT_CYAN);
            SysMenuDrawString(16, g_EquipWindows[EQUIP_WND_SLOTS].y + 30, EQUIP_GROWTH_LABEL, TEXT_CYAN);
            switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
            case EQUIP_KIND_WEAPON:
                item = g_EquipItemList[CURSOR_ROW(g_EquipMenuTables[EQUIP_STATE_LIST])];
                EquipDrawMateriaSlots(92, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, g_WeaponTable[item].materiaSlot);
                equipmentValue = g_WeaponTable[item].materiaGrowth;
                break;
            case EQUIP_KIND_ARMOR:
                item = g_EquipItemList[CURSOR_ROW(g_EquipMenuTables[EQUIP_STATE_LIST])];
                EquipDrawMateriaSlots(92, g_EquipWindows[EQUIP_WND_SLOTS].y + 10, g_ArmorTable[item].materiaSlot);
                equipmentValue = g_ArmorTable[item].materiaGrowth;
                break;
            }
            if (equipmentValue >= NUM_GROWTH_TEXTS) {
                equipmentValue = NUM_GROWTH_TEXTS;
            } else if (equipmentValue < 0) {
                equipmentValue = NUM_GROWTH_TEXTS;
            }
            SysMenuDrawString(146 - SysGetSingleStringWidth(g_EquipText[EQUIP_TEXT_GROWTH + equipmentValue]) / 2,
                              g_EquipWindows[EQUIP_WND_SLOTS].y + 30, g_EquipText[EQUIP_TEXT_GROWTH + equipmentValue],
                              TEXT_WHITE);
        }
        break;
    }
    SysMenuDebugMark(8);
    for (i = 0; i < 3; i++) {
#ifdef MENU_LOCALIZED
        SysMenuDrawString(150, i * 16 + 11, g_EquipText[i], TEXT_CYAN);
#else
        SysMenuDraw8widthFont(150, i * 16 + 14, g_EquipText[i], TEXT_CYAN);
#endif
    }
    EquipDrawStats(32, g_EquipWindows[EQUIP_WND_STATS].y + 12);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawPartyStatus(66, 13, g_EquipPartySlot);
    SysMenuDrawPartyPortrait(10, 9, g_EquipPartySlot);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDebugMark(10);
    SysMenuDrawString(182, 11, SysGetItemName(chars[id].weapon + INV_TYPE_WEAPON_START), TEXT_WHITE);
    SysMenuDrawString(182, 27, SysGetItemName(chars[id].armor + INV_TYPE_ARMOR_START), TEXT_WHITE);
    if (chars[id].accessory != ACCESSORY_NONE) {
        SysMenuDrawString(EQUIP_ACCESSORY_X, 43, SysGetItemName(chars[id].accessory + INV_TYPE_ACCESSORY_START),
                          TEXT_WHITE);
    }
#if defined(EQUIP_OWN_POLYS) && !defined(__psyz)
    SysMenuRestorePoly();
#endif
    if (g_EquipState == EQUIP_STATE_LIST) {
        switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
        case EQUIP_KIND_WEAPON:
            SysMenuDrawString(24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                              SysKernGetString(STRING_ITEM,
                                               g_EquipItemList[g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset +
                                                               g_EquipMenuTables[EQUIP_STATE_LIST].row] +
                                                   INV_TYPE_WEAPON_START,
                                               KERNEL_DESCRIPTION),
                              TEXT_WHITE);
            break;
        case EQUIP_KIND_ARMOR:
            SysMenuDrawString(24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                              SysKernGetString(STRING_ITEM,
                                               g_EquipItemList[g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset +
                                                               g_EquipMenuTables[EQUIP_STATE_LIST].row] +
                                                   INV_TYPE_ARMOR_START,
                                               KERNEL_DESCRIPTION),
                              TEXT_WHITE);
            break;
        case EQUIP_KIND_ACCESSORY:
            SysMenuDrawString(24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                              SysKernGetString(STRING_ITEM,
                                               g_EquipItemList[g_EquipMenuTables[EQUIP_STATE_LIST].rowOffset +
                                                               g_EquipMenuTables[EQUIP_STATE_LIST].row] +
                                                   INV_TYPE_ACCESSORY_START,
                                               KERNEL_DESCRIPTION),
                              TEXT_WHITE);
            break;
        }
    } else {
        switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
        case EQUIP_KIND_WEAPON:
            SysMenuDrawString(
                24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                SysKernGetString(STRING_ITEM,
                                 Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].weapon +
                                     INV_TYPE_WEAPON_START,
                                 KERNEL_DESCRIPTION),
                TEXT_WHITE);
            break;
        case EQUIP_KIND_ARMOR:
            SysMenuDrawString(
                24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                SysKernGetString(STRING_ITEM,
                                 Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].armor +
                                     INV_TYPE_ARMOR_START,
                                 KERNEL_DESCRIPTION),
                TEXT_WHITE);
            break;
        case EQUIP_KIND_ACCESSORY:
            if (Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].accessory != ACCESSORY_NONE) {
                SysMenuDrawString(
                    24, g_EquipWindows[EQUIP_WND_DESC].y + 6,
                    SysKernGetString(
                        STRING_ITEM,
                        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_EquipPartySlot]]].accessory +
                            INV_TYPE_ACCESSORY_START,
                        KERNEL_DESCRIPTION),
                    TEXT_WHITE);
            }
            break;
        }
    }
    for (n = 0; n < 5; n++) {
        SysMenuDrawWindow(&g_EquipWindows[n]);
    }
    if (SysMenuGetMenuListState() == MENU_LIST_CLOSED) {
        SysMenuHandleButtons(&g_EquipMenuTables[g_EquipState]);
        switch (g_EquipState) {
        case EQUIP_STATE_SLOT:
            if (g_Pad0KeysRepeat & PAD_L1) {
                do {
                    if (--g_EquipPartySlot < 0) {
                        g_EquipPartySlot = NUM_PARTY - 1;
                    }
                } while (Savemap.partyID[g_EquipPartySlot] == CHAR_EMPTY);
            } else if (g_Pad0KeysRepeat & PAD_R1) {
                do {
                    if (++g_EquipPartySlot >= NUM_PARTY) {
                        g_EquipPartySlot = 0;
                    }
                } while (Savemap.partyID[g_EquipPartySlot] == CHAR_EMPTY);
            }
            if (g_Pad0KeysRepeat & PAD_CROSS) {
                if (g_EquipChanged != 0 && (g_MateriaMenuUnlocked != 0 || g_MateriaMenuVisible != 0)) {
                    EquipPlaySfx(SFX_MENU_CURSOR_MOVE);
                    SysMenuSetMenuListAnimation(MENU_LIST_SWITCHING, YAMA_EQIPMENU_MATERIA);
                    SysMenuLoadMenuFileById(YAMA_EQIPMENU_MATERIA);
                    g_MenuPartySlot = g_EquipPartySlot;
                } else {
                    EquipPlaySfx(SFX_MENU_BACK);
                    SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
                    SysMenuLoadMenuFileById(YAMA_NONE);
                }
            } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
                EquipBuildItemList(g_EquipMenuTables[EQUIP_STATE_SLOT].row);
                if (g_EquipItemCount == 0 || (Savemap.memory_bank_3[BANK3_EQUIPMENT_LOCKED] & EQUIPMENT_LOCKED)) {
                    EquipPlaySfx(SFX_MENU_BAD);
                } else {
                    EquipPlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_EquipState = EQUIP_STATE_LIST;
                    n = EQUIP_LIST_ROWS;
                    if (g_EquipItemCount <= EQUIP_LIST_ROWS) {
                        n = g_EquipItemCount;
                    }
                    SysMenuSetCursorMovement(&g_EquipMenuTables[EQUIP_STATE_LIST], 0, 0, 1, n, 0, 0, 1,
                                             g_EquipItemCount, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
                }
            } else if ((g_Pad0KeysRepeat & PAD_SQUARE) && (g_MateriaMenuUnlocked != 0 || g_MateriaMenuVisible != 0)) {
                EquipPlaySfx(SFX_MENU_CURSOR_MOVE);
                SysMenuSetMenuListAnimation(MENU_LIST_SWITCHING, YAMA_EQIPMENU_MATERIA);
                SysMenuLoadMenuFileById(YAMA_EQIPMENU_MATERIA);
                g_MenuPartySlot = g_EquipPartySlot;
            } else if ((g_Pad0KeysRepeat & PAD_TRIANGLE) &&
                       !(Savemap.memory_bank_3[BANK3_EQUIPMENT_LOCKED] & EQUIPMENT_LOCKED) &&
                       g_EquipMenuTables[EQUIP_STATE_SLOT].row == EQUIP_KIND_ACCESSORY) {
                EquipPlaySfx(SFX_MENU_BACK);
                if (chars[id].accessory != ACCESSORY_NONE) {
                    SysMenuAddItem((chars[id].accessory + INV_TYPE_ACCESSORY_START) | INV_STACK(1));
                }
                chars[id].accessory = ACCESSORY_NONE;
                SysInitPlayerStatFromEquip(g_EquipPartySlot);
                SysInitPlayerStatFromMateria((u8)g_EquipPartySlot);
                SysCalcTotalLureGilPreempVal();
            }
            break;
        case EQUIP_STATE_LIST:
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                EquipPlaySfx(SFX_MENU_EQUIP);
                g_EquipState = EQUIP_STATE_SLOT;
                item = g_EquipItemList[CURSOR_ROW(g_EquipMenuTables[EQUIP_STATE_LIST])];
                switch (g_EquipMenuTables[EQUIP_STATE_SLOT].row) {
                case EQUIP_KIND_WEAPON:
                    equipmentValue = chars[id].weapon;
                    chars[id].weapon = item;
                    slots = g_WeaponTable[item].materiaSlot;
                    g_EquipChanged = 1;
                    equipmentValue += INV_TYPE_WEAPON_START;
                    item += INV_TYPE_WEAPON_START;
                    for (n = 0; n < NUM_MATERIA_ROW; n++) {
                        if (slots[n] == SLOT_NONE && chars[id].materia_weapon[n] != MATERIA_EMPTY) {
                            SysResetObtainedMateria();
                            SysAddMateriaReplacingLowest(chars[id].materia_weapon[n]);
                            SysResetObtainedMateria();
                            chars[id].materia_weapon[n] = MATERIA_EMPTY;
                        }
                    }
                    SysMenuAddItem(equipmentValue | INV_STACK(1));
                    break;
                case EQUIP_KIND_ARMOR:
                    equipmentValue = chars[id].armor;
                    chars[id].armor = item;
                    g_EquipChanged = 1;
                    equipmentValue += INV_TYPE_ARMOR_START;
                    item += INV_TYPE_ARMOR_START;
                    slots = GetPartySlotArmorMateriaSlots(g_EquipPartySlot);
                    for (n = 0; n < NUM_MATERIA_ROW; n++) {
                        if (slots[n] == SLOT_NONE && chars[id].materia_armor[n] != MATERIA_EMPTY) {
                            SysResetObtainedMateria();
                            SysAddMateriaReplacingLowest(chars[id].materia_armor[n]);
                            SysResetObtainedMateria();
                            chars[id].materia_armor[n] = MATERIA_EMPTY;
                        }
                    }
                    SysMenuAddItem(equipmentValue | INV_STACK(1));
                    break;
                case EQUIP_KIND_ACCESSORY:
                    equipmentValue = chars[id].accessory;
                    chars[id].accessory = item;
                    if (equipmentValue != ACCESSORY_NONE) {
                        equipmentValue += INV_TYPE_ACCESSORY_START;
                        SysMenuAddItem(equipmentValue | INV_STACK(1));
                    }
                    item += INV_TYPE_ACCESSORY_START;
                    break;
                }
                SysMenuRemoveItem(item | INV_STACK(1));
                SysInitPlayerStatFromEquip(g_EquipPartySlot);
                SysInitPlayerStatFromMateria((u8)g_EquipPartySlot);
                SysCalcTotalLureGilPreempVal();
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                g_EquipState = EQUIP_STATE_SLOT;
            }
            break;
        }
    }
    return 0;
}

void EQIPMENU_Exit(void) {}

#define PlaySfx MateriaPlaySfx
#include "../menu_sound.inc"
#undef PlaySfx

static u32 MateriaIsNegative(u32 x) { return x >> 31; }

static s32 MateriaAbs(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

// MateriaDrawInfo describes a materia, MateriaDrawStats lists its stat changes.
#include "../materia_info.inc"

// Fills the window next to a spell list: the MP cost of the spell, how often it
// can be used with All and Quadra Magic, and the MP of the character.
static void MateriaDrawSpellCost(s32 x, s32 y, s32 slot, s32 partySlot, s32 type) {
    MagicRecord* list;

    x += 12;
    SysMenuDrawTexturedRect(x + 3, y, 0, 16, 40, 16, 1, 0);
    switch (type) {
    case SPELL_MAGIC:
        list = &g_ActiveCharacters[partySlot].enabledMagic[MAGIC_START];
        if (list[slot].id != MAGIC_NONE && list[slot].allAttacksLeft != 0) {
#ifdef MENU_LOCALIZED
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
            SysMenuDrawString(x - 5, y + 39, SysKernGetString(STRING_COMMAND, COMMAND_TEXT_ALL, KERNEL_NAME),
                              TEXT_WHITE);
#else
            SysMenuDrawTexturedRect(x + 11, y + 42, 120, 16, 8, 10, 7, 0);
#endif
        }
        break;
    case SPELL_SUMMON:
        list = &g_ActiveCharacters[partySlot].enabledMagic[SUMMON_START];
#ifndef MENU_LOCALIZED
        if (list[slot].id != MAGIC_NONE && list[slot].allAttacksLeft != 0) {
            SysMenuDraw8widthFont(x + 3, y + 42, SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ALL, KERNEL_NAME),
                                  TEXT_WHITE);
        }
#endif
        break;
    case SPELL_ENEMY_SKILL:
        list = &g_ActiveCharacters[partySlot].enabledMagic[ENEMY_SKILL_START];
        break;
    }
    if (list[slot].id != MAGIC_NONE) {
        if (type != SPELL_ENEMY_SKILL) {
            if (list[slot].quadraAttacksLeft != 0) {
#ifdef MENU_LOCALIZED
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
                SysMenuDrawString(x - 5, y + 28, SysKernGetString(STRING_COMMAND, COMMAND_TEXT_QUADRA, KERNEL_NAME),
                                  TEXT_WHITE);
#endif
                if (list[slot].quadraAttacksLeft != SPELL_COUNT_INFINITE) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(x + 19, y + 30, list[slot].quadraAttacksLeft, 2, TEXT_WHITE,
                                                          0);
                } else {
                    SysMenuDrawTexturedRect(x + 19, y + 30, 144, 96, 16, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 35, y + 30, 120, 8, 8, 8, 7, 0);
#ifndef MENU_LOCALIZED
                SysMenuDrawTexturedRect(x + 11, y + 30, 112, 16, 8, 10, 7, 0);
#endif
            }
            if (list[slot].allAttacksLeft != 0) {
                if (list[slot].allAttacksLeft != SPELL_COUNT_INFINITE) {
                    SysMenuDrawDigitsWithoutLeadingZeroes(x + 19, y + 42, list[slot].allAttacksLeft, 2, TEXT_WHITE, 0);
                } else {
                    SysMenuDrawTexturedRect(x + 19, y + 42, 144, 96, 16, 8, 6, 0);
                }
                SysMenuDrawTexturedRect(x + 35, y + 42, 120, 8, 8, 8, 7, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(x, y + 18, list[slot].mpCost, 3, TEXT_WHITE);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + 25, y + 18, g_ActiveCharacters[partySlot].mp, 3, TEXT_WHITE);
    SysMenuDrawTexturedRect(x + 21, y + 18, 216, 0, 4, 8, 1, 0);
}

typedef s32 SortItem;
#include "../quicksort.inc"

static void SwapMateria(s32* a, s32* b) {
    s32 t = *a;

    *a = *b;
    *b = t;
}

#ifdef MENU_EXCHANGE
#define SORT_KEY_EMPTY_SLOT 128 // behind every color

// Sort by color, then by descending materia ID and AP within a color.
static s32 MateriaCompareKeys(u8 typeA, u8 typeB, u32 keyA, u32 keyB) {
    if (typeA == typeB) {
        if (keyA == keyB) {
            return 0;
        }
        if (keyA > keyB) {
            return -1;
        }
        return 1;
    }
    if (typeA > typeB) {
        return 1;
    }
    return -1;
}

static s16 MateriaCompareByType(u16 a, u16 b, s32** items) {
    u8 typeA, typeB;
    u32 keyA, keyB;

    if ((*items)[a] == MATERIA_EMPTY) {
        typeA = SORT_KEY_EMPTY_SLOT;
        keyA = 0;
    } else {
        typeA = SysMenuGetMateriaColor((*items)[a]);
        keyA = MATERIA_AP((*items)[a]) + ((u32)(*items)[a] << 24);
    }
    if ((*items)[b] == MATERIA_EMPTY) {
        typeB = SORT_KEY_EMPTY_SLOT;
        keyB = 0;
    } else {
        typeB = SysMenuGetMateriaColor((*items)[b]);
        keyB = MATERIA_AP((*items)[b]) + ((u32)(*items)[b] << 24);
    }
    return MateriaCompareKeys(typeA, typeB, keyA, keyB);
}

#else
static s32 MateriaSign(s32 x) {
    if (x != 0) {
        return x < 0 ? -1 : 1;
    }
    return 0;
}

#define SORT_KEY_EMPTY_SLOT 20000

static s32 MateriaCompareByType(s16 a, s16 b, s32** items) {
    s16 typeA;
    s16 typeB;

    if ((*items)[a] == MATERIA_EMPTY) {
        typeA = SORT_KEY_EMPTY_SLOT;
    } else {
        typeA = SysMenuGetMateriaColor((*items)[a]);
    }
    if ((*items)[b] == MATERIA_EMPTY) {
        typeB = SORT_KEY_EMPTY_SLOT;
    } else {
        typeB = SysMenuGetMateriaColor((*items)[b]);
    }
    return MateriaSign(typeA - typeB);
}

#endif

#ifdef MENU_LOCALIZED
typedef u16 MateriaSortIndex;
#else
typedef s16 MateriaSortIndex;
#endif

static void MateriaSwapSlots(MateriaSortIndex a, MateriaSortIndex b, s32** items) {
    SwapMateria(&(*items)[a], &(*items)[b]);
}

static void MateriaArrange(s32 mode) {
    if (mode == 0) {
        Quicksort(Savemap.materia, MAX_MATERIA_COUNT, (SortCmp)MateriaCompareByType, (SortSwap)MateriaSwapSlots);
    }
}

static void MateriaDummy(void) {}

const char* MateriaGetDescription(s32 isMateria, s32 id) {
    const char* text;

    switch (isMateria) {
    case 1:
        text = SysKernGetString(STRING_MATERIA, id, KERNEL_DESCRIPTION);
        break;
    case 0:
        text = SysKernGetString(STRING_COMMAND, id, KERNEL_DESCRIPTION);
        break;
    }
    return text;
}

// Draws the battle commands of the character, four in a column.
static void MateriaDrawCommands(void) {
    RECT rect; // The localized code keeps this stack slot after dropping the draw mode change.
    MenuRect window;
    s32 columns;
    ActiveCharacterData* chr;
    s32 i;
    s32 j;
    s32 offset;
    s32 single;
    s32 x;
    s32 zero;
    s32 id;

    chr = &g_ActiveCharacters[g_MateriaPartySlot];
    columns = chr->commandColumns;
    for (i = 0; i < columns; i++) {
        single = columns < 2;
        x = i * 44 + 6;
        zero = 0;
        for (j = 0; j < 4; j++) {
            id = chr->commandMenu[j + i * 4].id;
            if (id != CMD_NONE) {
                offset = zero;
                if (!single) {
                    offset = (i > 0) ? 8 : 0;
                }
#ifdef MENU_LOCALIZED
                SysMenuDrawString(g_MateriaCommandWindows[0].x + x + offset, g_MateriaCommandWindows[0].y + j * 12 + 5,
                                  SysKernGetString(STRING_COMMAND, id, KERNEL_NAME), TEXT_WHITE);
#else
                SysMenuDraw8widthFont(g_MateriaCommandWindows[0].x + x + offset,
                                      g_MateriaCommandWindows[0].y + j * 12 + 7,
                                      SysKernGetString(STRING_COMMAND, id, KERNEL_NAME), TEXT_WHITE);
#endif
            }
        }
    }
#ifndef MENU_LOCALIZED
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#endif
    SysMenuSetWindowRect(&window, g_MateriaCommandWindows[0].x, g_MateriaCommandWindows[0].y,
                         g_MateriaCommandWidths[columns - 1], g_MateriaCommandWindows[0].h);
    SysMenuDrawWindow(&window);
}

// Whether All or Quadra Magic is left for a spell that can have one or several targets.
static inline s32 MateriaHasAll(MagicRecord* spell) {
    if ((spell->allAttacksLeft != 0 || spell->quadraAttacksLeft != 0) &&
        (spell->targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) ==
            (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) {
        return 1;
    }
    return 0;
}

#ifndef SPELL_NAME_SHIFT
#define SPELL_NAME_SHIFT 0
#define SPELL_ALL_SHIFT 0
#endif

// The spells of the character, with a mark at those MateriaHasAll accepts.
static void MateriaDrawMagicList(AttackData* attacks) {
    RECT rect;
    MenuRect costWindow;
    MenuScrollbar bar;
    s32 rows;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 first;
    MagicRecord* list;
    s32 id;
    MagicRecord* spell;

    setRECT(&rect, 0, 5, 364, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = SPELL_LIST_ROWS;
    bar.totalRows = NUM_MAGICS / MAGIC_COLUMNS; // leaves out the last two entries
    bar.topRow = g_MateriaMenuTables[MATERIA_STATE_MAGIC].rowOffset;
    bar.track.x = g_MateriaCommandWindows[1].x + 238;
    bar.track.y = g_MateriaCommandWindows[1].y + 3;
    bar.track.w = 10;
    bar.track.h = 50;
    SysMenuDrawScrollbar(&bar);
    rows = SPELL_LIST_ROWS + 1;
    list = &g_ActiveCharacters[g_MateriaPartySlot].enabledMagic[MAGIC_START];
    if (g_MateriaMenuTables[MATERIA_STATE_MAGIC].scrolling == 0) {
        rows = SPELL_LIST_ROWS;
    }
    first = g_MateriaMenuTables[MATERIA_STATE_MAGIC].rowOffset * MAGIC_COLUMNS;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < MAGIC_COLUMNS; j++) {
            id = list[i * MAGIC_COLUMNS + j + first].id;
            x = j * 78 + 24;
            y = i * 16 + 6;
            if (id != MAGIC_NONE) {
                SysMenuDrawString(g_MateriaCommandWindows[1].x + x + SPELL_NAME_SHIFT,
                                  g_MateriaCommandWindows[1].y + y +
                                      g_MateriaMenuTables[MATERIA_STATE_MAGIC].scrollAnimY * 4,
                                  SysKernGetString(STRING_MAGIC, id, KERNEL_NAME), TEXT_WHITE);
            }
        }
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < MAGIC_COLUMNS; j++) {
            spell = &list[i * MAGIC_COLUMNS + j + first];
            x = j * 78 + 68;
            y = i * 16 + 8;
            if (spell->id != MAGIC_NONE && MateriaHasAll(spell)) {
                SysMenuDrawTexturedRect(g_MateriaCommandWindows[1].x + x + SPELL_ALL_SHIFT,
                                        g_MateriaCommandWindows[1].y + y +
                                            g_MateriaMenuTables[MATERIA_STATE_MAGIC].scrollAnimY * 4,
                                        128, 8, 8, 8, 2, 0);
            }
        }
    }
    setRECT(&rect, 0, g_MateriaCommandWindows[1].y + 3, 364, g_MateriaCommandWindows[1].h - 6);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    i = g_MateriaCommandWindows[1].y;
    j = g_MateriaCommandWindows[1].x + g_MateriaCommandWindows[1].w;
    MateriaDrawSpellCost(j, i,
                         g_MateriaMenuTables[MATERIA_STATE_MAGIC].column +
                             g_MateriaMenuTables[MATERIA_STATE_MAGIC].row * MAGIC_COLUMNS +
                             g_MateriaMenuTables[MATERIA_STATE_MAGIC].rowOffset * MAGIC_COLUMNS,
                         g_MateriaPartySlot, SPELL_MAGIC);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawWindow(&g_MateriaCommandWindows[1]);
    SysMenuSetWindowRect(&costWindow, j, i, g_MateriaCommandWindows[2].w, g_MateriaCommandWindows[2].h);
    SysMenuDrawWindow(&costWindow);
}

#ifdef MENU_LOCALIZED
#define SUMMON_COLUMNS 1
#define SUMMON_X 56
#define SUMMON_WRAP WRAP_NONE
#else
#define SUMMON_COLUMNS 2
#define SUMMON_X 24
#define SUMMON_WRAP WRAP_NEXT
#endif

static void MateriaDrawSummonList(AttackData* attacks) {
    RECT rect;
    MenuRect costWindow;
    MenuScrollbar bar;
    MagicRecord* list;
    s32 rows;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 first;
    s32 id;

    setRECT(&rect, 0, 5, 364, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = SPELL_LIST_ROWS;
    bar.totalRows = NUM_SUMMONS / SUMMON_COLUMNS;
    bar.topRow = g_MateriaMenuTables[MATERIA_STATE_SUMMON].rowOffset;
    bar.track.x = g_MateriaCommandWindows[1].x + 238;
    bar.track.y = g_MateriaCommandWindows[1].y + 3;
    bar.track.w = 10;
    bar.track.h = 50;
    SysMenuDrawScrollbar(&bar);
    rows = SPELL_LIST_ROWS + 1;
    list = &g_ActiveCharacters[g_MateriaPartySlot].enabledMagic[SUMMON_START];
    if (g_MateriaMenuTables[MATERIA_STATE_SUMMON].scrolling == 0) {
        rows = SPELL_LIST_ROWS;
    }
    first = g_MateriaMenuTables[MATERIA_STATE_SUMMON].rowOffset * SUMMON_COLUMNS;
    for (i = 0; i < rows; i++) {
#ifdef MENU_LOCALIZED
        { // one column
            j = 0;
#else
        for (j = 0; j < SUMMON_COLUMNS; j++) {
#endif
            x = j * 120 + SUMMON_X;
            y = i * 16 + 6;
            id = list[i * SUMMON_COLUMNS + j + first].id;
            if (id != MAGIC_NONE) {
                SysMenuDrawString(g_MateriaCommandWindows[1].x + x,
                                  g_MateriaCommandWindows[1].y + y +
                                      g_MateriaMenuTables[MATERIA_STATE_SUMMON].scrollAnimY * 4,
                                  SysKernGetString(STRING_SUMMON, id, KERNEL_NAME), TEXT_WHITE);
            }
        }
    }
    setRECT(&rect, 0, g_MateriaCommandWindows[1].y + 3, 364, g_MateriaCommandWindows[1].h - 6);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    i = g_MateriaCommandWindows[1].y;
    j = g_MateriaCommandWindows[1].x + g_MateriaCommandWindows[1].w;
    MateriaDrawSpellCost(j, i,
                         g_MateriaMenuTables[MATERIA_STATE_SUMMON].column +
                             g_MateriaMenuTables[MATERIA_STATE_SUMMON].row * SUMMON_COLUMNS +
                             g_MateriaMenuTables[MATERIA_STATE_SUMMON].rowOffset * SUMMON_COLUMNS,
                         g_MateriaPartySlot, SPELL_SUMMON);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawWindow(&g_MateriaCommandWindows[1]);
    SysMenuSetWindowRect(&costWindow, j, i, g_MateriaCommandWindows[2].w, g_MateriaCommandWindows[2].h);
    SysMenuDrawWindow(&costWindow);
}

static void MateriaDrawEnemySkillList(AttackData* attacks) {
    RECT rect;
    MenuRect costWindow;
    MenuScrollbar bar;
    MagicRecord* list;
    s32 rows;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 first;
    s32 id;

    setRECT(&rect, 0, 5, 364, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    bar.visibleRows = SPELL_LIST_ROWS;
    bar.totalRows = NUM_ENEMY_SKILLS / ENEMY_SKILL_COLUMNS;
    bar.topRow = g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].rowOffset;
    bar.track.x = g_MateriaCommandWindows[1].x + 238;
    bar.track.y = g_MateriaCommandWindows[1].y + 3;
    bar.track.w = 10;
    bar.track.h = 50;
    SysMenuDrawScrollbar(&bar);
    rows = SPELL_LIST_ROWS + 1;
    list = &g_ActiveCharacters[g_MateriaPartySlot].enabledMagic[ENEMY_SKILL_START];
    if (g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].scrolling == 0) {
        rows = SPELL_LIST_ROWS;
    }
    first = g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].rowOffset * ENEMY_SKILL_COLUMNS;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < ENEMY_SKILL_COLUMNS; j++) {
            x = j * 120 + 24;
            y = i * 16 + 6;
            id = list[i * ENEMY_SKILL_COLUMNS + j + first].id;
            if (id != MAGIC_NONE) {
                SysMenuDrawString(g_MateriaCommandWindows[1].x + x,
                                  g_MateriaCommandWindows[1].y + y +
                                      g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].scrollAnimY * 4,
                                  SysKernGetString(STRING_ENEMY_SKILL, id, KERNEL_NAME), TEXT_WHITE);
            }
        }
    }
    setRECT(&rect, 0, g_MateriaCommandWindows[1].y + 3, 364, g_MateriaCommandWindows[1].h - 6);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    i = g_MateriaCommandWindows[1].y;
    j = g_MateriaCommandWindows[1].x + g_MateriaCommandWindows[1].w;
    MateriaDrawSpellCost(j, i,
                         g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].column +
                             g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].row * ENEMY_SKILL_COLUMNS +
                             g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].rowOffset * ENEMY_SKILL_COLUMNS,
                         g_MateriaPartySlot, SPELL_ENEMY_SKILL);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuDrawWindow(&g_MateriaCommandWindows[1]);
    SysMenuSetWindowRect(&costWindow, j, i, g_MateriaCommandWindows[2].w, g_MateriaCommandWindows[2].h);
    SysMenuDrawWindow(&costWindow);
}

// Takes All away from the spells that can't switch between one and several targets. The magic menu does the same when
// it opens.
static void MateriaClearSingleTargetAll(void) {
    s32 i;
    s32 j;

    for (i = 0; i < NUM_PARTY; i++) {
        MagicRecord* magic = g_ActiveCharacters[i].enabledMagic;
        for (j = 0; j < NUM_MAGICS; j++) {
            if (magic[j].id != MAGIC_NONE && magic[j].allAttacksLeft != 0 &&
                (magic[j].targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) !=
                    (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) {
                magic[j].allAttacksLeft = 0;
            }
        }
    }
}

#define DrawMateriaSlots MateriaDrawSlots
#include "../materia_slots.inc"
#undef DrawMateriaSlots

void MATERIA_Init(void) {
    s32 i;

    g_MateriaState = MATERIA_STATE_SLOT;
    g_MateriaPartySlot = g_MenuPartySlot;
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_PANEL], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, WRAP_NONE,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_SLOT], 0, 0, NUM_MATERIA_ROW, 2, 0, 0, NUM_MATERIA_ROW,
                             2, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_INVENTORY], 0, 0, 1, MATERIA_LIST_ROWS, 0, 0, 1,
                             MAX_MATERIA_COUNT, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    for (i = 0; i < NUM_PARTY; i++) {
        SysInitPlayerStatFromEquip(i);
        SysInitPlayerStatFromMateria((u8)i);
    }
    SysCalcTotalLureGilPreempVal();
    MateriaModelInit(115, 157);
    g_MateriaMenuOpen = 1;
}

#ifdef MENU_EXCHANGE
#define ARRANGE_ROWS 4
#else
#define ARRANGE_ROWS 3
#endif

// Draws the cursors of the current state, a blinking one for the state before
// it, the description of the command or spell, and the windows to arrange and
// to throw away. The compiler needs the casts to s16.
static s32 MateriaDrawCursor(s32 frame) {
    RECT rect;
    s32 i;
    s32 y0;
    s32 y1;
    s32 y2;
    s32 x;
    s32 id;
    ActiveCharacterData* chr = &g_ActiveCharacters[g_MateriaPartySlot];

    switch (g_MateriaState) {
    case MATERIA_STATE_PANEL:
        SysMenuDrawCursor(138, g_MateriaMenuTables[MATERIA_STATE_PANEL].row * 24 + 34);
        break;
    case MATERIA_STATE_SLOT:
        SysMenuDrawCursor(g_MateriaMenuTables[MATERIA_STATE_SLOT].column * 16 + 188,
                          g_MateriaMenuTables[MATERIA_STATE_SLOT].row * 24 + 34);
        break;
    case MATERIA_STATE_INVENTORY:
        if (frame & 2) {
            SysMenuDrawCursor(g_MateriaMenuTables[MATERIA_STATE_SLOT].column * 16 + 188,
                              g_MateriaMenuTables[MATERIA_STATE_SLOT].row * 24 + 34);
        }
        SysMenuDrawCursor(208, g_MateriaMenuTables[MATERIA_STATE_INVENTORY].row * 12 + 100);
        break;
    case MATERIA_STATE_COMMAND:
        if (frame & 2) {
            SysMenuDrawCursor(138, g_MateriaMenuTables[MATERIA_STATE_PANEL].row * 24 + 34);
        }
        x = g_MateriaCommandWindows[0].x + (s16)(g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 44 - 20);
        if (g_MateriaMenuTables[MATERIA_STATE_COMMAND].column != 0) {
            x += 8;
        }
        SysMenuDrawCursor(x, g_MateriaCommandWindows[0].y +
                                 (s16)(g_MateriaMenuTables[MATERIA_STATE_COMMAND].row * 12 + 8));
        id = chr->commandMenu[g_MateriaMenuTables[MATERIA_STATE_COMMAND].row +
                              g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 4]
                 .id;
        if (id != CMD_NONE) {
            SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                              SysKernGetString(STRING_COMMAND, id, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case MATERIA_STATE_MAGIC:
        if (frame & 2) {
            SysMenuDrawCursor(138, g_MateriaMenuTables[MATERIA_STATE_PANEL].row * 24 + 34);
        }
        x = g_MateriaCommandWindows[1].x + g_MateriaMenuTables[MATERIA_STATE_MAGIC].column * 78 + SPELL_NAME_SHIFT;
        y0 = g_MateriaMenuTables[MATERIA_STATE_MAGIC].row * 16 + 8;
        SysMenuDrawCursor(x, g_MateriaCommandWindows[1].y + y0);
        id = chr->enabledMagic[g_MateriaMenuTables[MATERIA_STATE_MAGIC].column +
                               g_MateriaMenuTables[MATERIA_STATE_MAGIC].row * MAGIC_COLUMNS +
                               g_MateriaMenuTables[MATERIA_STATE_MAGIC].rowOffset * MAGIC_COLUMNS]
                 .id;
        if (id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                              SysKernGetString(STRING_MAGIC, id, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case MATERIA_STATE_SUMMON:
        if (frame & 2) {
            SysMenuDrawCursor(138, g_MateriaMenuTables[MATERIA_STATE_PANEL].row * 24 + 34);
        }
#ifdef MENU_LOCALIZED
        x = g_MateriaCommandWindows[1].x + 30;
#else
        x = g_MateriaCommandWindows[1].x + g_MateriaMenuTables[MATERIA_STATE_SUMMON].column * 120;
#endif
        y1 = g_MateriaMenuTables[MATERIA_STATE_SUMMON].row * 16 + 8;
        SysMenuDrawCursor(x, g_MateriaCommandWindows[1].y + y1);
#ifdef MENU_LOCALIZED
        {
            s32 first = g_MateriaMenuTables[MATERIA_STATE_SUMMON].rowOffset + SUMMON_START;

            id = chr->enabledMagic[g_MateriaMenuTables[MATERIA_STATE_SUMMON].row + first].id;
        }
#else
        id = chr->enabledMagic[g_MateriaMenuTables[MATERIA_STATE_SUMMON].column +
                               (s16)(g_MateriaMenuTables[MATERIA_STATE_SUMMON].row * SUMMON_COLUMNS + SUMMON_START) +
                               g_MateriaMenuTables[MATERIA_STATE_SUMMON].rowOffset * SUMMON_COLUMNS]
                 .id;
#endif
        if (id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                              SysKernGetString(STRING_SUMMON, id, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case MATERIA_STATE_ENEMY_SKILL:
        if (frame & 2) {
            SysMenuDrawCursor(138, g_MateriaMenuTables[MATERIA_STATE_PANEL].row * 24 + 34);
        }
        x = g_MateriaCommandWindows[1].x + g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].column * 120;
        y2 = g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].row * 16 + 8;
        SysMenuDrawCursor(x, g_MateriaCommandWindows[1].y + y2);
        id = chr->enabledMagic[g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].column +
                               (s16)(g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].row * ENEMY_SKILL_COLUMNS +
                                     ENEMY_SKILL_START) +
                               g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].rowOffset * ENEMY_SKILL_COLUMNS]
                 .id;
        if (id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                              SysKernGetString(STRING_ENEMY_SKILL, id, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case MATERIA_STATE_DISCARD:
        SysMenuDrawCursor(208, g_MateriaMenuTables[MATERIA_STATE_DISCARD].row * 12 + 100);
    case MATERIA_STATE_ARRANGE:
        if (g_MateriaState != MATERIA_STATE_DISCARD || (frame & 2)) {
            SysMenuDrawCursor(g_MateriaWindows[MATERIA_WND_ARRANGE].x - 18,
                              g_MateriaWindows[MATERIA_WND_ARRANGE].y +
                                  (s16)(g_MateriaMenuTables[MATERIA_STATE_ARRANGE].row * 12 + 5));
        }
#ifdef MENU_LOCALIZED
        for (i = 0; i < ARRANGE_ROWS; i++) {
            SysMenuDrawString(g_MateriaWindows[MATERIA_WND_ARRANGE].x + 8,
                              g_MateriaWindows[MATERIA_WND_ARRANGE].y + i * 12 + 4,
                              g_MateriaText[MATERIA_TEXT_ARRANGE_MENU + i], TEXT_WHITE);
        }
#else
        for (i = 0; i < ARRANGE_ROWS; i++) {
            SysMenuDraw8widthFont(g_MateriaWindows[MATERIA_WND_ARRANGE].x + 8,
                                  g_MateriaWindows[MATERIA_WND_ARRANGE].y + i * 12 + 6,
                                  g_MateriaText[MATERIA_TEXT_ARRANGE_MENU + i], TEXT_WHITE);
        }
#endif
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        SysMenuDrawWindow(&g_MateriaWindows[MATERIA_WND_ARRANGE]);
        break;
    case MATERIA_STATE_DISCARD_CONFIRM:
        if (frame & 2) {
            SysMenuDrawCursor(208, g_MateriaMenuTables[MATERIA_STATE_DISCARD].row * 12 + 100);
        }
        SysMenuDrawCursor(g_MateriaWindows[MATERIA_WND_DISCARD].x + 32,
                          g_MateriaWindows[MATERIA_WND_DISCARD].y +
                              (s16)(g_MateriaMenuTables[MATERIA_STATE_DISCARD_CONFIRM].row * 12 + 24));
        SysMenuDrawString(g_MateriaWindows[MATERIA_WND_DISCARD].x + 8, g_MateriaWindows[MATERIA_WND_DISCARD].y + 6,
                          g_MateriaDiscardText[0], TEXT_WHITE);
        SysMenuDrawString(g_MateriaWindows[MATERIA_WND_DISCARD].x + 64, g_MateriaWindows[MATERIA_WND_DISCARD].y + 21,
                          g_MateriaDiscardText[1], TEXT_WHITE);
        SysMenuDrawString(g_MateriaWindows[MATERIA_WND_DISCARD].x + 64, g_MateriaWindows[MATERIA_WND_DISCARD].y + 34,
                          g_MateriaDiscardText[2], TEXT_WHITE);
        SysMenuDrawWindow(&g_MateriaWindows[MATERIA_WND_DISCARD]);
        break;
    }
    return 0;
}

// Describes the materia under the cursor. g_MateriaSelectedId is never read.
static s32 MateriaDrawDescription(void) {
    s32 id;

    g_MateriaSelectedId = -1;
    switch (g_MateriaState) {
    case MATERIA_STATE_SLOT:
        SysMenuDebugMark(0x80);
        switch (g_MateriaMenuTables[MATERIA_STATE_SLOT].row) {
        case MATERIA_SLOTS_WEAPON:
            id = g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
            if (id != MATERIA_EMPTY) {
                SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                                  MateriaGetDescription(1, MATERIA_ID(id)), TEXT_WHITE);
            }
            g_MateriaSelectedId = MATERIA_ID(
                g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column]);
            break;
        case MATERIA_SLOTS_ARMOR:
            id = g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
            if (id != MATERIA_EMPTY) {
                SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6,
                                  MateriaGetDescription(1, MATERIA_ID(id)), TEXT_WHITE);
            }
            g_MateriaSelectedId = MATERIA_ID(
                g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column]);
            break;
        }
        break;
    case MATERIA_STATE_COMMAND:
        break;
    case MATERIA_STATE_INVENTORY:
        SysMenuDebugMark(0x80);
        id = Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[MATERIA_STATE_INVENTORY])];
        if (id != MATERIA_EMPTY) {
            SysMenuDrawString(16, g_MateriaWindows[MATERIA_WND_DESC].y + 6, MateriaGetDescription(1, MATERIA_ID(id)),
                              TEXT_WHITE);
        }
        g_MateriaSelectedId = MATERIA_ID(Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[MATERIA_STATE_INVENTORY])]);
        break;
    }
    return 0;
}

// Draws the details of the inventory materia under the cursor of a state.
static void MateriaDrawListInfo(s32 state) {
    g_MateriaInfoMode = 1;
    SysParseMateriaEquip(Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[state])]);
    MateriaDrawInfo(Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[state])], g_MateriaFrame,
                    &g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
}

// Draws the materia inventory with the scroll position of a state.
#include "materia_inventory.inc"

#ifdef MENU_EXCHANGE
typedef enum {
    EXCHANGE_SLOTS,
    EXCHANGE_INVENTORY,
    EXCHANGE_ROW,
} ExchangeFocus;

typedef struct {
    ExchangeFocus focus;
    s32 column;
    s32 row;
    s32 member;
} ExchangePick;

ExchangePick g_ExchangePick;

#define EX_INV g_MateriaMenuTables[MATERIA_STATE_EXCHANGE]
#define EX_SLOTS g_MateriaMenuTables[MATERIA_STATE_EXCHANGE_SLOTS]
#define EX_ROW g_MateriaMenuTables[MATERIA_STATE_EXCHANGE_ROW]

// Keep the offset from folding into the other coordinate before scaling.
static inline s32 ExchangePosition(s32 a, s32 b) { return a + b; }

#include "materia_inventory.inc"
#endif

// Draws what is below the equipment: the details of a materia with the
// inventory, or the commands with a list of spells.
static s32 MateriaDrawPanels(void) {
    s32 unused[2]; // only takes up stack space

    switch (g_MateriaState) {
    case MATERIA_STATE_SLOT:
        MateriaDummy();
        SysMenuDebugMark(10);
        g_MateriaInfoMode = 1;
        switch (g_MateriaMenuTables[MATERIA_STATE_SLOT].row) {
        case MATERIA_SLOTS_WEAPON:
            SysParseMateriaEquip(
                g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column]);
            MateriaDrawInfo(
                g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column],
                g_MateriaFrame, &g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
            break;
        case MATERIA_SLOTS_ARMOR:
            SysParseMateriaEquip(
                g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column]);
            MateriaDrawInfo(
                g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column],
                g_MateriaFrame, &g_MenuDrawEnvs[g_MenuRenderBufferIndex]);
            break;
        }
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
        break;
    case MATERIA_STATE_INVENTORY:
        MateriaDrawListInfo(MATERIA_STATE_INVENTORY);
        MateriaDrawInventory(MATERIA_STATE_INVENTORY);
        break;
    case MATERIA_STATE_PANEL:
        if (g_MateriaMenuTables[MATERIA_STATE_PANEL].row == MATERIA_PANEL_CHECK) {
            MateriaDrawCommands();
        }
    case MATERIA_STATE_ARRANGE:
    case MATERIA_STATE_DISCARD:
    case MATERIA_STATE_DISCARD_CONFIRM:
        if (g_MateriaMenuTables[MATERIA_STATE_PANEL].row != MATERIA_PANEL_CHECK) {
            if (g_MateriaState != MATERIA_STATE_PANEL && g_MateriaState != MATERIA_STATE_ARRANGE) {
                MateriaDrawListInfo(MATERIA_STATE_DISCARD);
            }
            MateriaDrawInventory(MATERIA_STATE_DISCARD);
        }
        break;
    case MATERIA_STATE_COMMAND:
        MateriaDrawCommands();
        break;
    default:
        MateriaDrawCommands();
        switch (g_MateriaCommands[g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 4 +
                                  g_MateriaMenuTables[MATERIA_STATE_COMMAND].row]
                    .initialCursorAction) {
        case CURSOR_ACTION_MAGIC:
        case CURSOR_ACTION_W_MAGIC:
            MateriaDrawMagicList(&g_AttackTable[MAGIC_START]);
            break;
        case CURSOR_ACTION_SUMMON:
        case CURSOR_ACTION_W_SUMMON:
            MateriaDrawSummonList(&g_AttackTable[SUMMON_START]);
            break;
        case CURSOR_ACTION_ENEMY_SKILL:
            MateriaDrawEnemySkillList(&g_AttackTable[ENEMY_SKILL_START]);
            break;
        }
        break;
    }
    return 0;
}

static void MateriaDrawCharacter(void) {
    RECT rect;

    SysMenuDrawPartyStatus(62, 19, g_MateriaPartySlot);
    SysMenuDrawPartyPortrait(10, 14, g_MateriaPartySlot);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
}

#ifdef MENU_EXCHANGE
#include "../../../retail/eqipmenu/exchange.inc"
#endif

s32 MATERIA_Update(s32 frame) {
    RECT rect;
#ifdef MENU_LOCALIZED
    RECT unused; // The localized variant reserves a second rectangle on the stack.
#endif
    s32 i;
    s32 locked;
    s32 column;
    s32 row;
    s32 dx;
    s32 dy;
    s32 m;
    u8* slots;

    g_MateriaFrame = frame;
    if ((frame & 0xFF) == 0) {
        MateriaIdle();
    }
    locked = Savemap.memory_bank_3[BANK3_EQUIPMENT_LOCKED] & EQUIPMENT_LOCKED;
    g_MateriaInfo = g_MateriaMenuInfo = (MateriaInfo*)g_MateriaInfoBuffer;
    for (i = 0; i < 0x80; i++) {
        // Original bug: the index is constant, so every pass writes the byte behind the buffer, the low byte of
        // colOffset of the first cursor.
#ifdef MENU_EXCHANGE
        *(u8*)&g_MateriaMenuTables[MATERIA_STATE_PANEL].colOffset = 0xFF;
#else
        g_MateriaInfoBuffer[0x80] = 0xFF;
#endif
    }
    g_MateriaCommands = g_ActiveCharacters[g_MateriaPartySlot].commandMenu;
    g_MateriaCharId = g_BattleCharIdToCharId[Savemap.partyID[g_MateriaPartySlot]];
    g_MateriaParty = Savemap.party;
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
#ifdef MENU_EXCHANGE
    if (!g_MateriaExchangeActive) {
#endif
        MateriaDrawCursor(g_MateriaFrame);
        MateriaDrawDescription();
        MateriaDrawPanels();
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        MateriaDrawCharacter();
        SysMenuDebugMark(10);
        SysMenuDrawString(186, 20, SysGetItemName(g_MateriaParty[g_MateriaCharId].weapon + INV_TYPE_WEAPON_START),
                          TEXT_WHITE);
        SysMenuDrawString(186, 44, SysGetItemName(g_MateriaParty[g_MateriaCharId].armor + INV_TYPE_ARMOR_START),
                          TEXT_WHITE);
#ifdef MENU_LOCALIZED
        SysMenuDrawString(154, 20, g_MateriaText[MATERIA_TEXT_WEAPON], TEXT_CYAN);
        SysMenuDrawString(154, 44, g_MateriaText[MATERIA_TEXT_ARMOR], TEXT_CYAN);
        SysMenuDrawString(MATERIA_ACTION_X, 33, g_MateriaText[MATERIA_TEXT_CHECK], TEXT_WHITE);
        SysMenuDrawString(MATERIA_ACTION_X, 57, g_MateriaText[MATERIA_TEXT_ARRANGE],
                          locked == 0 ? TEXT_WHITE : TEXT_GREY);
#else
    SysMenuDraw8widthFont(154, 23, g_MateriaText[MATERIA_TEXT_WEAPON], TEXT_CYAN);
    SysMenuDraw8widthFont(154, 47, g_MateriaText[MATERIA_TEXT_ARMOR], TEXT_CYAN);
    SysMenuDraw8widthFont(162, 35, g_MateriaText[MATERIA_TEXT_CHECK], TEXT_WHITE);
    SysMenuDraw8widthFont(162, 59, g_MateriaText[MATERIA_TEXT_ARRANGE], locked == 0 ? TEXT_WHITE : TEXT_GREY);
#endif
        MateriaDrawSlots(214, 32, g_WeaponTable[g_MateriaParty[g_MateriaCharId].weapon].materiaSlot,
                         (Materia*)g_MateriaParty[g_MateriaCharId].materia_weapon);
        MateriaDrawSlots(214, 56, g_ArmorTable[g_MateriaParty[g_MateriaCharId].armor].materiaSlot,
                         (Materia*)g_MateriaParty[g_MateriaCharId].materia_armor);
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        for (i = 0; i < 2; i++) {
            SysMenuDrawWindow(&g_MateriaWindows[i]);
        }
        switch (g_MateriaState) {
        case MATERIA_STATE_SLOT:
        case MATERIA_STATE_INVENTORY:
        case MATERIA_STATE_ARRANGE:
        case MATERIA_STATE_DISCARD:
        // Sharing this target preserves the branch layout for the default case.
        draw:
            SysMenuDrawWindow(&g_MateriaWindows[MATERIA_WND_INFO]);
            SysMenuDrawWindow(&g_MateriaWindows[MATERIA_WND_LIST]);
            break;
        default:
            if (g_MateriaMenuTables[MATERIA_STATE_PANEL].row != MATERIA_PANEL_CHECK) {
                goto draw;
            }
            SysMenuDrawWindow(&g_MateriaWindows[MATERIA_WND_PANEL]);
            break;
        }
#ifdef MENU_EXCHANGE
    } else {
        MateriaExchangeDraw(frame);
    }
#endif
    if (SysMenuGetMenuListState() != MENU_LIST_CLOSED) {
        return 0;
    }
    if (SysMenuIsWindowActive()) {
        return 0;
    }
    switch (g_MateriaState) {
    case MATERIA_STATE_PANEL:
    case MATERIA_STATE_SLOT:
    case MATERIA_STATE_ARRANGE:
        if (g_Pad0KeysRepeat & PAD_L1) {
            do {
                g_MateriaPartySlot--;
                if (g_MateriaPartySlot < 0) {
                    g_MateriaPartySlot = NUM_PARTY - 1;
                }
            } while (Savemap.partyID[g_MateriaPartySlot] == CHAR_EMPTY);
        } else if (g_Pad0KeysRepeat & PAD_R1) {
            do {
                g_MateriaPartySlot++;
                if (g_MateriaPartySlot >= NUM_PARTY) {
                    g_MateriaPartySlot = 0;
                }
            } while (Savemap.partyID[g_MateriaPartySlot] == CHAR_EMPTY);
        }
        break;
    }
    switch (g_MateriaState) {
    case MATERIA_STATE_SLOT:
        column = g_MateriaMenuTables[MATERIA_STATE_SLOT].column;
        SysMenuHandleButtons(&g_MateriaMenuTables[MATERIA_STATE_SLOT]);
        break;
    case MATERIA_STATE_COMMAND:
        column = g_MateriaMenuTables[MATERIA_STATE_COMMAND].column;
        row = g_MateriaMenuTables[MATERIA_STATE_COMMAND].row;
        SysMenuHandleButtons(&g_MateriaMenuTables[MATERIA_STATE_COMMAND]);
        dx = g_MateriaMenuTables[MATERIA_STATE_COMMAND].column - column;
        dy = g_MateriaMenuTables[MATERIA_STATE_COMMAND].row - row;
        while (1) {
            if (dy == 0 && dx == 0) {
                if (g_MateriaCommands[g_MateriaMenuTables[MATERIA_STATE_COMMAND].row +
                                      g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 4]
                        .menuOptionFlags == MENU_OPTION_NONE) {
                    break;
                }
                g_MateriaMenuTables[MATERIA_STATE_COMMAND].row = 0;
                g_MateriaMenuTables[MATERIA_STATE_COMMAND].column = 0;
            }
            if (g_MateriaCommands[g_MateriaMenuTables[MATERIA_STATE_COMMAND].row +
                                  g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 4]
                    .menuOptionFlags == MENU_OPTION_NONE) {
                break;
            }
            g_MateriaMenuTables[MATERIA_STATE_COMMAND].row += dy;
            g_MateriaMenuTables[MATERIA_STATE_COMMAND].column += dx;
            g_MateriaMenuTables[MATERIA_STATE_COMMAND].row &= 3;
            g_MateriaMenuTables[MATERIA_STATE_COMMAND].column %= g_ActiveCharacters[g_MateriaPartySlot].commandColumns;
        }
        break;
#ifdef MENU_EXCHANGE
    case MATERIA_STATE_EXCHANGE:
        break;
#endif
    default:
        SysMenuHandleButtons(&g_MateriaMenuTables[g_MateriaState]);
        break;
    }
    switch (g_MateriaState) {
    case MATERIA_STATE_PANEL:
        if ((g_Pad0KeysPressed & PAD_RIGHT) || (g_Pad0KeysPressed & PAD_CROSS)) {
            g_MateriaState = MATERIA_STATE_SLOT;
            g_MateriaMenuTables[MATERIA_STATE_SLOT].row = g_MateriaMenuTables[MATERIA_STATE_PANEL].row;
        } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_MateriaMenuTables[MATERIA_STATE_PANEL].row == MATERIA_PANEL_CHECK) {
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_COMMAND;
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_COMMAND], 0, 0,
                                         g_ActiveCharacters[g_MateriaPartySlot].commandColumns, 4, 0, 0,
                                         g_ActiveCharacters[g_MateriaPartySlot].commandColumns, 4, 0, 0, WRAP_SAME,
                                         WRAP_SAME, SCROLL_NONE);
            } else if (locked == 0) {
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_ARRANGE;
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_ARRANGE], 0, 0, 1, ARRANGE_ROWS, 0, 0, 1,
                                         ARRANGE_ROWS, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_DISCARD], 0, 0, 1, MATERIA_LIST_ROWS, 0, 0,
                                         1, MAX_MATERIA_COUNT, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
            } else {
                MateriaPlaySfx(SFX_MENU_BAD);
            }
        }
        break;
    case MATERIA_STATE_SLOT:
        if ((g_Pad0KeysPressed & PAD_LEFT) && column == g_MateriaMenuTables[MATERIA_STATE_SLOT].column && column == 0) {
            g_MateriaState = MATERIA_STATE_PANEL;
            g_MateriaMenuTables[MATERIA_STATE_PANEL].row = g_MateriaMenuTables[MATERIA_STATE_SLOT].row;
        } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
            switch (g_MateriaMenuTables[MATERIA_STATE_SLOT].row) {
            case MATERIA_SLOTS_WEAPON:
                slots = GetPartySlotWeaponMateriaSlots(g_MateriaPartySlot);
                break;
            case MATERIA_SLOTS_ARMOR:
                slots = GetPartySlotArmorMateriaSlots(g_MateriaPartySlot);
                break;
            }
            if (slots[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] != SLOT_NONE && locked == 0) {
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_INVENTORY;
            } else {
                if (locked != 0 && Savemap.partyID[g_MateriaPartySlot] == CHAR_SEPHIROTH) {
                    SysMenuRequestAddWindow(g_MateriaLockedText, TEXT_WHITE);
                }
                MateriaPlaySfx(SFX_MENU_BAD);
            }
        } else if (g_Pad0KeysPressed & PAD_TRIANGLE) {
            switch (g_MateriaMenuTables[MATERIA_STATE_SLOT].row) {
            case MATERIA_SLOTS_WEAPON:
                slots = GetPartySlotWeaponMateriaSlots(g_MateriaPartySlot);
                if (slots[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] != SLOT_NONE && locked == 0) {
                    s32 materia =
                        g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
                    if (materia != MATERIA_EMPTY) {
                        row = SysMenuAddMateria(materia);
                        if (row == -1) {
                            MateriaPlaySfx(SFX_MENU_EQUIP);
                            g_MateriaParty[g_MateriaCharId]
                                .materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] = MATERIA_EMPTY;
                            SysInitPlayerStatFromEquip(g_MateriaPartySlot);
                            SysInitPlayerStatFromMateria((u8)g_MateriaPartySlot);
                            SysCalcTotalLureGilPreempVal();
                            return 0;
                        }
                    }
                    MateriaPlaySfx(SFX_MENU_BAD);
                } else {
                    if (locked != 0 && Savemap.partyID[g_MateriaPartySlot] == CHAR_SEPHIROTH) {
                        SysMenuRequestAddWindow(g_MateriaLockedText, TEXT_WHITE);
                    }
                    MateriaPlaySfx(SFX_MENU_BAD);
                }
                break;
            case MATERIA_SLOTS_ARMOR:
                slots = GetPartySlotArmorMateriaSlots(g_MateriaPartySlot);
                if (slots[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] != SLOT_NONE && locked == 0) {
                    s32 materia =
                        g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
                    if (materia != MATERIA_EMPTY) {
                        row = SysMenuAddMateria(materia);
                        if (row == -1) {
                            MateriaPlaySfx(SFX_MENU_EQUIP);
                            g_MateriaParty[g_MateriaCharId]
                                .materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] = MATERIA_EMPTY;
                            SysInitPlayerStatFromEquip(g_MateriaPartySlot);
                            SysInitPlayerStatFromMateria((u8)g_MateriaPartySlot);
                            SysCalcTotalLureGilPreempVal();
                            return 0;
                        }
                    }
                    MateriaPlaySfx(SFX_MENU_BAD);
                } else {
                    if (locked != 0 && Savemap.partyID[g_MateriaPartySlot] == CHAR_SEPHIROTH) {
                        SysMenuRequestAddWindow(g_MateriaLockedText, TEXT_WHITE);
                    }
                    MateriaPlaySfx(SFX_MENU_BAD);
                }
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            MateriaPlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
            MATERIA_Exit();
        } else if (g_Pad0KeysPressed & PAD_SQUARE) {
            MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
            SysMenuSetMenuListAnimation(MENU_LIST_SWITCHING, YAMA_EQIPMENU_EQUIP);
            SysMenuLoadMenuFileById(YAMA_EQIPMENU_EQUIP);
            g_MenuPartySlot = g_MateriaPartySlot;
            MATERIA_Exit();
        }
        break;
    case MATERIA_STATE_INVENTORY:
        if (g_MateriaMenuTables[MATERIA_STATE_INVENTORY].scrolling == 0) {
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                MateriaPlaySfx(SFX_MENU_EQUIP);
                switch (g_MateriaMenuTables[MATERIA_STATE_SLOT].row) {
                case MATERIA_SLOTS_WEAPON:
                    m = g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
                    g_MateriaParty[g_MateriaCharId].materia_weapon[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] =
                        Savemap.materia[g_MateriaMenuTables[MATERIA_STATE_INVENTORY].rowOffset +
                                        g_MateriaMenuTables[MATERIA_STATE_INVENTORY].row];
                    g_MateriaState = MATERIA_STATE_SLOT;
                    Savemap.materia[g_MateriaMenuTables[MATERIA_STATE_INVENTORY].rowOffset +
                                    g_MateriaMenuTables[MATERIA_STATE_INVENTORY].row] = m;
                    break;
                case MATERIA_SLOTS_ARMOR:
                    m = g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column];
                    g_MateriaParty[g_MateriaCharId].materia_armor[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] =
                        Savemap.materia[g_MateriaMenuTables[MATERIA_STATE_INVENTORY].rowOffset +
                                        g_MateriaMenuTables[MATERIA_STATE_INVENTORY].row];
                    g_MateriaState = MATERIA_STATE_SLOT;
                    Savemap.materia[g_MateriaMenuTables[MATERIA_STATE_INVENTORY].rowOffset +
                                    g_MateriaMenuTables[MATERIA_STATE_INVENTORY].row] = m;
                    break;
                }
                SysInitPlayerStatFromEquip(g_MateriaPartySlot);
                SysInitPlayerStatFromMateria((u8)g_MateriaPartySlot);
                SysCalcTotalLureGilPreempVal();
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                MateriaPlaySfx(SFX_MENU_BACK);
                g_MateriaState = MATERIA_STATE_SLOT;
            }
        }
        break;
    case MATERIA_STATE_COMMAND:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
            switch (g_MateriaCommands[g_MateriaMenuTables[MATERIA_STATE_COMMAND].column * 4 +
                                      g_MateriaMenuTables[MATERIA_STATE_COMMAND].row]
                        .initialCursorAction) {
            case CURSOR_ACTION_MAGIC:
            case CURSOR_ACTION_W_MAGIC:
                MateriaClearSingleTargetAll();
                g_MateriaState = MATERIA_STATE_MAGIC;
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_MAGIC], 0, 0, MAGIC_COLUMNS,
                                         SPELL_LIST_ROWS, 0, 0, MAGIC_COLUMNS, NUM_MAGICS / MAGIC_COLUMNS, 0, 0,
                                         WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
                break;
            case CURSOR_ACTION_SUMMON:
            case CURSOR_ACTION_W_SUMMON:
                g_MateriaState = MATERIA_STATE_SUMMON;
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_SUMMON], 0, 0, SUMMON_COLUMNS,
                                         SPELL_LIST_ROWS, 0, 0, SUMMON_COLUMNS, NUM_SUMMONS / SUMMON_COLUMNS, 0, 0,
                                         SUMMON_WRAP, WRAP_NONE, SCROLL_NONE);
                break;
            case CURSOR_ACTION_ENEMY_SKILL:
                g_MateriaState = MATERIA_STATE_ENEMY_SKILL;
                SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL], 0, 0, ENEMY_SKILL_COLUMNS,
                                         SPELL_LIST_ROWS, 0, 0, ENEMY_SKILL_COLUMNS,
                                         NUM_ENEMY_SKILLS / ENEMY_SKILL_COLUMNS, 0, 0, WRAP_NEXT, WRAP_NONE,
                                         SCROLL_NONE);
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_PANEL;
        }
        break;
    case MATERIA_STATE_MAGIC:
        if (g_MateriaMenuTables[MATERIA_STATE_MAGIC].scrolling == 0 && (g_Pad0KeysPressed & PAD_CROSS)) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_COMMAND;
        }
        break;
    case MATERIA_STATE_SUMMON:
        if (g_MateriaMenuTables[MATERIA_STATE_SUMMON].scrolling == 0 && (g_Pad0KeysPressed & PAD_CROSS)) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_COMMAND;
        }
        break;
    case MATERIA_STATE_ENEMY_SKILL:
        if (g_MateriaMenuTables[MATERIA_STATE_ENEMY_SKILL].scrolling == 0 && (g_Pad0KeysPressed & PAD_CROSS)) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_COMMAND;
        }
        break;
    case MATERIA_STATE_ARRANGE:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            switch (g_MateriaMenuTables[MATERIA_STATE_ARRANGE].row) {
            case MATERIA_ARRANGE_SORT:
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                MateriaArrange(0);
                break;
#ifdef MENU_EXCHANGE
            case MATERIA_ARRANGE_EXCHANGE:
                MateriaExchangeInit();
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_EXCHANGE;
                g_MateriaExchangeActive = 1;
                break;
#endif
            case MATERIA_ARRANGE_REMOVE_ALL:
                MateriaPlaySfx(SFX_MENU_EQUIP);
                for (i = 0; i < NUM_MATERIA_ROW; i++) {
                    m = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MateriaPartySlot]]].materia_weapon[i];
                    if (m != MATERIA_EMPTY && m != SysMenuAddMateria(m)) {
                        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MateriaPartySlot]]].materia_weapon[i] =
                            MATERIA_EMPTY;
                    }
                    m = Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MateriaPartySlot]]].materia_armor[i];
                    if (m != MATERIA_EMPTY && m != SysMenuAddMateria(m)) {
                        Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MateriaPartySlot]]].materia_armor[i] =
                            MATERIA_EMPTY;
                    }
                }
                SysInitPlayerStatFromEquip(g_MateriaPartySlot);
                SysInitPlayerStatFromMateria((u8)g_MateriaPartySlot);
                SysCalcTotalLureGilPreempVal();
                break;
            case MATERIA_ARRANGE_DISCARD:
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_DISCARD;
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_PANEL;
        }
        break;
    case MATERIA_STATE_DISCARD:
        if (g_MateriaMenuTables[MATERIA_STATE_DISCARD].scrolling == 0) {
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                if (Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[MATERIA_STATE_DISCARD])] != MATERIA_EMPTY) {
                    MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_DISCARD_CONFIRM], 0, PROMPT_NO, 1, 2, 0,
                                             0, 1, 2, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                    g_MateriaState = MATERIA_STATE_DISCARD_CONFIRM;
                } else {
                    MateriaPlaySfx(SFX_MENU_BAD);
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                MateriaPlaySfx(SFX_MENU_BACK);
                g_MateriaState = MATERIA_STATE_ARRANGE;
            }
        }
        break;
    case MATERIA_STATE_DISCARD_CONFIRM:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_MateriaMenuTables[MATERIA_STATE_DISCARD_CONFIRM].row == PROMPT_YES) {
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                g_MateriaState = MATERIA_STATE_DISCARD;
                Savemap.materia[CURSOR_ROW(g_MateriaMenuTables[MATERIA_STATE_DISCARD])] = MATERIA_EMPTY;
            } else {
                MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
            }
            g_MateriaState = MATERIA_STATE_DISCARD;
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            MateriaPlaySfx(SFX_MENU_BACK);
            g_MateriaState = MATERIA_STATE_DISCARD;
        }
        break;
#ifdef MENU_EXCHANGE
    case MATERIA_STATE_EXCHANGE:
        MateriaExchangeUpdate();
        break;
#endif
    }
    return 0;
}

void MATERIA_Exit(void) { g_MateriaMenuOpen = 0; }

static void MateriaIdle(void) {}

// Moves the model with the second controller and turns it. Unused in the original, like MateriaModelLoad.
static void MateriaModelControl(void) {
    if (g_Pad1Keys & PAD_R1) {
        *g_MateriaModelZ -= 128;
    }
    if (g_Pad1Keys & PAD_R2) {
        *g_MateriaModelZ += 128;
    }
    *g_MateriaModelAngle += 32;
}

// Takes the first triangle of a TMD model and makes a textured primitive of it
// for each frame buffer.
static void MateriaModelLoad(u32* tmd, MateriaModel* model) {
    TMD_PRIM prim;
    s32 unused[2]; // only takes up stack space
    s32 n;
    s32 i;
    MateriaModelFace* face;
    POLY_FT3* poly;
    POLY_FT3* poly2;

    face = model->faces;
    poly = model->polys[0];
    poly2 = model->polys[1];
    n = OpenTMD(tmd, 0);
    if (n >= 2) {
        n = 1;
    }
    for (i = 0; i < n; i++, face++, poly++, poly2++) {
        if (ReadTMD(&prim) == 0) {
            break;
        }
        SetPolyFT3(poly);
        SetShadeTex(poly, 1);
        face->normals[0].vx = prim.n0.vx;
        face->normals[0].vy = prim.n0.vy;
        face->normals[0].vz = prim.n0.vz;
        face->normals[1].vx = prim.n1.vx;
        face->normals[1].vy = prim.n1.vy;
        face->normals[1].vz = prim.n1.vz;
        face->normals[2].vx = prim.n2.vx;
        face->normals[2].vy = prim.n2.vy;
        face->normals[2].vz = prim.n2.vz;
        face->vertices[0].vx = prim.x0.vx;
        face->vertices[0].vy = prim.x0.vy;
        face->vertices[0].vz = prim.x0.vz;
        face->vertices[1].vx = prim.x1.vx;
        face->vertices[1].vy = prim.x1.vy;
        face->vertices[1].vz = prim.x1.vz;
        face->vertices[2].vx = prim.x2.vx;
        face->vertices[2].vy = prim.x2.vy;
        face->vertices[2].vz = prim.x2.vz;
        poly->clut = GetClut(0, 510);
        poly->tpage = GetTPage(1, 1, 832, 0);
        *poly2 = *poly;
    }
    model->count = i;
}

static void MateriaModelInit() {}

// Four empty functions, unused in the original
static void MateriaModelDummy1(void) {}

static void MateriaModelDummy2(void) {}

static void MateriaModelDummy3(void) {}

static void MateriaModelDummy4(void) {}
