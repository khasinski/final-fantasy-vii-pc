#ifndef MAIN_SYSMENU_H
#define MAIN_SYSMENU_H

#include <game.h>

// Control codes of the FF7 text encoding. Plain characters are glyph indices.
enum {
#if defined(RETAIL) || defined(FIELD_LATIN_TEXT) // the font of the releases with Latin letters
    TEXT_SPACE = 0x00,
    TEXT_QUOTE = 0x02,
    TEXT_COMMA = 0x0C,
    TEXT_PERIOD = 0x0E,
    TEXT_ELLIPSIS = 0xA9,
    TEXT_CHOICE_INDENT = 0xE0, // 10 spaces
    TEXT_INDENT,               // 4 spaces
    TEXT_COMMA_SPACE,          // and other common pairs
    TEXT_PERIOD_QUOTE,
    TEXT_ELLIPSIS_QUOTE,
#else
    TEXT_SPACE = 0x3F,
    TEXT_ELLIPSIS = 0xD2,
#endif
    TEXT_NEWLINE = 0xE7,
    TEXT_PAGE_END = 0xE8, // 0xE8 and 0xE9 both close a dialog page
    TEXT_PAGE_END2 = 0xE9,
    TEXT_CLOUD = 0xEA, // names of the characters
    TEXT_BARRET,
    TEXT_TIFA,
    TEXT_AERITH,
    TEXT_REDXIII,
    TEXT_YUFFIE,
    TEXT_CAITSITH,
    TEXT_VINCENT,
    TEXT_CID,
    TEXT_PARTY1, // names of the party members
    TEXT_PARTY2,
    TEXT_PARTY3,
    TEXT_BUTTON = 0xF6, // 0xF6-0xF9: circle, triangle, square, cross
    TEXT_COLOR = 0xF8,  // menu strings: colour prefix, not drawn
    TEXT_FONT_PAGE1 = 0xFA,
    TEXT_FONT_PAGE2 = 0xFB,
    TEXT_FONT_PAGE3 = 0xFC,
    TEXT_FONT_PAGE4 = 0xFD,
    TEXT_FONT_PAGE5 = 0xFE, // or a dialog attribute when the next byte is 0xD2 and up
    TEXT_END = 0xFF,
};

// Second byte of a 0xFE dialog attribute.
enum {
    TEXT_ATTR_COLOR = 0xD2, // 0xD2-0xD9: one of 8 colours
    TEXT_ATTR_BLINK = 0xDA,
    TEXT_ATTR_RAINBOW = 0xDB,
    TEXT_ATTR_FIXED_PITCH = 0xE9,
};

#define DIALOG_LINE_HEIGHT 16

// First glyph of each font page in g_FontWidths.
#define FONT_PAGE1_GLYPHS 231
#define FONT_PAGE2_GLYPHS 441
#define FONT_PAGE3_GLYPHS 672
#define FONT_PAGE4_GLYPHS 882
#define FONT_PAGE5_GLYPHS 1092

#define FONT_GLYPH_SIZE 12
#define FONT_GLYPHS_PER_ROW 21
#define FONT_PAGE_V 132 // lower half of a texture page: font pages 1, 3, 4 and 5 start here
#define FONT_TPAGE_X 896
#define FONT_TPAGE2_DX (-64)                        // pages 4 and 5 live in the texture page to the left
#define FONT_CLUT_Y 496                             // 8 text colours, one per row
#define FONT_TPAGE(x) ((((x) & 0x3FF) >> 6) | 0x30) // 4bpp, additive, y 256
#define LEVEL_BAR_WIDTH 61
#define TEXT_BACK_REF 0xF9 // copies earlier bytes: 2 bits of length, 6 bits of distance
#define ACCESSORY_NONE 0xFF

// g_FontWidths packs the blank columns before a glyph and its advance.
#define FONT_LEFT(w) ((w) >> 5)
#define FONT_ADVANCE(w) ((w) & 0x1F)

// Window frame, cursor, digit and portrait texture page and its CLUTs.
#define MENU_TPAGE_X 960
#define MENU_TPAGE_Y 256
#define MENU_CLUT_X 256
#define MENU_CLUT_Y 480

// Colours of the menu fonts (rows of the font CLUT).
typedef enum {
    TEXT_GREY = 0,
    TEXT_BLUE = 1,
    TEXT_RED = 2,
    TEXT_PURPLE = 3,
    TEXT_GREEN = 4,
    TEXT_CYAN = 5,
    TEXT_YELLOW = 6,
    TEXT_WHITE = 7,
} MenuTextColor;

// Portrait of a party member in the menu texture page
#define PARTY_PORTRAIT_V(slot) ((slot) * 48 + 56)
#define PARTY_PORTRAIT_CLUT(slot) ((slot) + 13)

u8* g_MenuTutorial; // tutorial script of the map that the menu runs

// menuwin.c
void SysMenuDrawColoredRect(RECT* rect, u8 r, u8 g, u8 b);
void SysMenuDrawDialogTimer(s32 x, s32 y, s32 seconds);
s32 SystemMenuDrawDialog(WindowData* windows, s32 count, OT_TYPE* ot, s32 buffer);

// menudraw.c
void SysMenuSaveOtag(void);
void SysMenuRestoreOtag(void);
s32 SysMenuDrawSingleLetter(s32 x, s32 y, s32 color, s32 character);

void SysMenuSetWindowRect(MenuRect* rect, s32 x, s32 y, s32 w, s32 h);
void SysMenuDrawWindow(MenuRect* window);
void SysMenuDrawHpMpBar(MenuHpMpBar* bar);
void SysMenuDrawScrollbar(MenuScrollbar* bar);
s32 SysMenuAddMateria(s32 materia);
void SysMenuLoadParty(void);
void SysMenuCopyWindowRect(MenuRect* rect, MenuRect* src);
void SysMenuDrawAvatar(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tw, s32 th, s32 clut, s32 semiTrans);
// Portrait of a party member. A macro: as a static inline it gives other code in the target list of the magic menu.
#define SysMenuDrawPartyPortrait(x, y, partySlot)                                                                      \
    SysMenuDrawAvatar(x, y, 48, 48, 0, PARTY_PORTRAIT_V(partySlot), 48, 48, PARTY_PORTRAIT_CLUT(partySlot), 0)
void SysMenuDrawAvatar2(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tw, s32 th, s32 clut, s32 semiTrans);
void SysMenuDrawCursor(s32 x, s32 y);
void SysMenuDrawHorizontalLine(s32 x0, s32 x1, s32 y, s32 color); // horizontal line, colour as 0xRRGGBB
void SysMenuDrawScrollbarSlider(RECT* rect);
void SysMenuDrawScrollbarTrack(RECT* rect);
void SysMenuLoadCharacterClutFromRam(u32* image);
void SysMenuMoveWindowRect(MenuRect* rect, s32 dx, s32 dy);
void SysMenuRestoreWindowColor(void);
void SysMenuSetDrawenv(DRAWENV* src, RECT* rect);
void SysMenuSetMaxStringLength(s32 length);
void SysMenuStoreCharacterClutToRam(u32* image);
void SysMenuStoreWindowColor(void);

// State of the list of menus in the corner, for SysMenuSetMenuListAnimation.
typedef enum {
    MENU_LIST_CLOSED, // only the name of the open menu
    MENU_LIST_OPEN,
    MENU_LIST_CLOSING,
    MENU_LIST_FADE_IN_MENU,
    MENU_LIST_SWITCHING, // from one menu to another
    MENU_LIST_LEAVING_MENU,
    MENU_LIST_OPENING,
} MenuListState;

// Index into g_MenuFiles. Ids 1 to 10 follow the order of the main menu entries.
typedef enum {
    YAMA_NONE,
    YAMA_ITEMMENU,
    YAMA_MGICMENU,
    YAMA_EQIPMENU_MATERIA,
    YAMA_EQIPMENU_EQUIP,
    YAMA_STATMENU,
    YAMA_CHNGMENU,
    YAMA_LIMTMENU,
    YAMA_CNFGMENU,
    YAMA_FORMMENU,
    YAMA_SAVEMENU,
    YAMA_PATYMENU,
    YAMA_BGINMENU,
    YAMA_NAMEMENU,
    YAMA_FORMMENU_EVENT,
    YAMA_SHOPMENU,
    YAMA_SAVEMENU_TITLE,
} YamadaOvl;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
} LimitGaugeColor;

#define LIMIT_GAUGE_FULL 0xFF // SavePartyMember.limit_charge

// Colours of the limit gauge: a full one goes through all of them. Main, battle and the menus each keep a copy.
#define LIMIT_GAUGE_COLORS                                                                                             \
    {0, 0, 128}, {128, 0, 128}, {128, 0, 0}, {128, 64, 0}, {128, 128, 0}, {64, 128, 0}, {0, 128, 0}, {0, 128, 128}

enum {
    LIMIT_COLOR_SADNESS = 0,
    LIMIT_COLOR_FURY = 2,
};

// Place of each materia, by its ID, when they are put in order. Main and the item menu each keep a copy.
#define MATERIA_RANKS                                                                                                  \
    29, 30, 33, 34, 35, 69, 43, 36, 32, 38, 39, 40, 84, 42, 70, 71, 28, 4, 63, 85, 86, 65, 9, 31, 83, 78, 48, 50, 51,  \
    54, 56, 57, 59, 60, 61, 80, 15, 16, 5, 53, 62, 45, 58, 79, 72, 1, 2, 3, 89, 10, 11, 18, 12, 13, 14, 19, 20, 21,    \
    22, 23, 17, 26, 24, 8, 55, 25, 6, 7, 27, 64, 75, 76, 77, 88, 37, 41, 44, 46, 47, 49, 52, 66, 67, 68, 73, 74, 81,   \
    82, 87, 90, 91, 0

// Texture page of the menu font and icons with a blending mode
#define MENU_TPAGE(abr) (0x1F | ((abr) << 5))

// SysMenuGetMateriaColor
enum {
    MATERIA_COLOR_MAGIC = 4,
    MATERIA_COLOR_SUPPORT = 5,
    MATERIA_COLOR_COMMAND = 8,
    MATERIA_COLOR_INDEPENDENT = 9,
    MATERIA_COLOR_SUMMON = 10,
};

#define MATERIA_EMPTY (-1)
#define MATERIA_ID(materia) ((materia) & 0xFF)
#define MATERIA_AP(materia) ((u32)(materia) >> 8)
#define MATERIA_AP_MASK 0xFFFFFFU
#define MATERIA_AP_MASTER MATERIA_AP_MASK // all 24 AP bits set
#define MATERIA_NONE 0xFF
#define MAGIC_NONE 0xFF
#define SPELL_COUNT_INFINITE 0xFF // MagicRecord.allAttacksLeft only. Quadra decrements even at 0xFF.

// AP multiplier of a weapon or armor. Its linked slots work even at zero growth.
enum { AP_GROWTH_NONE, AP_GROWTH_NORMAL, AP_GROWTH_DOUBLE, AP_GROWTH_TRIPLE };

// Materia slot types of WeaponRecord and ArmorRecord. A linked pair is a left
// slot followed by a right one.
typedef enum {
    SLOT_NONE = 0,
    SLOT_LINK_LEFT = 2,
    SLOT_LINK_RIGHT = 3,
    SLOT_GROWTH = 5, // this and above: slots that let materia grow
    SLOT_GROWTH_LINK_LEFT = 6,
    SLOT_GROWTH_LINK_RIGHT = 7,
} MateriaSlotType;

// g_MateriaInfoType: how the menu shows a materia, see SysParseMateriaEquip
typedef enum {
    MATERIA_INFO_MAGIC = 1,
    MATERIA_INFO_SUMMON,
    MATERIA_INFO_COMMAND,
    MATERIA_INFO_STAT_PLUS,
    MATERIA_INFO_MASTER_COMMAND,
    MATERIA_INFO_MASTER_MAGIC,
    MATERIA_INFO_MASTER_SUMMON,
    MATERIA_INFO_ENEMY_SKILL,
    MATERIA_INFO_GIL_ENCOUNTER,
    MATERIA_INFO_PRE_EMPTIVE,
    MATERIA_INFO_MEGA_ALL,
    MATERIA_INFO_VALUE = 13,
    MATERIA_INFO_W_COMMAND,
    MATERIA_INFO_SUPPORT_COUNT,
    MATERIA_INFO_SUPPORT,
    MATERIA_INFO_HP_MP_SWAP,
    MATERIA_INFO_ABILITY,
    MATERIA_INFO_ATTACK_COMMAND,
} MateriaInfoType;

// What the title screen returns.
typedef enum {
    TITLE_RESULT_CONTINUE = 0,
    TITLE_RESULT_NEW_GAME = 1,
} TitleResult;

// First weapon that is not the character's any more.
typedef enum {
    WEAPON_INDEX_CLOUD_MAX = 0x10,
    WEAPON_INDEX_TIFA_MAX = 0x20,
    WEAPON_INDEX_BARRET_MAX = 0x30,
    WEAPON_INDEX_RED_XIII_MAX = 0x3E,
    WEAPON_INDEX_AERIS_MAX = 0x49,
    WEAPON_INDEX_CID_MAX = 0x57,
    WEAPON_INDEX_YUFFIE_MAX = 0x65,
    WEAPON_INDEX_CAIT_SITH_MAX = 0x72
} WeaponIndex;

// Icons of the item types, two in a row of the menu texture.
typedef enum {
    ITEM_ICON_ITEM = 0,
    ITEM_ICON_SWORD = 1,
    ITEM_ICON_GUN_ARM = 2,
    ITEM_ICON_GLOVE = 3,
    ITEM_ICON_STAFF = 4,
    ITEM_ICON_CLIP = 5,
    ITEM_ICON_SHURIKEN = 6,
    ITEM_ICON_MEGAPHONE = 7,
    ITEM_ICON_GUN = 8,
    ITEM_ICON_SPEAR = 9,
    ITEM_ICON_ARMOR = 0xA,
    ITEM_ICON_ACCESSORY = 0xB
} ItemIcon;

#define ITEM_ICON_BASE_U 96
#define ITEM_ICON_BASE_V 112
#define ITEM_ICON_SIZE 16
#define ITEM_ICON_CLUT 1

// Letters of the 8x8 font.
#define FONT_PLUS 0xB3
#define FONT_PERCENT 0xD3
#define FONT_COLON 0xD5
#define FONT_ARROW 0xDA
#define FONT_MINUS 0xE1

#endif
