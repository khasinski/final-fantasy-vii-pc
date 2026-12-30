#ifndef MENU_H
#define MENU_H

#include <game.h>
#include <savevars.h>
#include "main/sysmenu.h"

// Entries of STRING_BATTLE_MESSAGE that the menus use.
#define MENU_TEXT_EXP 9
#define MENU_TEXT_ENTER_NAME 10
#define MENU_TEXT_ELEMENTS 11
#define MENU_TEXT_SLOTS 0x28
#define MENU_TEXT_GROWTH 0x29
#define MENU_TEXT_NEXT_LEVEL 0x2C
#define MENU_TEXT_ALL 0x2D
#define MENU_TEXT_CONFIG_HELP 55 // the first row of the config menu

#define MENU_LOCK_SAVE 0x200 // g_MenuLockedMask: 1 << (YAMA_SAVEMENU - 1), Save can't be opened

typedef enum {
    MENU_FADE_DONE = -1,
    MENU_FADE_IN = 0,
    MENU_FADE_ACTIVE = 1,
    MENU_FADE_OUT = 2,
} MenuFadeState;

// Rows of a question
typedef enum {
    PROMPT_YES = 0,
    PROMPT_NO = 1,
} PromptOption;

#define FONT_BACKUP_WORDS 2880
#define AVATAR_CLUT_BACKUP_WORDS 2560 // the CLUTs of the nine portraits take 1152
#define CLUT_BACKUP_WORDS 384

// Entry of the whole list the cursor is on.
#define CURSOR_ROW(table) ((table).row + (table).rowOffset)
#define CURSOR_CELL(table) (CURSOR_ROW(table) * 2 + (table).column) // in a list of two columns

// Rows of the text table the materia and the shop menu have in common.
typedef enum {
    MATERIA_TEXT_WEAPON = 0,
    MATERIA_TEXT_ARMOR = 1,
    MATERIA_TEXT_ABILITIES = 2,
    MATERIA_TEXT_EQUIP_EFFECTS = 3,
    MATERIA_TEXT_CHECK = 4,
    MATERIA_TEXT_ARRANGE = 5,
    MATERIA_TEXT_AP = 7,
    MATERIA_TEXT_NEXT_LEVEL = 8,
    MATERIA_TEXT_MASTER = 9,
    MATERIA_TEXT_ARRANGE_MENU = 10, // three lines, four in the versions with the exchange screen
    MATERIA_TEXT_SPEED_UP = 15,
    MATERIA_TEXT_COVER_UP = 16,
    MATERIA_TEXT_MAGIC_UP = 17,
    MATERIA_TEXT_LUCK_UP = 18,
    MATERIA_TEXT_STATS = 20,   // the names of MateriaInfo.statBonus
    MATERIA_TEXT_EFFECTS = 25, // by materia id, 5 to 15
    MATERIA_TEXT_MAX_HP_UP = 28,
    MATERIA_TEXT_MAX_MP_UP = 29,
} MateriaText;

// Rows of g_EquipText and g_ShopEquipText. The first ones are the names of the EquipKind.
typedef enum {
    EQUIP_TEXT_STATS = 10,
    EQUIP_TEXT_SLOT_LABEL = 17,
    EQUIP_TEXT_GROWTH_LABEL = 18,
    EQUIP_TEXT_GROWTH = 19,
} EquipText;

// The materia that a master materia of each kind stands for
#define MASTER_MAGIC_MATERIA                                                                                           \
    MATERIA_FIRE, MATERIA_ICE, MATERIA_EARTH, MATERIA_LIGHTNING, MATERIA_RESTORE, MATERIA_HEAL, MATERIA_REVIVE,        \
    MATERIA_SEAL, MATERIA_MYSTIFY, MATERIA_TRANSFORM, MATERIA_EXIT, MATERIA_POISON, MATERIA_GRAVITY,                   \
    MATERIA_BARRIER, MATERIA_COMET, MATERIA_TIME, MATERIA_DESTRUCT, MATERIA_CONTAIN, MATERIA_FULL_CURE,                \
    MATERIA_SHIELD, MATERIA_ULTIMA
#define MASTER_SUMMON_MATERIA                                                                                          \
    MATERIA_CHOCO_MOG, MATERIA_SHIVA, MATERIA_IFRIT, MATERIA_RAMUH, MATERIA_TITAN, MATERIA_ODIN,                       \
    MATERIA_LEVIATHAN, MATERIA_BAHAMUT, MATERIA_KJATA, MATERIA_ALEXANDER, MATERIA_PHOENIX, MATERIA_NEO_BAHAMUT,        \
    MATERIA_HADES, MATERIA_TYPOON, MATERIA_BAHAMUT_ZERO, MATERIA_KNIGHTS_OF_ROUND
#define MASTER_COMMAND_MATERIA                                                                                         \
    MATERIA_STEAL, MATERIA_SENSE, MATERIA_THROW, MATERIA_MORPH, MATERIA_DEATHBLOW, MATERIA_MANIPULATE,                 \
    MATERIA_MIME
#define MASTER_BAHAMUT_MATERIA MATERIA_BAHAMUT, MATERIA_NEO_BAHAMUT // those that turn into Bahamut ZERO

extern s32 g_MateriaMenuOpen; // 1 while the materia menu is open; never read
extern s32 g_MenuPartySlot;   // party slot the next menu opens with
extern s32 g_PartyLimitsPending;
s16 g_MateriaMenuUnlocked;
extern u8 g_MateriaInfoMode;
extern u8 g_MateriaMenuVisible;
extern u16 g_MenuLockedMask; // locked entries of the main menu, by YamadaOvl - 1

// The drawing functions keep only the low 16 bits of a coordinate and the low 8 of a
// texture offset or colour; the menus hand them plain ints.
void SysMenuNop(void);
void SysMenuDrawCharStatus(s32 x, s32 y, s32 charId);     // name, level, HP and MP of a character
void SysMenuDrawPartyStatus(s32 x, s32 y, s32 partySlot); // the same of a party member
const char* SysGetMateriaName(s32 materiaId);             // materia name
const char* SysGetItemName(s32 itemId);                   // item name
void SysResetObtainedMateria(void);
void SystemMenuRemoveMpByPartyId(s32 partySlot, s32 amount); // take MP from a party member
u8* GetPartySlotWeaponMateriaSlots(s32 partySlot);
void MENU_OutlineRect(s32 x, s32 y, s32 w, s32 h, s32 brightness);
void SysMenuAddItem(s32 item);
void SysMenuClose(void);
void SysMenuDraw8widthFont(s32 x, s32 y, const char* str, s32 color);
void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, u32 value, s32 digits, s32 color);
void SysMenuDrawMenuList(s32 buffer);
void SysMenuDrawProgressBar(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 letter, s32 color);
void SysMenuDrawTexturedRect(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 clut, s32 semiTrans);
s32 SysMenuGetInventoryRestrictionMask(s32 itemId); // ItemRestrictionFlags
void SysMenuLoadAvatars(void);
void SysMenuLoadMenuFileById(s32 menuId);
void SysMenuRemoveItem(s32 item);
void SysMenuRequestAddWindow(const char* text, s32 color);
u16 SysMenuSearchItem(s32 itemId); // inventory entry, or INV_EMPTY
void SysParseMateriaEquip(u32 materia);
void SystemMenuAddPartyGold(u32 amount);
u32 SystemMenuRemovePartyGold(u32 amount);

#endif
