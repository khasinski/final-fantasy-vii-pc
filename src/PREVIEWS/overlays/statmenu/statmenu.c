//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

#define NUM_BASE_STATS 6
#define NUM_ELEMENTS 9 // shown by the menu
#define NUM_STATUSES 27
#define STATUS_UNUSED 19 // STATUS_DUAL, which has no name in the menu

#ifdef STAT_SEPARATE_PAGES
// Polygon buffers at the end of the overlay, behind its variables
#ifdef STAT_POLYS_FOR_IMMUNITIES
_Alignas(16) u8 g_StatStatusPolys[2][HOST_PACKETS(0x2000)];
#else
_Alignas(16) u8 g_StatStatusPolys[2][HOST_PACKETS(0x4000)];
#endif
#else
#ifndef STAT_DIGITS
#define STAT_VALUE_X 88
#define STAT_DIGITS 3
#endif
#define STAT_LABEL_Y 0
#define LIMIT_LEVEL_X 212
#define DrawStatLabel SysMenuDraw8widthFont
#endif
// 0: stats and equipment, 1: elements and statuses. With STAT_SEPARATE_PAGES 1: elements, 2: statuses
s32 g_StatPage = -1;
#ifdef STAT_SEPARATE_PAGES
#include "../../../retail/statmenu/labels.inc"
#else
u8 g_StatElementLabels[10][10] = {
    {0x1D, 0x4F, 0x5B, 0x6D, 0xFF} /* "ぞくせい" */, {0x63, 0x6D, 0x4B, 0xFF} /* "ついか" */,       {0x53, 0x69, 0x11, 0x4D, 0xFF} /* "こうげき" */, {0x09, 0x69, 0x0D, 0xA3, 0xFF} /* "ぼうぎょ" */, {0x41, 0x99, 0x11, 0x99, 0xFF} /* "はんげん" */,
    {0x81, 0x53, 0x69, 0xFF} /* "むこう" */,   {0x4D, 0xA1, 0x69, 0x57, 0xA1, 0x69, 0xFF} /* "きゅうしゅう" */, {0xFF} /* "" */,         {0xFF} /* "" */,         {0xFF} /* "" */,
};
u8 g_StatLabels[NUM_BASE_STATS][10] = {
    {0x61, 0x4B, 0x87, 0xFF} /* "ちから" */, {0x59, 0x01, 0x91, 0x55, 0xFF} /* "すばやさ" */, {0x5F, 0x6D, 0x89, 0xA3, 0x4F, 0xFF} /* "たいりょく" */, {0x7D, 0x89, 0xA3, 0x4F, 0xFF} /* "まりょく" */, {0x5B, 0x6D, 0x57, 0x99, 0xFF} /* "せいしん" */, {0x69, 0x99, 0xFF} /* "うん" */,
};
// 0-6: the stats in the order of DrawStats, 7-9: weapon, armor, accessory
u8 g_StatDerivedLabels[10][10] = {
    {0x53, 0x69, 0x11, 0x4D, 0x89, 0xA3, 0x4F, 0xFF} /* "こうげきりょく" */, {0x83, 0x6D, 0x61, 0xA1, 0x69, 0x89, 0x63, 0xFF} /* "めいちゅうりつ" */,   {0x09, 0x69, 0x0D, 0xA3, 0x89, 0xA3, 0x4F, 0xFF} /* "ぼうぎょりょく" */, {0x4B, 0x6D, 0x43, 0x89, 0x63, 0xFF} /* "かいひりつ" */, {0x7D, 0x49, 0x69, 0x53, 0x69, 0x11, 0x4D, 0xFF} /* "まほうこうげき" */,
    {0x7D, 0x49, 0x69, 0x09, 0x69, 0x0D, 0xA3, 0xFF} /* "まほうぼうぎょ" */, {0x7D, 0x49, 0x69, 0x4B, 0x6D, 0x43, 0x89, 0x63, 0xFF} /* "まほうかいひりつ" */, {0x05, 0x3F, 0x4D, 0xD5, 0xFF} /* "ぶ　き：" */,       {0x09, 0x69, 0x0F, 0xD5, 0xFF} /* "ぼうぐ：" */,   {0x6A, 0x4E, 0x5A, 0x54, 0x88, 0xD5, 0xFF} /* "アクセサリ：" */,
};
u8 g_StatLimitLevelLabels[9][10] = {
    {0x88, 0x7E, 0x9C, 0x66, 0x8C, 0x06, 0x8A, 0xFF} /* "リミットレベル" */, {255}, {255}, {255}, {255}, {255}, {255}, {255}, {255},
};
#endif
MenuRect g_StatWindow[1] = {
    {0, 5, 364, 219},
};
s16 g_CommandWindowWidths[4] = {60, 104, 152, 192}; // for 1 to 4 command columns
MenuRect g_CommandWindow[8] = {
    {0, 0, 0, 56},
    {0, 0, 251, 56},
    {0, 0, 69, 56},
};
LimitGaugeColor g_LimitGaugeColors[8] = {LIMIT_GAUGE_COLORS};
MenuTable g_StatMenuTables[3]; // set up but never used
s32 g_StatPartySlot;           // party slot on display

#include "../menu_sound.inc"

void STATMENU_Init(void) {
    s32 unused[2]; // unused, but the original has room for it on the stack

    SysMenuSetCursorMovement(&g_StatMenuTables[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_StatMenuTables[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    g_StatPage = 0;
    g_StatPartySlot = g_MenuPartySlot;
}

static void DrawCharacterHeader(void) {
    RECT rect;

    SysMenuDrawPartyStatus(62, 14, g_StatPartySlot);
    SysMenuDrawPartyPortrait(10, 9, g_StatPartySlot);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
}

// The status names as single letters, 13 to a line, the ones that apply lit up.
// Row 0 is what the character's attack inflicts, row 1 what the character is immune to.
static void DrawStatusRow(s32 x, s32 y, s32 row) {
    s32 i;
    s32 active;
    u8* letters; // two bytes each, elements first, then statuses
    s32 letterX;
    s32 letterY;
    s32 unused[4]; // unused, but the original has room for it on the stack

    for (i = 0; i < NUM_STATUSES; i++) {
        if (i == STATUS_UNUSED) {
            continue;
        }
        letters = SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ELEMENTS, KERNEL_NAME);
        switch (row) {
        case 0:
            active = g_ActiveCharacters[g_StatPartySlot].physicalAttackStatuses & (1 << i);
            break;
        case 1:
            active = g_ActiveCharacters[g_StatPartySlot].immuneStatuses & (1 << i);
            break;
        }
        if (i != NUM_STATUSES - 1) {
            letterX = x + ((i % 13) * 14 + 106);
            if (i > STATUS_UNUSED) {
                letterX -= 14;
            }
            letterY = y + row * 32;
            if (i / 13) {
                letterY += 16;
            }
            SysMenuDrawSingleLetter(letterX, letterY, active ? TEXT_WHITE : TEXT_GREY,
                                    (letters[(NUM_ELEMENTS + i) * 2 + 1] << 8) | letters[(NUM_ELEMENTS + i) * 2]);
        } else {
            SysMenuDrawSingleLetter(x + 274, y + row * 32 + 16, active ? TEXT_WHITE : TEXT_GREY,
                                    (letters[(NUM_ELEMENTS + NUM_STATUSES - 1) * 2 + 1] << 8) |
                                        letters[(NUM_ELEMENTS + NUM_STATUSES - 1) * 2]);
        }
    }
}

// Same for the elements: 0 attack, 1 halved, 2 nullified, 3 absorbed.
static void DrawElementRow(s32 x, s32 y, s32 row) {
    s32 i;
    s32 active;
    u8* letters;
    s32 unused[4]; // unused, but the original has room for it on the stack

    for (i = 0; i < NUM_ELEMENTS; i++) {
        letters = SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ELEMENTS, KERNEL_NAME);
        switch (row) {
        case 0:
            active = g_ActiveCharacters[g_StatPartySlot].physicalAttackElements & (1 << i);
            break;
        case 1:
            active = g_ActiveCharacters[g_StatPartySlot].halvedElements & (1 << i);
            break;
        case 2:
            active = g_ActiveCharacters[g_StatPartySlot].nullifiedElements & (1 << i);
            break;
        case 3:
            active = g_ActiveCharacters[g_StatPartySlot].absorbedElements & (1 << i);
            break;
        }
        SysMenuDrawSingleLetter(x + 106 + i * 14, y + row * 16, active ? TEXT_WHITE : TEXT_GREY,
                                (letters[i * 2 + 1] << 8) | letters[i * 2]);
    }
}

#ifdef STAT_SEPARATE_PAGES
#include "../../../retail/statmenu/element_page.inc"
#else
static void DrawElementPage(s32 x, s32 y) {
    s32 unused[2]; // unused, but the original has room for it on the stack
    RECT rect;

    DrawElementRow(x, y, 0);
    DrawElementRow(x, y, 1);
    DrawElementRow(x, y, 2);
    DrawElementRow(x, y, 3);
    DrawStatusRow(x, y + 68, 0);
    DrawStatusRow(x, y + 68, 1);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X), &rect);
    SysMenuDraw8widthFont(x, y + 4, g_StatElementLabels[0], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 4, g_StatElementLabels[2], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 20, g_StatElementLabels[4], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 36, g_StatElementLabels[5], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 52, g_StatElementLabels[6], TEXT_CYAN);
    SysMenuDraw8widthFont(x, y + 72, g_StatElementLabels[1], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 72, g_StatElementLabels[2], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 48, y + 104, g_StatElementLabels[3], TEXT_CYAN);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
}
#endif

#include "../materia_slots.inc"

static void DrawEquipment(s32 x, s32 y) {
    SavePartyMember* chr;
    SavePartyMember* party = Savemap.party;

    chr = &party[g_BattleCharIdToCharId[Savemap.partyID[g_StatPartySlot]]];
    SysMenuDrawString(x + 56, y, SysGetItemName(chr->weapon + INV_TYPE_WEAPON_START), TEXT_WHITE);
    SysMenuDrawString(x + 56, y + 32, SysGetItemName(chr->armor + INV_TYPE_ARMOR_START), TEXT_WHITE);
    if (chr->accessory != ACCESSORY_NONE) {
        SysMenuDrawString(x + 56, y + 64, SysGetItemName(chr->accessory + INV_TYPE_ACCESSORY_START), TEXT_WHITE);
    }
#ifdef STAT_SEPARATE_PAGES
    SysMenuDrawString(x + 16, y, g_StatDerivedLabels[7], TEXT_CYAN);
    SysMenuDrawString(x + 16, y + 32, g_StatDerivedLabels[8], TEXT_CYAN);
    SysMenuDrawString(x + 16, y + 64, g_StatDerivedLabels[9], TEXT_CYAN);
#else
    SysMenuDraw8widthFont(x + 16, y + 3, g_StatDerivedLabels[7], TEXT_CYAN);
    SysMenuDraw8widthFont(x + 16, y + 35, g_StatDerivedLabels[8], TEXT_CYAN);
    SysMenuDraw8widthFont(x, y + 67, g_StatDerivedLabels[9], TEXT_CYAN);
#endif
    DrawMateriaSlots(x + 48, y + 16, g_WeaponTable[chr->weapon].materiaSlot, (Materia*)chr->materia_weapon);
    DrawMateriaSlots(x + 48, y + 48, g_ArmorTable[chr->armor].materiaSlot, (Materia*)chr->materia_armor);
}

static void DrawStats(s32 x, s32 y) {
    RECT rect;
    s32 i;
    s32 chr;
    s32 attack, attackPercent, defense, defensePercent, magicAttack, magicDefense, magicDefensePercent;

    chr = Savemap.partyID[g_StatPartySlot];
    for (i = 0; i < NUM_BASE_STATS; i++) {
        DrawStatLabel(x, y + i * 12 + STAT_LABEL_Y, g_StatLabels[i], TEXT_CYAN);
    }
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y, g_ActiveCharacters[g_StatPartySlot].strength,
                                          STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 12, g_ActiveCharacters[g_StatPartySlot].dexterity,
                                          STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 24, g_ActiveCharacters[g_StatPartySlot].vitality,
                                          STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 36, g_ActiveCharacters[g_StatPartySlot].magic,
                                          STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 48, g_ActiveCharacters[g_StatPartySlot].spirit,
                                          STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 60, g_ActiveCharacters[g_StatPartySlot].luck,
                                          STAT_DIGITS, TEXT_WHITE);
#ifdef STAT_SEPARATE_PAGES
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
#endif
    y += 77;
    for (i = 0; i < 7; i++) {
        DrawStatLabel(x, y + i * 12 + STAT_LABEL_Y, g_StatDerivedLabels[i], TEXT_CYAN);
    }
    attack = g_ActiveCharacters[g_StatPartySlot].physAttack;
    attackPercent = g_WeaponTable[Savemap.party[g_BattleCharIdToCharId[chr]].weapon].attackPercent;
    defense = g_ActiveCharacters[g_StatPartySlot].physDefence;
    defensePercent = (g_ActiveCharacters[g_StatPartySlot].dexterity >> 2) +
                     g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[chr]].armor].defensePercent;
    magicAttack = g_ActiveCharacters[g_StatPartySlot].magAttack;
    magicDefense = g_ActiveCharacters[g_StatPartySlot].magDefence;
    magicDefensePercent = g_ArmorTable[Savemap.party[g_BattleCharIdToCharId[chr]].armor].magicDefensePercent;
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y, attack, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 12, attackPercent, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 24, defense, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 36, defensePercent, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 48, magicAttack, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 60, magicDefense, STAT_DIGITS, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(x + STAT_VALUE_X, y + 72, magicDefensePercent, STAT_DIGITS, TEXT_WHITE);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
}

// Experience and limit gauges. The limit gauge shows Sadness and Fury in their colour and
// runs through all of them when full.
static void DrawLimitAndExp(s32 frame) {
    RECT rect;
    s32 id;
    s32 r, g, b;
    s32 k;

    id = g_BattleCharIdToCharId[Savemap.partyID[g_StatPartySlot]];
    k = id; // GCC only matches with a copy for the gauge
    if (Savemap.party[id].limit_charge == LIMIT_GAUGE_FULL) {
        r = g_LimitGaugeColors[(frame >> 1) & 7].r;
        g = g_LimitGaugeColors[(frame >> 1) & 7].g;
        b = g_LimitGaugeColors[(frame >> 1) & 7].b;
    } else if (Savemap.party[id].status_flags & STATUS_SADNESS) {
        r = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].r;
        g = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].g;
        b = g_LimitGaugeColors[LIMIT_COLOR_SADNESS].b;
    } else if (Savemap.party[id].status_flags & STATUS_FURY) {
        r = g_LimitGaugeColors[LIMIT_COLOR_FURY].r;
        g = g_LimitGaugeColors[LIMIT_COLOR_FURY].g;
        b = g_LimitGaugeColors[LIMIT_COLOR_FURY].b;
    } else {
        r = 128;
        g = 32;
        b = 80;
    }
    SysMenuDrawProgressBar(253, 51, Savemap.party[k].limit_charge * LEVEL_BAR_WIDTH / 256, 6, r, g, b);
    SysMenuDrawString(148, 11, SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_EXP, KERNEL_NAME), TEXT_WHITE);
#ifdef STAT_SEPARATE_PAGES
    SysMenuDrawString(148, 36, SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_NEXT_LEVEL, KERNEL_NAME), TEXT_WHITE);
    SysMenuDrawString(148, 48, g_StatLimitLevelLabels[0], TEXT_WHITE);
#endif
    SysMenuDrawProgressBar(206, 27, Savemap.party[id].level_progress_bar, 6, 128, 32, 32);
    SysMenuDrawTexturedRect(205, 26, 0x88, 8, 64, 8, 7, 0);
    SysMenuDrawTexturedRect(266, 13, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawTexturedRect(306, 38, 0xF8, 8, 8, 8, 7, 0);
    SysMenuDrawDigitsWithoutLeadingZeroes(196, 13, Savemap.party[id].exp, 10, TEXT_WHITE);
    SysMenuDrawDigitsWithoutLeadingZeroes(236, 38, Savemap.party[id].exp_to_next_level, 10, TEXT_WHITE);
#ifndef STAT_SEPARATE_PAGES
    SysMenuDraw8widthFont(148, 38, SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_NEXT_LEVEL, KERNEL_NAME),
                          TEXT_WHITE);
    SysMenuDraw8widthFont(148, 50, g_StatLimitLevelLabels[0], TEXT_WHITE);
#endif
    SysMenuDrawDigitsWithoutLeadingZeroes(LIMIT_LEVEL_X, 50, Savemap.party[id].limit_level, 1, TEXT_WHITE);
    SysMenuDrawTexturedRect(252, 50, 0x88, 8, 64, 8, 7, 0);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), &rect);
}

// Battle command window, as wide as the command materia make it.
static void DrawCommands(s32 x, s32 y) {
    RECT rect;
    MenuRect win;
    ActiveCharacterData* chr;
    s32 columns;
    s32 i;
    s32 j;
    s32 indent;
    s32 offset;
    s32 columnX;
    s32 mask;
    s32 id;

    chr = &g_ActiveCharacters[g_StatPartySlot];
    columns = chr->commandColumns;
    for (i = 0; i < columns; i++) {
        offset = i * 44 + 6;
        j = 0;
        mask = -(i > 0); // GCC only matches with the mask: 8 pixels more from the second column on
        columnX = x + offset;
        for (; j < 4; j++) {
            id = chr->commandMenu[j + i * 4].id;
            if (id != CMD_NONE) {
                indent = columns < 2 ? 0 : mask & 8;
#ifdef STAT_SEPARATE_PAGES
                SysMenuDrawString(columnX + indent, y + j * 12 + 5, SysKernGetString(STRING_COMMAND, id, KERNEL_NAME),
                                  TEXT_WHITE);
#else
                SysMenuDraw8widthFont(columnX + indent, y + j * 12 + 7,
                                      SysKernGetString(STRING_COMMAND, id, KERNEL_NAME), TEXT_WHITE);
#endif
            }
        }
    }
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuSetWindowRect(&win, x, y, g_CommandWindowWidths[columns - 1], g_CommandWindow[0].h);
    SysMenuDrawWindow(&win);
}

// Circle turns the page, L1 and R1 go to the previous or next party member, Cross leaves.
void STATMENU_Main(s32 frame) {
    s32 unused[2]; // unused, but the original has room for it on the stack
    RECT rect;
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#if defined(STAT_SEPARATE_PAGES) && !defined(STAT_POLYS_FOR_IMMUNITIES)
    SysMenuSavePoly();
    SysMenuSetPoly(g_StatStatusPolys[g_MenuRenderBufferIndex]);
#endif
    DrawCharacterHeader();
    switch (g_StatPage) {
    case 0:
        DrawCommands(178, 69);
#ifdef STAT_SEPARATE_PAGES
        DrawEquipment(170, 141);
#else
        DrawEquipment(170, 139);
#endif
        DrawStats(36, 61);
        DrawLimitAndExp(frame);
        break;
    case 1:
#ifdef STAT_SEPARATE_PAGES
    case 2:
        DrawElementPage(38, 77);
#else
        DrawElementPage(38, 73);
#endif
        DrawLimitAndExp(frame);
        break;
    }
#if defined(STAT_SEPARATE_PAGES) && !defined(STAT_POLYS_FOR_IMMUNITIES)
    SysMenuRestorePoly();
#endif
    for (i = 0; i < LEN(g_StatWindow); i++) {
        SysMenuDrawWindow(&g_StatWindow[i]);
    }
    if (SysMenuGetMenuListState() != MENU_LIST_CLOSED) {
        return;
    }
    switch (g_StatPage) {
    case 0:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            g_StatPage = 1;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
        }
        break;
    case 1:
#ifdef STAT_SEPARATE_PAGES
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            g_StatPage = 2;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
        }
        break;
    case 2:
#endif
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            g_StatPage = 0;
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
        }
        break;
    }
    if (g_Pad0KeysRepeat & PAD_L1) {
        PlaySfx(SFX_MENU_CURSOR_MOVE);
        do {
            if (--g_StatPartySlot < 0) {
                g_StatPartySlot = NUM_PARTY - 1;
            }
        } while (Savemap.partyID[g_StatPartySlot] == CHAR_EMPTY);
    } else if (g_Pad0KeysRepeat & PAD_R1) {
        PlaySfx(SFX_MENU_CURSOR_MOVE);
        do {
            if (++g_StatPartySlot >= NUM_PARTY) {
                g_StatPartySlot = 0;
            }
        } while (Savemap.partyID[g_StatPartySlot] == CHAR_EMPTY);
    }
}

void STATMENU_Exit(void) {}
