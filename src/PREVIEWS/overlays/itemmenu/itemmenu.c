//! PSYQ=3.3 CC1=2.7.2

#include "menu/menu.h"

// Item-menu screen/sub-state selector.
typedef enum {
    ITEMMENU_SCREEN_SELECTOR = 0,
    ITEMMENU_SCREEN_USE = 1,
    ITEMMENU_SCREEN_ITEM_SELECTED = 2,
    ITEMMENU_SCREEN_KEY_ITEMS = 3,
    ITEMMENU_SCREEN_ARRANGE_SELECT = 4,
    ITEMMENU_SCREEN_ARRANGE_CUSTOM = 5
} ItemMenuScreen;

typedef enum {
    USE_ITEM_MENU_SELECTED = 0,
    ARRANGE_MENU_SELECTED = 1,
    KEY_ITEMS_MENU_SELECTED = 2,
} ItemMenuSelected;

typedef enum {
    ITEM_ARRANGE_CUSTOMIZE = 0,
    ITEM_ARRANGE_FIELD = 1,
    ITEM_ARRANGE_BATTLE = 2,
    ITEM_ARRANGE_THROW = 3,
    ITEM_ARRANGE_TYPE = 4,
    ITEM_ARRANGE_NAME = 5,
    ITEM_ARRANGE_MOST = 6,
    ITEM_ARRANGE_LEAST = 7,
} ItemArrangeMode;

#define SORT_KEY_EMPTY_SLOT 20000

#define LIMIT_FINAL 0x200 // the limit learned from a manual
#define KEY_ITEM_NONE 0xFF
#define SAVE_CRYSTAL_USED_FLAG 0x1
#define SAVE_CRYSTAL_USABLE_FLAG 0x2

#define MAX_KEY_ITEMS 64
#define MAX_STOLEN_MATERIA 48
#define NOTIFICATION_TEXT_SIZE 80
#define NUM_LIMIT_SLOTS 10
#define NUM_ITEM_TABS 3
#define NUM_ARRANGE_MODES 8
#define ITEM_LIST_ROWS 10 // of the items and the key items, shown at once
#define KEY_ITEM_ROWS (MAX_KEY_ITEMS / 2)
#define MAX_STAT_BONUS 255
#define RESTORE_ALL 10000 // more HP or MP than anybody can have

// What the menu says when a limit manual is used.
typedef enum {
    LIMIT_MANUAL_LEARNED,
    LIMIT_MANUAL_TOO_EARLY,
    LIMIT_MANUAL_WRONG_CHARACTER,
    NUM_LIMIT_MANUAL_TEXTS, // for each character
} LimitManualText;

#define NUM_BACKUP_MATERIA 3

// What ITEMMENU_BackupCharacterEquipment keeps in Savemap.yuffie_stolen_materia.
typedef struct {
    u8 partyID[NUM_PARTY];
    u8 pad;
    u8 weapon;
    u8 armor;
    s32 weaponMateria[NUM_MATERIA_ROW];
    s32 armorMateria[NUM_MATERIA_ROW];
    s32 materia[NUM_BACKUP_MATERIA];
} CharacterBackup;

#ifdef ITEM_ONE_COLUMN
#define ITEM_COLUMNS 1
#define ITEM_PANEL_FRAMES 0
#define ITEM_CELL(table) CURSOR_ROW(table)
#define ITEM_CURSOR_X(table) 169
#define ARRANGE_WIDTH 87
#else
#define ITEM_COLUMNS 2
#define ITEM_CELL(table) CURSOR_CELL(table)
#define ITEM_CURSOR_X(table) ((table).column * 166 + 3)
#define ITEM_PANEL_FRAMES 10
#define ARRANGE_WIDTH 55
#define TAB_LABEL_SIZE 8
#define TAB_WIDTH 56
#define LIMIT_MANUAL_TEXT_SIZE 40
#endif
#define ITEM_ROWS (MAX_INVENTORY_COUNT / ITEM_COLUMNS)

#ifdef ITEM_ONE_COLUMN
#include "../../../retail/itemmenu/messages.inc"
#else
// What each character says about a limit manual, by LimitManualText: Cloud to Yuffie, Vincent and Cid.
// Then the only answer of Cait Sith.
u8 g_LimitManualText[25][LIMIT_MANUAL_TEXT_SIZE] = {
    {0x5D, 0x69, 0x4B, 0xAE, 0x3F, 0x97, 0x4B, 0x9D, 0x5F, 0x1D, 0x3E, 0xFF} /* "そうか！　わかったぞ。" */,
    {0xFC, 0xC5, 0x4F, 0x97, 0x4B, 0x87, 0x73, 0x6D, 0x73, 0xD2, 0xD2, 0xFF} /* "良くわからないな……" */,
    {0xFA, 0x9D, 0xFB, 0x88, 0x73, 0x6D, 0x73, 0x3E, 0xFF} /* "興味ないな。" */,
    {0x71, 0xA9, 0x3D, 0xFE, 0x25, 0xFA, 0xCD, 0x17, 0x9F, 0x79, 0xAB, 0x4B, 0xAE, 0xFF} /* "おぅ、簡単じゃねぇか！" */,
    {0x69, 0xAD, 0xAD, 0xAD, 0xAD, 0x3D, 0xFB, 0xBC, 0xFD, 0x7C, 0x6D, 0x1B, 0xAE, 0xAF, 0xFF} /* "うぉぉぉぉ、頭痛いぜ！？" */,
    {0x73, 0x99, 0x1F, 0x53, 0x89, 0x9F, 0xAF, 0x3F, 0xFC, 0xB7, 0xFC, 0xC0, 0x79, 0xAB, 0x1B, 0xAE, 0xFF} /* "なんだこりゃ？　関係ねぇぜ！" */,
    {0x45, 0xD1, 0x99, 0x3D, 0x5D, 0x69, 0x4B, 0x3D, 0x5D, 0x69, 0x73, 0x99, 0x1F, 0x3E, 0xFF} /* "ふ～ん、そうか、そうなんだ。" */,
    {0x73, 0x99, 0x1F, 0x4B, 0xFC, 0xC5, 0x4F, 0x97, 0x4B, 0x87, 0x73, 0x6D, 0xD2, 0xD2, 0xFF} /* "なんだか良くわからない……" */,
    {0x6B, 0x8D, 0x3D, 0x53, 0x8D, 0x41, 0xFE, 0x05, 0x69, 0xFB, 0x91, 0x7B, 0x79, 0x3E, 0xFF} /* "あれ、これは違う人のね。" */,
    {0x53, 0x8D, 0x25, 0x6D, 0x6D, 0x3D, 0x4B, 0x73, 0x3E, 0xFF} /* "これでいい、かな。" */,
    {0x6D, 0x7D, 0x3D, 0x7D, 0x1F, 0x1E, 0x82, 0x7F, 0x5F, 0x6D, 0x3E, 0xFF} /* "いま、まだダメみたい。" */,
    {0x53, 0x8D, 0x3D, 0x97, 0x5F, 0x57, 0x7B, 0x17, 0x9F, 0x73, 0x6D, 0x95, 0xD1, 0x3E, 0xFF} /* "これ、わたしのじゃないよ～。" */,
    {0x70, 0x6C, 0x86, 0x3D, 0x71, 0x09, 0x6F, 0x5F, 0x95, 0xD1, 0xAE, 0xFF} /* "オイラ、おぼえたよ～！" */,
    {0x97, 0x4B, 0x99, 0x73, 0x6D, 0x95, 0xD1, 0xAE, 0xFF} /* "わかんないよ～！" */,
    {0x70, 0x6C, 0x86, 0x3D, 0xFC, 0xB7, 0xFC, 0xC0, 0x73, 0x55, 0x5D, 0x69, 0x1F, 0x79, 0x3E, 0xFF} /* "オイラ、関係なさそうだね。" */,
    {0x86, 0x9C, 0x4C, 0xD0, 0xAE, 0x3F, 0x53, 0x8D, 0x25, 0x00, 0x9C, 0x60, 0x88, 0xAE, 0xFF} /* "ラッキー！　これでバッチリ！" */,
    {0x69, 0x3D, 0x69, 0xD1, 0x99, 0xAE, 0x3F, 0x97, 0x51, 0x97, 0x4B, 0x99, 0x73, 0x6D, 0x95, 0xAD, 0xAE, 0xFF} /* "う、う～ん！　わけわかんないよぉ！" */,
    {0xFB, 0x27, 0x52, 0x8C, 0xD1, 0x3D, 0x6D, 0x87, 0x73, 0x6D, 0x95, 0xAE, 0xFF} /* "何コレ～、いらないよ！" */,
    {0x53, 0x8D, 0x25, 0x3D, 0x7D, 0x59, 0x7D, 0x59, 0xFB, 0x91, 0xFB, 0x1D, 0x4B, 0x87, 0xFB, 0x19, 0x8D, 0x65, 0x93, 0x4F, 0xD2, 0xD2, 0xFF} /* "これで、ますます人間から離れてゆく……" */,
    {0x27, 0x69, 0x91, 0x87, 0x3D, 0xFC, 0xB5, 0x41, 0x7D, 0x1F, 0xFC, 0xCF, 0xFE, 0xA5, 0x87, 0x57, 0x6D, 0x3E, 0xFF} /* "どうやら、私はまだ未熟らしい。" */,
    {0xFC, 0xB5, 0x75, 0x41, 0xFB, 0x1E, 0xFB, 0x6F, 0x73, 0x85, 0x7B, 0x1F, 0x73, 0x3E, 0xFF} /* "私には無縁なものだな。" */,
    {0x71, 0xA9, 0x3D, 0xFA, 0x3A, 0x75, 0xFB, 0x0A, 0x9D, 0x5F, 0xAE, 0x3F, 0xFA, 0x21, 0x97, 0x5B, 0x65, 0x85, 0x87, 0x69, 0x1B, 0xAE, 0xFF} /* "おぅ、気に入った！　使わせてもらうぜ！" */,
    {0x60, 0x9C, 0x3D, 0x61, 0xA3, 0x9D, 0x67, 0xFA, 0x81, 0x4B, 0x87, 0x79, 0x6F, 0x1B, 0x3E, 0xFF} /* "チッ、ちょっと分からねえぜ。" */,
    {0x70, 0x8C, 0xFB, 0x22, 0x99, 0x17, 0x9F, 0x79, 0x6F, 0x73, 0x3E, 0xFB, 0x94, 0x4B, 0x75, 0x4F, 0x8D, 0x61, 0x7D, 0x6D, 0x73, 0xAE, 0xFF} /* "オレ様んじゃねえな。誰かにくれちまいな！" */,
    {0x08, 0x4E, 0x75, 0x41, 0xFC, 0xB7, 0xFC, 0xC0, 0x73, 0x6D, 0x25, 0x59, 0x3E, 0xFF} /* "ボクには関係ないです。" */,
};
// alphabetical order of the items
u16 g_ItemNameSortKeys[320] = {
#ifdef RETAIL_JP_INT
    225, 178, 27, 25, 26, 32, 277, 205, 163, 68, 40, 21, 269, 86, 152, 191, 84, 121, 24, 296, 159, 231, 232, 67, 99,
    72, 169, 94, 138, 247, 198, 54, 171, 286, 272, 273, 136, 137, 270, 267, 228, 192, 87, 181, 195, 154, 189, 125,
    62, 48, 265, 146, 261, 199, 30, 172, 104, 98, 13, 100, 131, 245, 106, 288, 263, 74, 180, 143, 55, 59, 160, 187,
    43, 243, 239, 120, 278, 124, 56, 234, 185, 276, 96, 285, 196, 109, 227, 148, 52, 200, 36, 90, 113, 49, 176, 97,
    149, 242, 127, 158, 95, 110, 155, 0, 47, 297, 298, 299, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310,
    311, 312, 313, 314, 315, 316, 317, 318, 319, 182, 254, 175, 183, 35, 37, 79, 206, 284, 260, 71, 259, 7, 8, 275,
    9, 289, 262, 253, 73, 135, 133, 167, 76, 264, 212, 46, 83, 38, 246, 91, 218, 53, 3, 60, 6, 174, 144, 238, 22,
    140, 170, 132, 292, 31, 179, 240, 257, 252, 61, 107, 88, 4, 78, 244, 210, 130, 57, 129, 220, 122, 282, 44, 256,
    217, 116, 214, 39, 18, 295, 203, 10, 215, 119, 123, 165, 226, 186, 102, 101, 82, 266, 166, 126, 223, 293, 194,
    103, 202, 50, 34, 224, 77, 51, 153, 249, 114, 201, 274, 42, 209, 11, 75, 216, 291, 81, 236, 213, 108, 233, 89,
    164, 115, 237, 70, 118, 279, 271, 19, 193, 190, 294, 64, 117, 177, 2, 156, 241, 219, 1, 145, 255, 45, 66, 65,
    134, 80, 211, 283, 28, 17, 5, 58, 16, 23, 207, 20, 111, 112, 208, 290, 63, 161, 168, 258, 29, 250, 93, 85, 150,
    188, 222, 15, 142, 151, 41, 147, 221, 139, 92, 229, 69, 184, 204, 105, 235, 33, 268, 281, 230, 287, 12, 157,
    128, 14, 173, 248, 141, 280, 251, 162, 197,
#else
    219, 172, 26, 24, 25, 31, 271, 199, 157, 66, 39, 20, 263, 84, 148, 185, 82, 117, 23, 290, 153, 225, 226, 65, 96,
    70, 163, 92, 134, 241, 192, 52, 165, 280, 266, 267, 132, 133, 264, 261, 222, 186, 85, 175, 189, 150, 183, 121,
    60, 46, 259, 142, 255, 193, 29, 166, 101, 95, 12, 97, 127, 239, 103, 282, 257, 72, 174, 139, 53, 57, 154, 181,
    42, 237, 233, 116, 272, 120, 54, 228, 179, 270, 93, 279, 190, 106, 221, 144, 50, 194, 35, 88, 109, 47, 170, 94,
    145, 236, 123, 291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309,
    310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 176, 248, 169, 177, 34, 36, 77, 200, 278, 254, 69, 253, 6, 7,
    269, 8, 283, 256, 247, 71, 131, 129, 161, 74, 258, 206, 45, 81, 37, 240, 89, 212, 51, 2, 58, 5, 168, 140, 232,
    21, 136, 164, 128, 286, 30, 173, 234, 251, 246, 59, 104, 86, 3, 76, 238, 204, 126, 55, 125, 214, 118, 276, 43,
    250, 211, 112, 208, 38, 17, 289, 197, 9, 209, 115, 119, 159, 220, 180, 99, 98, 80, 260, 160, 122, 217, 287, 188,
    100, 196, 48, 33, 218, 75, 49, 149, 243, 110, 195, 268, 41, 203, 10, 73, 210, 285, 79, 230, 207, 105, 227, 87,
    158, 111, 231, 68, 114, 273, 265, 18, 187, 184, 288, 62, 113, 171, 1, 151, 235, 213, 0, 141, 249, 44, 64, 63,
    130, 78, 205, 277, 27, 16, 4, 56, 15, 22, 201, 19, 107, 108, 202, 284, 61, 155, 162, 252, 28, 244, 91, 83, 146,
    182, 216, 14, 138, 147, 40, 143, 215, 135, 90, 223, 67, 178, 198, 102, 229, 32, 262, 275, 224, 281, 11, 152, 124,
    13, 167, 242, 137, 274, 245, 156, 191,
#endif
};
#endif
u8 g_MateriaPriority[92] = {MATERIA_RANKS};
u8 g_CoinTextureTim[1092]; // from the disc
#ifdef ITEM_ONE_COLUMN
#include "../../../retail/itemmenu/labels.inc"
#else
// the tabs, then the ways to arrange
u8 g_ItemMenuLabels[][TAB_LABEL_SIZE] = {
    {0x63, 0x4B, 0x69, 0xFF} /* "つかう" */,
    {0x5B, 0x6D, 0x67, 0x99, 0xFF} /* "せいとん" */,
    {0x4C, 0xD0, 0x6A, 0x6C, 0x64, 0x80, 0xFF} /* "キーアイテム" */,
    {0x17, 0x05, 0x99, 0x25, 0xFF} /* "じぶんで" */,
    {0x44, 0xA6, 0xD0, 0x8A, 0x26, 0xFF} /* "フィールド" */,
    {0x00, 0x66, 0x8A, 0xFF} /* "バトル" */,
    {0x73, 0x11, 0x8B, 0xFF} /* "なげる" */,
    {0x57, 0xA1, 0x8B, 0x6D, 0xFF} /* "しゅるい" */,
    {0x73, 0x7D, 0x6F, 0xFF} /* "なまえ" */,
    {0x71, 0x71, 0x6D, 0xFF} /* "おおい" */,
    {0x59, 0x4F, 0x73, 0x6D, 0xFF} /* "すくない" */,
    {0xFF} /* "" */,
    {0xFF} /* "" */,
};
#endif
s32 g_ItemMenuFlag = 0; // unused in the original
typedef enum {
    ITEM_WND_HEADER = 0,
    ITEM_WND_DESC = 1,
    ITEM_WND_LIST = 2,
    ITEM_WND_ARRANGE = 3,
} ItemMenuWindow;

MenuRect g_ItemMenuWindows[4] = {
    {0, 5, 364, 24},
    {0, 29, 364, 24},
    {0, 49, 364, 172},
    {132, 17, ARRANGE_WIDTH, 106},
};
// character by manual, ITEM_OMNISLASH first
u8 g_LimitManualOwner[8] = {
    CHAR_CLOUD, CHAR_BARRET, CHAR_TIFA, CHAR_AERITH, CHAR_RED, CHAR_YUFFIE, CHAR_VINCENT, CHAR_CID,
};
s32 g_ItemMenuSwapStep;
s32 g_ItemMenuSwapColumn;
s32 g_ItemMenuSwapRow;
u8 g_KeyItemList[76];
MenuTable g_ItemMenuWidgets[6]; // by ItemMenuScreen
s32 g_ItemMenuCurrentScreen;
MenuScrollbar g_ItemMenuScrollbar;
s32 g_ItemMenuPanelSlide; // frames until the party panel is in place
u8 g_ItemMenuNotificationText[256];
s32 g_MateriaStealLoot[MAX_STOLEN_MATERIA];

#include "../menu_sound.inc"

// Draws the icon of the kind of item (sword, armor...).
void ITEMMENU_DrawItemTypeIcon(x, y, itemId, color)
s16 x;
s16 y;
s32 itemId;
s32 color; // not used
{
    s32 icon;
    if (itemId < INV_TYPE_ITEM_END) {
        icon = ITEM_ICON_ITEM;
    } else if (itemId < INV_TYPE_WEAPON_END) {
        itemId -= INV_TYPE_WEAPON_START;
        if (itemId < WEAPON_INDEX_CLOUD_MAX) {
            icon = ITEM_ICON_SWORD;
        } else if (itemId < WEAPON_INDEX_TIFA_MAX) {
            icon = ITEM_ICON_GLOVE;
        } else if (itemId < WEAPON_INDEX_BARRET_MAX) {
            icon = ITEM_ICON_GUN_ARM;
        } else if (itemId < WEAPON_INDEX_RED_XIII_MAX) {
            icon = ITEM_ICON_CLIP;
        } else if (itemId < WEAPON_INDEX_AERIS_MAX) {
            icon = ITEM_ICON_STAFF;
        } else if (itemId < WEAPON_INDEX_CID_MAX) {
            icon = ITEM_ICON_SPEAR;
        } else if (itemId < WEAPON_INDEX_YUFFIE_MAX) {
            icon = ITEM_ICON_SHURIKEN;
        } else if (itemId < WEAPON_INDEX_CAIT_SITH_MAX) {
            icon = ITEM_ICON_MEGAPHONE;
        } else {
            icon = ITEM_ICON_GUN;
        }
    } else if (itemId < INV_TYPE_ARMOR_END) {
        icon = ITEM_ICON_ARMOR;
    } else {
        icon = ITEM_ICON_ACCESSORY;
    }
    {
        s32 u = ((icon & 1) << 4) | ITEM_ICON_BASE_U;
        s32 v = (((u32)icon >> 1) << 4) + ITEM_ICON_BASE_V;
        SysMenuDrawTexturedRect(x, y, u, v, ITEM_ICON_SIZE, ITEM_ICON_SIZE, ITEM_ICON_CLUT, 0);
    }
}

// Lists the key items the party has, the rest of the first MAX_KEY_ITEMS entries is KEY_ITEM_NONE.
static void BuildKeyItemList(void) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < MAX_KEY_ITEMS; i++) {
        if ((Savemap.memory_bank_1[BANK1_KEY_ITEMS + i / 8] >> (i & 7)) & 1) {
            g_KeyItemList[count++] = i;
        }
    }
    for (; count < MAX_KEY_ITEMS; count++) {
        g_KeyItemList[count] = KEY_ITEM_NONE;
    }
}

typedef u16 SortItem;
#include "../quicksort.inc"

static void SwapU16(u16* left, u16* right) {
    u16 rightValue = *right;
    u16 leftValue = *left;
    *left = rightValue;
    *right = leftValue;
}

// Returns the sign of value: -1, 0, or 1.
static s32 Sign(s32 value) {
    if (value != 0) {
        if (value < 0) {
            return -1;
        }
        return 1;
    }
    return 0;
}

// Sort comparator for the "Type" arrange option: orders inventory slots slotA
// and slotB by item id (low 9 bits; the item id space is grouped by type).
static s32 CompareItemsByType(s16 slotA, s16 slotB, u16** items) {
    u16 itemA = (*items)[slotA];
    u16 itemB = (*items)[slotB];
    return Sign(INV_ID(itemA) - INV_ID(itemB));
}

// Sort comparator for the "Most" arrange option: orders inventory slots by
// quantity (high 7 bits) descending, sending empty slots last.
static s32 CompareItemsByMost(s16 slotA, s16 slotB, u16** items) {
    s32 qtyA;
    s32 qtyB;
    u16 itemB;
    u16 itemA = (*items)[slotA];
    if (itemA == INV_EMPTY) {
        qtyA = 0;
    } else {
        qtyA = INV_COUNT(itemA);
    }
    itemB = (*items)[slotB];
    qtyB = INV_COUNT(itemB);
    if (itemB == INV_EMPTY) {
        qtyB = 0;
    }
    return Sign(qtyB - qtyA);
}

// Sort comparator for the "Least" arrange option: orders inventory slots by
// quantity (high 7 bits) ascending, sending empty slots to the end.
static s32 CompareItemsByLeast(s16 slotA, s16 slotB, u16** items) {
    u16 itemA = (*items)[slotA];
    s32 qtyA = (itemA == INV_EMPTY) ? SORT_KEY_EMPTY_SLOT : INV_COUNT(itemA);
    u16 itemB = (*items)[slotB];
    s32 qtyB = (itemB == INV_EMPTY) ? SORT_KEY_EMPTY_SLOT : INV_COUNT(itemB);
    return Sign(qtyA - qtyB);
}

// Sort comparator for the "Name" arrange option: orders inventory slots by a
// per-item sort-order table, sending empty slots to the end.
static s32 CompareItemsByName(s16 slotA, s16 slotB, u16** items) {
    u16 itemA = (*items)[slotA];
    s16 sortKeyA;
    u16 itemB;
    s16 sortKeyB;
    if (itemA == INV_EMPTY) {
        sortKeyA = SORT_KEY_EMPTY_SLOT;
    } else {
        sortKeyA = g_ItemNameSortKeys[INV_ID(itemA)];
    }
    itemB = (*items)[slotB];
    if (itemB == INV_EMPTY) {
        sortKeyB = SORT_KEY_EMPTY_SLOT;
    } else {
        sortKeyB = g_ItemNameSortKeys[INV_ID(itemB)];
    }
    return Sign(sortKeyA - sortKeyB);
}

// Sort comparator: groups the items without the restriction ahead of others; empty slots sort last.
static inline s32 CompareItemsByUse(s16 slotA, s16 slotB, u16** items, s32 restriction) {
    u16 itemA = (*items)[slotA];
    s32 priorityA;
    u16 itemB;
    s32 priorityB;
    if (itemA == INV_EMPTY) {
        priorityA = 0;
    } else {
        priorityA = (SysMenuGetInventoryRestrictionMask(INV_ID(itemA)) & restriction) ? 1 : 2;
    }
    itemB = (*items)[slotB];
    if (itemB == INV_EMPTY) {
        priorityB = 0;
    } else {
        priorityB = (SysMenuGetInventoryRestrictionMask(INV_ID(itemB)) & restriction) ? 1 : 2;
    }
    return Sign(priorityB - priorityA);
}

// The "Field", "Battle" and "Throw" arrange options
static s32 CompareItemsByField(s16 slotA, s16 slotB, u16** items) {
    return CompareItemsByUse(slotA, slotB, items, ITEM_RESTRICT_FIELD);
}

static s32 CompareItemsByBattle(s16 slotA, s16 slotB, u16** items) {
    return CompareItemsByUse(slotA, slotB, items, ITEM_RESTRICT_BATTLE);
}

static s32 CompareItemsByThrow(s16 slotA, s16 slotB, u16** items) {
    return CompareItemsByUse(slotA, slotB, items, ITEM_RESTRICT_THROW);
}

static void SwapItemSlots(s16 slotA, s16 slotB, u16** items) { SwapU16(&(*items)[slotA], &(*items)[slotB]); }

// The "Arrange" command: sorts the inventory. "Customize" swaps by hand instead.
static void ArrangeItems(s32 mode) {
    switch (mode) {
    case ITEM_ARRANGE_CUSTOMIZE:
        break;
    case ITEM_ARRANGE_FIELD:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByField, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_BATTLE:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByBattle, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_THROW:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByThrow, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_TYPE:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByType, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_NAME:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByName, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_MOST:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByMost, (SortSwap)SwapItemSlots);
        break;
    case ITEM_ARRANGE_LEAST:
        Quicksort(Savemap.inventory, MAX_INVENTORY_COUNT, (SortCmp)CompareItemsByLeast, (SortSwap)SwapItemSlots);
        break;
    }
}

void ITEMMENU_Init(void) {
    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
    SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR], 0, 0, NUM_ITEM_TABS, 1, 0, 0, NUM_ITEM_TABS,
                             1, 0, 0, WRAP_SAME, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_USE], 0, 0, ITEM_COLUMNS, ITEM_LIST_ROWS, 0, 0,
                             ITEM_COLUMNS, ITEM_ROWS, 0, 0, ITEM_COLUMNS == 1 ? WRAP_NONE : WRAP_NEXT, WRAP_NONE,
                             SCROLL_NONE);
    SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED], 0, 0, 1, NUM_PARTY, 0, 0, 1, NUM_PARTY,
                             0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    BuildKeyItemList();
}

static s32 IsCharacterHpFull(s32 partySlot) {
    return g_ActiveCharacters[partySlot].maxHp == g_ActiveCharacters[partySlot].hp;
}

static s32 IsCharacterMpFull(s32 partySlot) {
    return g_ActiveCharacters[partySlot].maxMp == g_ActiveCharacters[partySlot].mp;
}

// True if the character knows every limit but the one from a manual; false once that one is learned too.
static s32 HasLearnedBaseLimits(s32 charId) {
    s32 mask;
    s32 i;
    for (i = 0, mask = 0; i < NUM_LIMIT_SLOTS; i++) {
        if (SysGetLimitCmdId(charId, i) != LIMIT_CMD_NONE) {
            mask |= 1 << i;
        }
    }
    mask &= ~LIMIT_FINAL;
    return (Savemap.party[charId].limit_learn ^ mask) == 0;
}

// Restriction flags of an item in this place: the Tent and the Save Crystal
// can't be used everywhere.
static s32 GetItemUseFlagsContext(s32 itemId) {
    s32 flags = SysMenuGetInventoryRestrictionMask(itemId);
    if (itemId != ITEM_TENT) {
        if (itemId == ITEM_SAVE_CRYSTAL) {
            if (!(Savemap.memory_bank_4[BANK4_SAVE_CRYSTAL_FLAGS] & SAVE_CRYSTAL_USABLE_FLAG)) {
                flags |= ITEM_RESTRICT_FIELD;
            }
        }
    } else {
        if (g_MenuLockedMask & MENU_LOCK_SAVE) {
            flags |= ITEM_RESTRICT_FIELD;
        }
    }
    return flags;
}

// Always copies NOTIFICATION_TEXT_SIZE bytes, more than any of the texts has.
static void SetNotificationText(u8* text) {
    s32 i;

    for (i = 0; i < NOTIFICATION_TEXT_SIZE; i++) {
        g_ItemMenuNotificationText[i] = *text++;
    }
}

static inline s32 ItemRowY(s32 screen, s32 y) { return g_ItemMenuWidgets[screen].scrollAnimY * 4 + y; }
#ifdef ITEM_ONE_COLUMN
#define DrawItemLabel SysMenuDrawString
static inline s32 ArrangeRowY(s32 row) { return row * 12 + 6; }
#else
#define DrawItemLabel SysMenuDraw8widthFont
static inline s32 ArrangeRowY(s32 row) { return row * 12 + 8; }
#endif

// Declared s32 but returns nothing of use.
s32 ITEMMENU_Update(s32 frame) {
    MenuRect panel;
    RECT rect;
    s32 i, j, k, id, color, n, x, w, ok;
    s32 ch;
    u8 v;
    s32 fury;
    u16 item;
    const char* s;
    s32 y4;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (g_ItemMenuCurrentScreen == ITEMMENU_SCREEN_ITEM_SELECTED) {
#ifdef ITEM_ONE_COLUMN
        x = 0;
#else
        if (g_ItemMenuWidgets[ITEMMENU_SCREEN_USE].column == 0) {
            x = g_ItemMenuPanelSlide * 36 + 182;
        } else {
            x = -(g_ItemMenuPanelSlide * 36);
        }
#endif
        if (g_ItemMenuPanelSlide == 0) {
            s32 it = INV_ID(Savemap.inventory[ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE])]);
            if (it == ITEM_MEGALIXIR || it == ITEM_TENT) {
                SysMenuDrawCursor(x, (frame % NUM_PARTY) * 56 + 75);
            } else {
                SysMenuDrawCursor(x, g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row * 56 + 75);
            }
        }
#ifndef ITEM_ONE_COLUMN
        for (i = 0; i < NUM_PARTY; i++) {
            if (Savemap.partyID[i] != CHAR_EMPTY) {
                SysMenuDrawPartyStatus(x + 80, i * 56 + 59, i);
                SysMenuDrawPartyPortrait(x + 22, i * 56 + 54, i);
                setRECT(&rect, 0, 0, 256, 256);
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
            }
        }
        SysMenuSetWindowRect(&panel, x, 50, 170, 171);
        SysMenuDrawWindow(&panel);
#endif
        if (frame & 2) {
            SysMenuDrawCursor(ITEM_CURSOR_X(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE]),
                              g_ItemMenuWidgets[ITEMMENU_SCREEN_USE].row * 16 + 60);
        }
        if (g_ItemMenuPanelSlide != 0) {
            g_ItemMenuPanelSlide--;
        }
    }
    SysMenuDebugMark(0x80);
    switch (g_ItemMenuCurrentScreen) {
    case ITEMMENU_SCREEN_SELECTOR:
        SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        break;
    case ITEMMENU_SCREEN_USE:
        if (frame & 2) {
            SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        }
        SysMenuDrawCursor(ITEM_CURSOR_X(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE]),
                          g_ItemMenuWidgets[ITEMMENU_SCREEN_USE].row * 16 + 60);
        id = ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE]);
        item = Savemap.inventory[id];
        if (item != INV_EMPTY) {
            SysMenuDrawString(16, 35, SysKernGetString(STRING_ITEM, INV_ID(item), KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case ITEMMENU_SCREEN_ITEM_SELECTED:
        if (frame & 2) {
            SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        }
        id = ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE]);
        item = Savemap.inventory[id];
        if (item != INV_EMPTY) {
            SysMenuDrawString(16, 35, SysKernGetString(STRING_ITEM, INV_ID(item), KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    case ITEMMENU_SCREEN_KEY_ITEMS:
        if (frame & 2) {
            SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        }
        SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS].column * 166 + 3,
                          g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS].row * 16 + 60);
        id = CURSOR_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS]);
        if (g_KeyItemList[id] != KEY_ITEM_NONE) {
            SysMenuDrawString(16, 35, SysKernGetString(STRING_KEY_ITEM, g_KeyItemList[id], KERNEL_DESCRIPTION),
                              TEXT_WHITE);
        }
        break;
    case ITEMMENU_SCREEN_ARRANGE_SELECT:
        if (frame & 2) {
            SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        }
        y4 = g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_SELECT].row * 12 + 8;
        SysMenuDrawCursor(g_ItemMenuWindows[ITEM_WND_ARRANGE].x - 18, g_ItemMenuWindows[ITEM_WND_ARRANGE].y + y4);
        for (i = 0; i < NUM_ARRANGE_MODES; i++) {
            s32 yy = ArrangeRowY(i);
            DrawItemLabel(g_ItemMenuWindows[ITEM_WND_ARRANGE].x + 8, g_ItemMenuWindows[ITEM_WND_ARRANGE].y + yy,
                          g_ItemMenuLabels[NUM_ITEM_TABS + i], TEXT_WHITE);
        }
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        SysMenuDrawWindow(&g_ItemMenuWindows[ITEM_WND_ARRANGE]);
        break;
    case ITEMMENU_SCREEN_ARRANGE_CUSTOM:
        if (frame & 2) {
            SysMenuDrawCursor(g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column * TAB_WIDTH + 8, 12);
        }
        id = ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM]);
        item = Savemap.inventory[id];
        if (item != INV_EMPTY) {
            SysMenuDrawString(16, 35, SysKernGetString(STRING_ITEM, INV_ID(item), KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        break;
    }
    SysMenuDebugMark(8);
#ifdef ITEM_ONE_COLUMN
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    if (g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column != KEY_ITEMS_MENU_SELECTED) {
        for (i = 0; i < NUM_PARTY; i++) {
            if (Savemap.partyID[i] != CHAR_EMPTY) {
                SysMenuDrawPartyStatus(80, i * 56 + 59, i);
                SysMenuDrawPartyPortrait(22, i * 56 + 54, i);
                setRECT(&rect, 0, 0, 256, 256);
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
            }
        }
        SysMenuSetWindowRect(&panel, 0, 50, 170, 171);
        SysMenuDrawWindow(&panel);
    }
#endif
    for (k = 0; k < NUM_ITEM_TABS; k++) {
        DrawItemLabel(k * TAB_WIDTH + 34, 13, g_ItemMenuLabels[k], TEXT_WHITE);
    }
#ifndef ITEM_ONE_COLUMN
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#endif
    setRECT(&rect, 0, 0, 364, 224);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    if (g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column != KEY_ITEMS_MENU_SELECTED) {
        if (g_ItemMenuCurrentScreen == ITEMMENU_SCREEN_ARRANGE_CUSTOM) {
            if (g_ItemMenuSwapStep != 0 && (frame & 2)) {
                s32 y = (g_ItemMenuSwapRow - g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].rowOffset) * 16 +
                        g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].scrollAnimY * 4;
                if (y >= -11 && y < 260) {
#ifdef ITEM_ONE_COLUMN
                    SysMenuDrawCursor(165, y + 56);
#else
                    SysMenuDrawCursor(g_ItemMenuSwapColumn * 166 - 1, y + 56);
#endif
                }
            }
            SysMenuDrawCursor(ITEM_CURSOR_X(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM]),
                              g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].row * 16 + 60);
            w = ITEMMENU_SCREEN_ARRANGE_CUSTOM;
        } else {
            w = ITEMMENU_SCREEN_USE;
        }
        g_ItemMenuScrollbar.visibleRows = ITEM_LIST_ROWS;
        g_ItemMenuScrollbar.totalRows = ITEM_ROWS;
        g_ItemMenuScrollbar.topRow = g_ItemMenuWidgets[w].rowOffset;
        g_ItemMenuScrollbar.track.x = 352;
        g_ItemMenuScrollbar.track.y = 53;
        g_ItemMenuScrollbar.track.w = 10;
        g_ItemMenuScrollbar.track.h = 165;
        SysMenuDrawScrollbar(&g_ItemMenuScrollbar);
        n = ITEM_LIST_ROWS;
        if (g_ItemMenuWidgets[w].scrolling != 0) {
            n = ITEM_LIST_ROWS + 1;
        }
        SysMenuDebugMark(9);
#ifdef ITEM_ONE_COLUMN
        for (k = 0; k < n; k++) {
            u16 item;
            x = g_ItemMenuWidgets[w].rowOffset + k;
            item = Savemap.inventory[x];
            if (item != INV_EMPTY) {
                s32 y;
                id = INV_ID(item);
                color = (GetItemUseFlagsContext(id) & ITEM_RESTRICT_FIELD) == 0 ? TEXT_WHITE : TEXT_GREY;
                y = k * 16;
                s = SysKernGetString(STRING_ITEM, id, KERNEL_NAME);
                SysMenuDrawString(214, y + ItemRowY(w, 58), s, color);
            }
        }
        for (k = 0; k < n; k++) {
            u16 item;
            x = g_ItemMenuWidgets[w].rowOffset + k;
            item = Savemap.inventory[x];
            if (item != INV_EMPTY) {
                s32 count = INV_COUNT(item);
                id = INV_ID(item);
                color = (GetItemUseFlagsContext(id) & ITEM_RESTRICT_FIELD) == 0 ? TEXT_WHITE : TEXT_GREY;
                ITEMMENU_DrawItemTypeIcon(196, k * 16 + ItemRowY(w, 56), id, 0);
                SysMenuDrawSingleFontLetter(319, k * 16 + ItemRowY(w, 60), FONT_COLON, color);
                SysMenuDrawDigitsWithoutLeadingZeroes(320, k * 16 + ItemRowY(w, 59), count, 3, color);
            }
        }
#else
        for (k = 0; k < n; k++) {
            x = (g_ItemMenuWidgets[w].rowOffset + k) * ITEM_COLUMNS;
            for (j = 0; j < ITEM_COLUMNS; j++) {
                u16 item = Savemap.inventory[x + j];
                if (item != INV_EMPTY) {
                    s32 y;
                    id = INV_ID(item);
                    color = (GetItemUseFlagsContext(id) & ITEM_RESTRICT_FIELD) == 0 ? TEXT_WHITE : TEXT_GREY;
                    y = k * 16;
                    s = SysKernGetString(STRING_ITEM, id, KERNEL_NAME);
                    SysMenuDrawString(j * 166 + 48, y + ItemRowY(w, 58), s, color);
                }
            }
        }
        for (k = 0; k < n; k++) {
            x = (g_ItemMenuWidgets[w].rowOffset + k) * ITEM_COLUMNS;
            for (j = 0; j < ITEM_COLUMNS; j++) {
                u16 item = Savemap.inventory[x + j];
                if (item != INV_EMPTY) {
                    s32 count = INV_COUNT(item);
                    id = INV_ID(item);
                    color = (GetItemUseFlagsContext(id) & ITEM_RESTRICT_FIELD) == 0 ? TEXT_WHITE : TEXT_GREY;
                    ITEMMENU_DrawItemTypeIcon(j * 166 + 30, k * 16 + ItemRowY(w, 56), id, 0);
                    SysMenuDrawSingleFontLetter(j * 166 + 141, k * 16 + ItemRowY(w, 60), FONT_COLON, color);
                    SysMenuDrawDigitsWithoutLeadingZeroes(j * 166 + 142, k * 16 + ItemRowY(w, 59), count, 3, color);
                }
            }
        }
#endif
    } else {
        g_ItemMenuScrollbar.visibleRows = ITEM_LIST_ROWS;
        g_ItemMenuScrollbar.totalRows = KEY_ITEM_ROWS;
        g_ItemMenuScrollbar.topRow = g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS].rowOffset;
        g_ItemMenuScrollbar.track.x = 352;
        g_ItemMenuScrollbar.track.y = 53;
        g_ItemMenuScrollbar.track.w = 10;
        g_ItemMenuScrollbar.track.h = 165;
        SysMenuDrawScrollbar(&g_ItemMenuScrollbar);
        SysMenuDebugMark(9);
        for (k = 0; k < ITEM_LIST_ROWS + 2; k++) {
            x = (g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS].rowOffset + k) * 2;
            for (j = 0; j < 2; j++) {
                id = x + j;
                if (g_KeyItemList[id] != KEY_ITEM_NONE) {
                    s32 y = k * 16;
                    s = SysKernGetString(STRING_KEY_ITEM, g_KeyItemList[id], KERNEL_NAME);
                    SysMenuDrawString(j * 166 + 32, y + ItemRowY(ITEMMENU_SCREEN_KEY_ITEMS, 58), s, TEXT_WHITE);
                }
            }
        }
    }
    setRECT(&rect, 0, 53, 364, 165);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    for (i = 0; i <= ITEM_WND_LIST; i++) {
        SysMenuDrawWindow(&g_ItemMenuWindows[i]);
    }
    if (SysMenuGetMenuListState() != MENU_LIST_CLOSED) {
        return 0;
    }
    SysMenuHandleButtons(&g_ItemMenuWidgets[g_ItemMenuCurrentScreen]);
    switch (g_ItemMenuCurrentScreen) {
    case ITEMMENU_SCREEN_SELECTOR:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            switch (g_ItemMenuWidgets[ITEMMENU_SCREEN_SELECTOR].column) {
            case USE_ITEM_MENU_SELECTED:
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                break;
            case ARRANGE_MENU_SELECTED:
                SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_SELECT], 0, 0, 1, NUM_ARRANGE_MODES,
                                         0, 0, 1, NUM_ARRANGE_MODES, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_ARRANGE_SELECT;
                break;
            case KEY_ITEMS_MENU_SELECTED:
                SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_KEY_ITEMS], 0, 0, 2, ITEM_LIST_ROWS, 0, 0,
                                         2, KEY_ITEM_ROWS, 0, 0, WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_KEY_ITEMS;
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
        }
        break;
    case ITEMMENU_SCREEN_USE:
        if (g_ItemMenuWidgets[ITEMMENU_SCREEN_USE].scrolling == 0) {
            if (g_Pad0KeysPressed & PAD_CIRCLE) {
                u16 item;
                id = ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE]);
                item = Savemap.inventory[id];
                if (item != INV_EMPTY) {
                    id = INV_ID(item);
                    if (!(GetItemUseFlagsContext(id) & ITEM_RESTRICT_FIELD)) {
                        switch (id) {
#ifdef ITEM_ONE_COLUMN
                        case ITEM_EARTH_HARP:
                            // Left over from tests: Cait Sith and Vincent start again with a full limit gauge
                            PlaySfx(SFX_MENU_APPLY);
                            Savemap.party[CHAR_CAITSITH].level = 1;
                            Savemap.party[CHAR_CAITSITH].limit_level = 1;
                            Savemap.party[CHAR_CAITSITH].char_id = CHAR_CAITSITH;
                            Savemap.party[CHAR_CAITSITH].limit_charge = LIMIT_GAUGE_FULL;
                            Savemap.party[CHAR_CAITSITH].exp = 0xFFFFFF;
                            Savemap.party[CHAR_VINCENT].level = 1;
                            Savemap.party[CHAR_VINCENT].char_id = CHAR_VINCENT;
                            Savemap.party[CHAR_VINCENT].limit_level = 1;
                            Savemap.party[CHAR_VINCENT].limit_charge = LIMIT_GAUGE_FULL;
                            Savemap.party[CHAR_VINCENT].exp = 0xFFFFFF;
                            break;
#endif
                        case ITEM_SAVE_CRYSTAL:
                            PlaySfx(SFX_MENU_APPLY);
                            Savemap.memory_bank_4[BANK4_SAVE_CRYSTAL_FLAGS] |= SAVE_CRYSTAL_USED_FLAG;
                            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
                            SysMenuLoadMenuFileById(YAMA_NONE);
                            SysMenuClose();
                            break;
                        default:
                            PlaySfx(SFX_MENU_CURSOR_MOVE);
                            g_ItemMenuPanelSlide = ITEM_PANEL_FRAMES;
                            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_ITEM_SELECTED;
                            break;
                        }
                    } else {
                        PlaySfx(SFX_MENU_BAD);
                    }
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
            } else if (g_Pad0KeysPressed & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_SELECTOR;
            }
        }
        break;
    case ITEMMENU_SCREEN_ITEM_SELECTED:
        if (g_ItemMenuPanelSlide != 0) {
            break;
        }
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            id = INV_ID(Savemap.inventory[ITEM_CELL(g_ItemMenuWidgets[ITEMMENU_SCREEN_USE])]);
            // The party ID is also the index of the saved character below, which it is not for young Cloud and
            // Sephiroth: with them the sources, Hyper and Tranquilizer write past Savemap.party, and a manual shows
            // what follows g_LimitManualText.
            ch = Savemap.partyID[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row];
            if (ch == CHAR_EMPTY && id != ITEM_MEGALIXIR && id != ITEM_TENT) {
                PlaySfx(SFX_MENU_BAD);
                break;
            }
            switch (id) {
            case ITEM_HYPER:
                v = Savemap.party[ch].status_flags;
                if (!(v & STATUS_FURY)) {
                    if (!(v & STATUS_SADNESS)) {
                        Savemap.party[ch].status_flags = v | STATUS_FURY;
                    } else {
                        Savemap.party[ch].status_flags = v & ~STATUS_SADNESS;
                    }
                    PlaySfx(SFX_MENU_APPLY);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_TRANQUILIZER:
                v = Savemap.party[ch].status_flags;
                fury = v & STATUS_FURY;
                if (fury || !(v & STATUS_SADNESS)) {
                    if (fury) {
                        Savemap.party[ch].status_flags = v & ~STATUS_FURY;
                    } else {
                        Savemap.party[ch].status_flags = v | STATUS_SADNESS;
                    }
                    PlaySfx(SFX_MENU_APPLY);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_OMNISLASH:
            case ITEM_CATASTROPHE:
            case ITEM_FINAL_HEAVEN:
            case ITEM_GREAT_GOSPEL:
            case ITEM_COSMO_MEMORY:
            case ITEM_ALL_CREATION:
            case ITEM_CHAOS:
            case ITEM_HIGHWIND:
                if (ch == g_LimitManualOwner[id - ITEM_OMNISLASH]) {
                    if (HasLearnedBaseLimits(ch) != 0) {
                        PlaySfx(SFX_LEVEL_UP);
                        Savemap.party[g_LimitManualOwner[id - ITEM_OMNISLASH]].limit_learn |= LIMIT_FINAL;
                        SysMenuRemoveItem(INV_ENTRY(1, id));
                        if (SysMenuSearchItem(id) == INV_EMPTY) {
                            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                        }
                        SetNotificationText(
                            g_LimitManualText[(id - ITEM_OMNISLASH) * NUM_LIMIT_MANUAL_TEXTS + LIMIT_MANUAL_LEARNED]);
                        SysMenuRequestAddWindow(g_ItemMenuNotificationText, TEXT_WHITE);
                    } else {
                        SetNotificationText(
                            g_LimitManualText[(id - ITEM_OMNISLASH) * NUM_LIMIT_MANUAL_TEXTS + LIMIT_MANUAL_TOO_EARLY]);
                        SysMenuRequestAddWindow(g_ItemMenuNotificationText, TEXT_WHITE);
                        PlaySfx(SFX_MENU_BAD);
                    }
                } else {
                    if (ch == CHAR_CAITSITH) {
                        SetNotificationText(g_LimitManualText[LEN(g_LimitManualOwner) * NUM_LIMIT_MANUAL_TEXTS]);
                    } else {
                        SetNotificationText(g_LimitManualText[(ch >= CHAR_CAITSITH ? (ch - 1) * NUM_LIMIT_MANUAL_TEXTS
                                                                                   : ch * NUM_LIMIT_MANUAL_TEXTS) +
                                                              LIMIT_MANUAL_WRONG_CHARACTER]);
                    }
                    SysMenuRequestAddWindow(g_ItemMenuNotificationText, TEXT_WHITE);
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_POWER_SOURCE:
            case ITEM_GUARD_SOURCE:
            case ITEM_MAGIC_SOURCE:
            case ITEM_MIND_SOURCE:
            case ITEM_SPEED_SOURCE:
            case ITEM_LUCK_SOURCE:
                switch (id) {
                case ITEM_POWER_SOURCE:
                    if (Savemap.party[ch].strength_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].strength_bonus++;
                    break;
                case ITEM_GUARD_SOURCE:
                    if (Savemap.party[ch].vitality_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].vitality_bonus++;
                    break;
                case ITEM_MAGIC_SOURCE:
                    if (Savemap.party[ch].magic_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].magic_bonus++;
                    break;
                case ITEM_MIND_SOURCE:
                    if (Savemap.party[ch].spirit_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].spirit_bonus++;
                    break;
                case ITEM_SPEED_SOURCE:
                    if (Savemap.party[ch].dexterity_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].dexterity_bonus++;
                    break;
                case ITEM_LUCK_SOURCE:
                    if (Savemap.party[ch].luck_bonus >= MAX_STAT_BONUS) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    Savemap.party[ch].luck_bonus++;
                    break;
                }
                PlaySfx(SFX_MENU_APPLY);
                SysInitPlayerStatFromEquip(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row);
                SysInitPlayerStatFromMateria((u8)g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row);
                SysMenuRemoveItem(INV_ENTRY(1, id));
                if (SysMenuSearchItem(id) != INV_EMPTY) {
                    return 0;
                }
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                return 0;
            case ITEM_POTION:
                if (IsCharacterHpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddHpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_POTION_HP);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_HI_POTION:
                if (IsCharacterHpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddHpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row,
                                             RESTORE_HI_POTION_HP);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_ETHER:
                if (IsCharacterMpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddMpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_ETHER_MP);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_TURBO_ETHER:
                if (IsCharacterMpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddMpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_ALL);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_PHOENIXDOWN:
                if (g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp == 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddHpByPartyId(
                        g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row,
                        g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].maxHp / 4);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_TENT:
                // A dead member counts here but gets nothing: with the others at full HP and MP the item is wasted.
                for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                    if (Savemap.partyID[i] != CHAR_EMPTY && (IsCharacterHpFull(i) == 0 || IsCharacterMpFull(i) == 0)) {
                        ok = 1;
                    }
                }
                if (ok != 0) {
                    for (i = 0; i < NUM_PARTY; i++) {
                        if (g_ActiveCharacters[i].hp != 0 && Savemap.partyID[i] != CHAR_EMPTY) {
                            SystemMenuAddHpByPartyId(i, RESTORE_ALL);
                            SystemMenuAddMpByPartyId(i, RESTORE_ALL);
                        }
                    }
                    PlaySfx(SFX_MENU_APPLY);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_XPOTION:
                if (IsCharacterHpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddHpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_ALL);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_ELIXIR:
                if ((IsCharacterHpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0 ||
                     IsCharacterMpFull(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row) == 0) &&
                    g_ActiveCharacters[g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row].hp != 0) {
                    PlaySfx(SFX_MENU_APPLY);
                    SystemMenuAddHpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_ALL);
                    SystemMenuAddMpByPartyId(g_ItemMenuWidgets[ITEMMENU_SCREEN_ITEM_SELECTED].row, RESTORE_ALL);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case ITEM_MEGALIXIR:
                // The same as the Tent.
                for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                    if (Savemap.partyID[i] != CHAR_EMPTY && (IsCharacterHpFull(i) == 0 || IsCharacterMpFull(i) == 0)) {
                        ok = 1;
                    }
                }
                if (ok != 0) {
                    for (i = 0; i < NUM_PARTY; i++) {
                        if (g_ActiveCharacters[i].hp != 0 && Savemap.partyID[i] != CHAR_EMPTY) {
                            SystemMenuAddHpByPartyId(i, RESTORE_ALL);
                            SystemMenuAddMpByPartyId(i, RESTORE_ALL);
                        }
                    }
                    PlaySfx(SFX_MENU_APPLY);
                    SysMenuRemoveItem(INV_ENTRY(1, id));
                    if (SysMenuSearchItem(id) != INV_EMPTY) {
                        return 0;
                    }
                    g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
                    return 0;
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_USE;
        }
        break;
    case ITEMMENU_SCREEN_KEY_ITEMS:
        if (g_Pad0KeysPressed & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_SELECTOR;
        }
        break;
    case ITEMMENU_SCREEN_ARRANGE_SELECT:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            if (g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_SELECT].row == ITEM_ARRANGE_CUSTOMIZE) {
                SysMenuSetCursorMovement(&g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM], 0, 0, ITEM_COLUMNS,
                                         ITEM_LIST_ROWS, 0, 0, ITEM_COLUMNS, ITEM_ROWS, 0, 0,
                                         ITEM_COLUMNS == 1 ? WRAP_NONE : WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
                g_ItemMenuSwapStep = 0;
                g_ItemMenuSwapColumn = 0;
                g_ItemMenuSwapRow = 0;
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_ARRANGE_CUSTOM;
            } else {
                ArrangeItems(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_SELECT].row);
                g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_SELECTOR;
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_SELECTOR;
        }
        break;
    case ITEMMENU_SCREEN_ARRANGE_CUSTOM:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            switch (g_ItemMenuSwapStep) {
            case 0:
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                g_ItemMenuSwapColumn = g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].column;
                g_ItemMenuSwapRow = CURSOR_ROW(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM]);
                g_ItemMenuSwapStep++;
                break;
            case 1: {
#ifdef ITEM_ONE_COLUMN
                u16* first;
                u16 item;
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                first = &Savemap.inventory[g_ItemMenuSwapRow];
                item = *first;
                *first = Savemap.inventory[CURSOR_ROW(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM])];
                g_ItemMenuSwapStep = 0;
                Savemap.inventory[CURSOR_ROW(g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM])] = item;
#else
                u16* first;
                u16 item;
                s8* column;
                s32 cell;
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                first = &Savemap.inventory[g_ItemMenuSwapRow * ITEM_COLUMNS + g_ItemMenuSwapColumn];
                column = &g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].column;
                item = *first;
                cell = g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].row * ITEM_COLUMNS + *column;
                g_ItemMenuSwapStep = 0;
                *first =
                    Savemap
                        .inventory[g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].rowOffset * ITEM_COLUMNS + cell];
                Savemap.inventory[g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].rowOffset * ITEM_COLUMNS +
                                  (g_ItemMenuWidgets[ITEMMENU_SCREEN_ARRANGE_CUSTOM].row * ITEM_COLUMNS + *column)] =
                    item;
#endif
                break;
            }
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            g_ItemMenuCurrentScreen = ITEMMENU_SCREEN_SELECTOR;
        }
        break;
    }
    return 0;
}

void ITEMMENU_Exit(void) {}

// Yuffie takes the materia with the highest priority. These three functions keep
// the best MAX_STOLEN_MATERIA of those offered in g_MateriaStealLoot.
static void EvictWeakestStolenMateria(s32 newMateria, s32 priority) {
    s32 i;

    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        if (g_MateriaPriority[MATERIA_ID(g_MateriaStealLoot[i])] == priority) {
            g_MateriaStealLoot[i] = newMateria;
            return;
        }
    }
}

static s32 GetLowestStealPriority(void) {
    s32 i;
    s32 lowest;

    lowest = 0xFF;
    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        s32 priority = g_MateriaPriority[MATERIA_ID(g_MateriaStealLoot[i])];
        if (priority < lowest) {
            lowest = priority;
        }
    }
    return lowest;
}

static void OfferMateriaToSteal(s32* materia) {
    s32 i;
    s32 lowest;

    if (*materia == MATERIA_EMPTY) {
        return;
    }
    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        if (g_MateriaStealLoot[i] == MATERIA_EMPTY) {
            g_MateriaStealLoot[i] = *materia;
            return;
        }
    }
    lowest = GetLowestStealPriority();
    if (g_MateriaPriority[MATERIA_ID(*materia)] < lowest) {
        return;
    }
    EvictWeakestStolenMateria(*materia, lowest);
}

// Puts a returned materia into the first free weapon or armor slot, from the
// last character to the first. Returns 0 if placed, 1 if no slot was free.
static s32 ReequipReturnedMateria(s32 materia) {
    s32 charId;
    s32 i;
    s32 j;

    for (charId = NUM_CHARACTERS - 1; charId != -1; charId--) {
        if ((Savemap.phs_visibility_mask >> charId) & 1) {
            for (i = 0; i < NUM_MATERIA_ROW; i++) {
                if (Savemap.party[charId].materia_weapon[i] == MATERIA_EMPTY &&
                    g_WeaponTable[Savemap.party[charId].weapon].materiaSlot[i] != SLOT_NONE) {
                    Savemap.party[charId].materia_weapon[i] = materia;
                    return 0;
                }
            }
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                if (Savemap.party[charId].materia_armor[j] == MATERIA_EMPTY &&
                    g_ArmorTable[Savemap.party[charId].armor].materiaSlot[j] != SLOT_NONE) {
                    Savemap.party[charId].materia_armor[j] = materia;
                    return 0;
                }
            }
        }
    }
    return 1;
}

static void RemoveMateriaFromPlayer(s32 materia) {
    s32 charId;
    s32 i;

    for (charId = 0; charId < NUM_CHARACTERS; charId++) {
        if ((Savemap.phs_visibility_mask >> charId) & 1) {
            for (i = 0; i < NUM_MATERIA_ROW; i++) {
                if (Savemap.party[charId].materia_weapon[i] == materia) {
                    Savemap.party[charId].materia_weapon[i] = MATERIA_EMPTY;
                    return;
                }
            }
            for (i = 0; i < NUM_MATERIA_ROW; i++) {
                if (Savemap.party[charId].materia_armor[i] == materia) {
                    Savemap.party[charId].materia_armor[i] = MATERIA_EMPTY;
                    return;
                }
            }
        }
    }
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        if (Savemap.materia[i] == materia) {
            Savemap.materia[i] = MATERIA_EMPTY;
            return;
        }
    }
}

static void FinalizeMateriaSteal(void) {
    s32 i;

    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        if (g_MateriaStealLoot[i] != MATERIA_EMPTY) {
            RemoveMateriaFromPlayer(g_MateriaStealLoot[i]);
        }
    }
    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        Savemap.yuffie_stolen_materia[i] = g_MateriaStealLoot[i];
    }
}

// Moves the best MAX_STOLEN_MATERIA of the equipped and the unused materia into
// Savemap.yuffie_stolen_materia.
void ITEMMENU_StealBestMateria(void) {
    s32 n;
    s32 charId;
    s32 i;
    s32 j;

    for (n = 0; n < MAX_STOLEN_MATERIA; n++) {
        g_MateriaStealLoot[n] = MATERIA_EMPTY;
    }
    for (charId = 0; charId < NUM_CHARACTERS; charId++) {
        if ((Savemap.phs_visibility_mask >> charId) & 1) {
            for (i = 0; i < NUM_MATERIA_ROW; i++) {
                OfferMateriaToSteal(&Savemap.party[charId].materia_weapon[i]);
            }
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                OfferMateriaToSteal(&Savemap.party[charId].materia_armor[j]);
            }
        }
    }
    for (i = 0; i < MAX_MATERIA_COUNT; i++) {
        OfferMateriaToSteal(&Savemap.materia[i]);
    }
    FinalizeMateriaSteal();
}

// Gives back what Yuffie stole: into free slots of the equipment, the rest into
// the materia inventory.
void ITEMMENU_ReturnStolenMateria(void) {
    s32 i;

    for (i = 0; i < MAX_STOLEN_MATERIA; i++) {
        if (Savemap.yuffie_stolen_materia[i] != MATERIA_EMPTY) {
            if (ReequipReturnedMateria(Savemap.yuffie_stolen_materia[i]) != 0) {
                SysMenuAddMateria(Savemap.yuffie_stolen_materia[i]);
            }
        }
    }
}

// Moves the materia and the accessory of a character into the inventories.
void ITEMMENU_UnequipMateriaAndAccessory(s32 charId) {
    s32 i;

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (Savemap.party[charId].materia_weapon[i] != MATERIA_EMPTY) {
            SysMenuAddMateria(Savemap.party[charId].materia_weapon[i]);
            Savemap.party[charId].materia_weapon[i] = MATERIA_EMPTY;
        }
    }
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (Savemap.party[charId].materia_armor[i] != MATERIA_EMPTY) {
            SysMenuAddMateria(Savemap.party[charId].materia_armor[i]);
            Savemap.party[charId].materia_armor[i] = MATERIA_EMPTY;
        }
    }
    if (Savemap.party[charId].accessory != ACCESSORY_NONE) {
        SysMenuAddItem(INV_ENTRY(1, Savemap.party[charId].accessory + INV_TYPE_ACCESSORY_START));
        Savemap.party[charId].accessory = ACCESSORY_NONE;
    }
}

// Puts away the party, the equipment of a character and the first three materia
// of the inventory; the place of the stolen materia is used for that. The
// character is left with weapon 0, the same armor and no materia.
void ITEMMENU_BackupCharacterEquipment(s32 charId) {
    CharacterBackup* backup = (CharacterBackup*)Savemap.yuffie_stolen_materia;
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        backup->partyID[i] = Savemap.partyID[i];
    }
    backup->weapon = Savemap.party[charId].weapon;
    backup->armor = Savemap.party[charId].armor;
    for (i = 0; i < NUM_BACKUP_MATERIA; i++) {
        backup->materia[i] = Savemap.materia[i];
        Savemap.materia[i] = MATERIA_EMPTY;
    }
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        backup->weaponMateria[i] = Savemap.party[charId].materia_weapon[i];
        Savemap.party[charId].materia_weapon[i] = MATERIA_EMPTY;
        backup->armorMateria[i] = Savemap.party[charId].materia_armor[i];
        Savemap.party[charId].materia_armor[i] = MATERIA_EMPTY;
    }
    Savemap.party[charId].weapon = 0;
}

// Undoes ITEMMENU_BackupCharacterEquipment; what the character got since is lost.
void ITEMMENU_RestoreCharacterEquipment(s32 charId) {
    CharacterBackup* backup = (CharacterBackup*)Savemap.yuffie_stolen_materia;
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = backup->partyID[i];
    }
    Savemap.party[charId].weapon = backup->weapon;
    Savemap.party[charId].armor = backup->armor;
    for (i = 0; i < NUM_BACKUP_MATERIA; i++) {
        Savemap.materia[i] = backup->materia[i];
    }
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        Savemap.party[charId].materia_weapon[i] = backup->weaponMateria[i];
        Savemap.party[charId].materia_armor[i] = backup->armorMateria[i];
    }
}

// Loads the coin pattern (64x32, 4bpp) and its CLUT. It stays in VRAM and
// scrolls behind the amount prompt of the battle command that throws coins.
void ITEMMENU_LoadCoinTexture(void) { MENU_LoadTim((u32*)g_CoinTextureTim, 1008, 288, 272, 480); }
