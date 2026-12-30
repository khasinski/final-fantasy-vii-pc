//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

#define LIST_ROWS 7 // shown at once
#define MAGIC_COLUMNS 3
#define MAGIC_ROWS 18  // of NUM_MAGICS the last two are empty
#define LIST_COLUMNS 2 // summons and enemy skills
#define SUMMON_ROWS (NUM_SUMMONS / LIST_COLUMNS)
#define ENEMY_SKILL_ROWS (NUM_ENEMY_SKILLS / LIST_COLUMNS)

typedef enum {
    MENU_TYPE,
    MENU_TARGET,
    MENU_MAGIC,
    MENU_SUMMON,
    MENU_ENEMY_SKILL,
    NUM_MAGIC_MENU_STATES,
} MagicMenuState;

// Spells that can be cast from the menu.
typedef enum {
    SPELL_CURE = 0,
    SPELL_CURE2 = 1,
    SPELL_CURE3 = 2,
    SPELL_LIFE = 7,
    SPELL_LIFE2 = 8,
    SPELL_FULL_CURE = 0x33,
} CurativeSpell;

typedef enum {
    WND_SUPPORT, // character and support materia effects
    WND_HELP,
    WND_LIST,
    WND_TYPES,
    WND_COST,
    WND_TYPE, // the type picked
    NUM_MAGIC_WINDOWS,
} MagicMenuWindow;

// MATERIA_FOUND_*: the entries of summons and enemy skills are shown once such a materia has been found
#define g_MagicTypesShown Savemap.memory_bank_1[BANK1_MAGIC_TYPES_SHOWN]

s32 g_MagicMenuState = -1;
#ifdef MENU_LOCALIZED
#include "../../../retail/mgicmenu/labels.inc"
#ifdef MAGIC_OWN_POLYS
_Alignas(16) u8 g_MagicPolys[2][HOST_PACKETS(0x2000)];
#endif
#else
#define DrawSupportLabel SysMenuDraw8widthFont
#define SUPPORT_HEADER_Y 12
#define SUPPORT_NAME_X 154
#define SUPPORT_NAME_Y 26
#define SUPPORT_COUNT_X 180
#define SUPPORT_TIMES_X 202
#define SUPPORT_TURBO_X 180
u8 g_MagicTypeLabels[3][20] = {
    {0x7D, 0x49, 0x69, 0xFF} /* "まほう" */,
    {0x57, 0xA3, 0x69, 0x4B, 0x99, 0xFF} /* "しょうかん" */,
    {0x65, 0x4D, 0x7B, 0x97, 0x15, 0xFF} /* "てきのわざ" */,
};
// The heading, All, Quadra Magic, the five low bits of MagicRecord.materiaEffectFlags, MP Turbo, "none"
u8 g_MagicSupportLabels[10][20] = {
    {0x63, 0x6D, 0x4B, 0x6A, 0x02, 0x88, 0x64, 0xA6, 0xFF} /* "ついかアビリティ" */, {0x1B, 0x99, 0x5F, 0x6D, 0xFF} /* "ぜんたい" */, {0x7F, 0x1F, 0x8D, 0xFF} /* "みだれ" */,         {0xC0, 0xC3, 0x4D, 0xA1, 0x69, 0x57, 0xA1, 0x69, 0xFF} /* "ＭＰきゅうしゅう" */,
    {0xBB, 0xC3, 0x4D, 0xA1, 0x69, 0x57, 0xA1, 0x69, 0xFF} /* "ＨＰきゅうしゅう" */, {0xFF} /* "" */,         {0x63, 0x6D, 0x25, 0x75, 0x77, 0x59, 0x81, 0xFF} /* "ついでにぬすむ" */, {0x63, 0x6D, 0x4B, 0x0D, 0x89, 0xFF} /* "ついかぎり" */,
    {0xC0, 0xC3, 0x5E, 0xD0, 0x08, 0xFF} /* "ＭＰターボ" */,       {0x73, 0x57, 0xFF} /* "なし" */,
};
u8 g_MagicNotEnoughMp[20] = {0xC0, 0xC3, 0x0B, 0x5F, 0x89, 0x7D, 0x5B, 0x99, 0x3E, 0xFF} /* "ＭＰがたりません。" */;
#endif
MenuRect g_MagicWindows[NUM_MAGIC_WINDOWS] = {
    {0, 5, 364, 76}, {0, 81, 364, 24}, {0, 101, 364, 123}, {278, 25, 86, 56}, {295, 25, 69, 56}, {278, 5, 86, 24},
};
MenuTable g_MagicMenuTables[6]; // by MagicMenuState, the last one is not used
s32 g_MagicPartySlot;           // who casts
s32 g_MagicTargetAll;           // the spell goes to the whole party
MenuScrollbar g_MagicScrollbar;

#include "../menu_sound.inc"

void MGICMENU_Init(void) {
    s32 i;
    s32 j;
    MagicRecord* magic;

    SysMenuSetCursorMovement(&g_MagicMenuTables[MENU_TYPE], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE, WRAP_SAME,
                             SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MagicMenuTables[MENU_TARGET], 0, 0, 1, NUM_PARTY, 0, 0, 1, NUM_PARTY, 0, 0, WRAP_NONE,
                             WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MagicMenuTables[MENU_MAGIC], 0, 0, MAGIC_COLUMNS, LIST_ROWS, 0, 0, MAGIC_COLUMNS,
                             MAGIC_ROWS, 0, 0, WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MagicMenuTables[MENU_SUMMON], 0, 0, LIST_COLUMNS, LIST_ROWS, 0, 0, LIST_COLUMNS,
                             SUMMON_ROWS, 0, 0, WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MagicMenuTables[MENU_ENEMY_SKILL], 0, 0, LIST_COLUMNS, LIST_ROWS, 0, 0, LIST_COLUMNS,
                             ENEMY_SKILL_ROWS, 0, 0, WRAP_NEXT, WRAP_NONE, SCROLL_NONE);
    g_MagicMenuState = MENU_TYPE;
    g_MagicPartySlot = g_MenuPartySlot;
    // Takes All away from the spells that can't switch between one and several targets, like the materia menu
    // (MateriaClearSingleTargetAll)
    for (j = 0; j < NUM_PARTY; j++) {
        magic = g_ActiveCharacters[j].enabledMagic;
        for (i = 0; i < NUM_MAGICS; i++) {
            if (magic[i].id != MAGIC_NONE && magic[i].allAttacksLeft &&
                (magic[i].targetFlags & (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) !=
                    (TARGET_MULTIPLE_DEFAULT | TARGET_TOGGLE_MULTIPLE)) {
                magic[i].allAttacksLeft = 0;
            }
        }
    }
}

static s32 IsHpFull(s32 partySlot) { return g_ActiveCharacters[partySlot].maxHp == g_ActiveCharacters[partySlot].hp; }

static s32 IsMpFull(s32 partySlot) { return g_ActiveCharacters[partySlot].maxMp == g_ActiveCharacters[partySlot].mp; }

static void DrawCharacterHeader(void) {
    RECT rect;

    SysMenuDrawPartyStatus(62, 28, g_MagicPartySlot);
    SysMenuDrawPartyPortrait(10, 23, g_MagicPartySlot);
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
}

// Keeps the compiler from regrouping a sum.
static inline s32 Add(s32 a, s32 b) { return a + b; }

// Nothing sets the result; as a void function it compiles to other code.
s32 MGICMENU_Main(s32 frame) {
    MenuRect win;
    RECT rect;
    s32 i, j, n, idx, color, rows, y, width, ok, value;
    MagicRecord* magic;
    u8* s;

    if (g_MagicMenuState != MENU_TYPE) {
        SysMenuDrawString(g_MagicWindows[WND_TYPE].x + 16, g_MagicWindows[WND_TYPE].y + 6,
                          g_MagicTypeLabels[g_MagicMenuTables[MENU_TYPE].row], TEXT_WHITE);
        SysMenuDrawWindow(&g_MagicWindows[WND_TYPE]);
    }
    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    switch (g_MagicMenuState) {
    case MENU_TYPE:
        SysMenuDrawCursor(g_MagicWindows[WND_TYPES].x - 10,
                          g_MagicWindows[WND_TYPES].y + g_MagicMenuTables[MENU_TYPE].row * 16 + 9);
        SysMenuDrawString(g_MagicWindows[WND_TYPES].x + 16, g_MagicWindows[WND_TYPES].y + 6, g_MagicTypeLabels[0],
                          TEXT_WHITE);
        if (g_MagicTypesShown & MATERIA_FOUND_SUMMON) {
            SysMenuDrawString(g_MagicWindows[WND_TYPES].x + 16, g_MagicWindows[WND_TYPES].y + 22, g_MagicTypeLabels[1],
                              TEXT_WHITE);
        }
        if (g_MagicTypesShown & MATERIA_FOUND_ENEMY_SKILL) {
            SysMenuDrawString(g_MagicWindows[WND_TYPES].x + 16, g_MagicWindows[WND_TYPES].y + 38, g_MagicTypeLabels[2],
                              TEXT_WHITE);
        }
        SysMenuDrawWindow(&g_MagicWindows[WND_TYPES]);
        break;
    case MENU_TARGET:
    case MENU_MAGIC:
        magic = g_ActiveCharacters[g_MagicPartySlot].enabledMagic;
        idx = g_MagicMenuTables[MENU_MAGIC].column + g_MagicMenuTables[MENU_MAGIC].row * MAGIC_COLUMNS +
              g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS;
        if (g_MagicMenuState == MENU_TARGET) {
            y = 50;
            value = 100;
            if (g_MagicTargetAll != 0) {
                SysMenuDrawCursor(value, frame % NUM_PARTY * 56 + y + 28);
            } else {
                SysMenuDrawCursor(value, g_MagicMenuTables[MENU_TARGET].row * 56 + y + 28);
            }
            for (i = 0; i < NUM_PARTY; i++) {
                if (Savemap.partyID[i] != CHAR_EMPTY) {
                    SysMenuDrawPartyStatus(value + 80, y + 10 + i * 56, i);
                    SysMenuDrawPartyPortrait(value + 22, y + 5 + i * 56, i);
                    setRECT(&rect, 0, 0, 256, 256);
                    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
                }
            }
            width = SysGetSingleStringWidth(SysKernGetString(STRING_MAGIC, magic[idx].id, KERNEL_NAME));
            s = SysKernGetString(STRING_MAGIC, magic[idx].id, KERNEL_NAME);
            SysMenuDrawString(value + 136 - width / 2, y - 14, s, TEXT_WHITE);
            SysMenuSetWindowRect(&win, value + 91, y - 20, 91, 24);
            SysMenuDrawWindow(&win);
            SysMenuSetWindowRect(&win, value, y, 170, 171);
            SysMenuDrawWindow(&win);
            if (frame & 2) {
                SysMenuDrawCursor(g_MagicWindows[WND_LIST].x + 20 + g_MagicMenuTables[MENU_MAGIC].column * 104,
                                  g_MagicWindows[WND_LIST].y + g_MagicMenuTables[MENU_MAGIC].row * 16 + 11);
            }
        } else {
            SysMenuDrawCursor(g_MagicWindows[WND_LIST].x + 20 + g_MagicMenuTables[MENU_MAGIC].column * 104,
                              g_MagicWindows[WND_LIST].y + g_MagicMenuTables[MENU_MAGIC].row * 16 + 11);
        }
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MagicWindows[WND_HELP].y + 6,
                              SysKernGetString(STRING_MAGIC, magic[idx].id, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
#ifdef MAGIC_OWN_POLYS
        n = 0;
        SysMenuSavePoly();
        SysMenuSetPoly(g_MagicPolys[g_MenuRenderBufferIndex]);
#endif
        DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 142, g_MagicWindows[WND_SUPPORT].y + SUPPORT_HEADER_Y,
                         g_MagicSupportLabels[0], TEXT_CYAN);
        if (magic[idx].id != MAGIC_NONE) {
#ifndef MAGIC_OWN_POLYS
            n = 0;
#endif
            for (i = 0; i < 8; i++) {
                switch (i) {
                case 0:
                    color = magic[idx].allAttacksLeft != 0 ? TEXT_WHITE : TEXT_GREY;
                    break;
                case 1:
                    color = magic[idx].quadraAttacksLeft != 0 ? TEXT_WHITE : TEXT_GREY;
                    break;
                default:
                    if (i == 7) {
                        color = magic[idx].materiaEffectFlags >> 5 != 0 ? TEXT_WHITE : TEXT_GREY;
                    } else {
                        color = (magic[idx].materiaEffectFlags >> (i - 2)) & 1 ? TEXT_WHITE : TEXT_GREY;
                    }
                    break;
                }
                if (color != TEXT_GREY) {
                    DrawSupportLabel(Add(g_MagicWindows[WND_SUPPORT].x, n / 4 * 72 + SUPPORT_NAME_X),
                                     Add(g_MagicWindows[WND_SUPPORT].y, (n & 3) * 12 + SUPPORT_NAME_Y),
                                     g_MagicSupportLabels[i + 1], TEXT_WHITE);
                    if (i == 0) {
                        SysMenuDrawDigitsWithoutLeadingZeroes(
                            Add(g_MagicWindows[WND_SUPPORT].x, n / 4 * 72 + SUPPORT_COUNT_X),
                            g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12, magic[idx].allAttacksLeft, 3,
                            TEXT_WHITE);
                        SysMenuDrawTexturedRect(g_MagicWindows[WND_SUPPORT].x + Add(n / 4 * 72, SUPPORT_TIMES_X),
                                                g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12, 120, 8, 8, 8, 7, 0);
                    } else if (i == 1) {
                        SysMenuDrawDigitsWithoutLeadingZeroes(g_MagicWindows[WND_SUPPORT].x +
                                                                  Add(n / 4 * 72, SUPPORT_COUNT_X),
                                                              g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12,
                                                              magic[idx].quadraAttacksLeft, 3, TEXT_WHITE);
                        SysMenuDrawTexturedRect(g_MagicWindows[WND_SUPPORT].x + SUPPORT_TIMES_X + n / 4 * 72,
                                                g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12, 120, 8, 8, 8, 7, 0);
                    } else if (i == 7) {
                        SysMenuDrawDigitsWithoutLeadingZeroes(g_MagicWindows[WND_SUPPORT].x +
                                                                  Add(n / 4 * 72, SUPPORT_TURBO_X),
                                                              g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12,
                                                              magic[idx].materiaEffectFlags >> 5, 3, TEXT_WHITE);
                    }
                    n++;
                }
#ifdef MENU_LOCALIZED
                setRECT(&rect, 0, 0, 255, 255);
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#endif
            }
            if (n == 0) {
                DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 154, g_MagicWindows[WND_SUPPORT].y + 26,
                                 g_MagicSupportLabels[9], TEXT_WHITE);
            }
        }
        SysMenuDrawTexturedRect(g_MagicWindows[WND_COST].x + 16, g_MagicWindows[WND_COST].y + 6, 0, 16, 40, 16, 1, 0);
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawDigitsWithLeadingZeroes(g_MagicWindows[WND_COST].x + 24, g_MagicWindows[WND_COST].y + 36,
                                               magic[idx].mpCost, 3, TEXT_WHITE);
        }
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        g_MagicScrollbar.visibleRows = LIST_ROWS;
        g_MagicScrollbar.totalRows = MAGIC_ROWS;
        g_MagicScrollbar.topRow = g_MagicMenuTables[MENU_MAGIC].rowOffset;
        g_MagicScrollbar.track.x = 352;
        g_MagicScrollbar.track.y = g_MagicWindows[WND_LIST].y + 4;
        g_MagicScrollbar.track.w = 10;
        g_MagicScrollbar.track.h = g_MagicWindows[WND_LIST].h - 7;
        SysMenuDrawScrollbar(&g_MagicScrollbar);
        setRECT(&rect, 0, 5, 364, 219);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        rows = LIST_ROWS;
        if (g_MagicMenuTables[MENU_MAGIC].scrolling != 0) {
            rows = LIST_ROWS + 1;
        }
        for (j = 0; j < rows; j++) {
            for (i = 0; i < MAGIC_COLUMNS; i++) {
                switch (magic[j * MAGIC_COLUMNS + (g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS + i)].id) {
                case SPELL_CURE:
                case SPELL_CURE2:
                case SPELL_CURE3:
                case SPELL_LIFE:
                case SPELL_LIFE2:
                case SPELL_FULL_CURE:
                    color = TEXT_WHITE;
                    break;
                default:
                    color = TEXT_GREY;
                    break;
                }
                if (magic[j * MAGIC_COLUMNS + (g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS + i)].id !=
                    MAGIC_NONE) {
                    u8* s = SysKernGetString(
                        STRING_MAGIC,
                        magic[g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS + (j * MAGIC_COLUMNS + i)].id,
                        KERNEL_NAME);
                    SysMenuDrawString(i * 104 + 48,
                                      g_MagicWindows[WND_LIST].y + 8 + j * 16 +
                                          g_MagicMenuTables[MENU_MAGIC].scrollAnimY * 4,
                                      s, color);
                }
            }
        }
        setRECT(&rect, 0, g_MagicWindows[WND_LIST].y + 4, 364, g_MagicWindows[WND_LIST].h - 7);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&g_MagicWindows[WND_COST]);
#ifdef MAGIC_OWN_POLYS
        SysMenuRestorePoly();
#endif
        break;
    case MENU_SUMMON:
        SysMenuDrawCursor(g_MagicWindows[WND_LIST].x + g_MagicMenuTables[MENU_SUMMON].column * 176,
                          g_MagicWindows[WND_LIST].y + g_MagicMenuTables[MENU_SUMMON].row * 16 + 11);
        magic = &g_ActiveCharacters[g_MagicPartySlot].enabledMagic[SUMMON_START];
        idx = g_MagicMenuTables[MENU_SUMMON].column + g_MagicMenuTables[MENU_SUMMON].row * LIST_COLUMNS +
              g_MagicMenuTables[MENU_SUMMON].rowOffset * LIST_COLUMNS;
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MagicWindows[WND_HELP].y + 6,
                              SysKernGetString(STRING_SUMMON, idx, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 142, g_MagicWindows[WND_SUPPORT].y + SUPPORT_HEADER_Y,
                         g_MagicSupportLabels[0], TEXT_CYAN);
        if (magic[idx].id != MAGIC_NONE) {
            n = 0;
            for (i = 0; i < 8; i++) {
                switch (i) {
                case 0:
                    color = TEXT_GREY;
                    break;
                case 1:
                    color = magic[idx].quadraAttacksLeft != 0 ? TEXT_WHITE : TEXT_GREY;
                    break;
                default:
                    if (i == 7) {
                        color = magic[idx].materiaEffectFlags >> 5 != 0 ? TEXT_WHITE : TEXT_GREY;
                    } else {
                        color = (magic[idx].materiaEffectFlags >> (i - 2)) & 1 ? TEXT_WHITE : TEXT_GREY;
                    }
                    break;
                }
                if (color != TEXT_GREY && i != 0) {
                    DrawSupportLabel(Add(g_MagicWindows[WND_SUPPORT].x, n / 4 * 72 + SUPPORT_NAME_X),
                                     Add(g_MagicWindows[WND_SUPPORT].y, (n & 3) * 12 + SUPPORT_NAME_Y),
                                     g_MagicSupportLabels[i + 1], TEXT_WHITE);
                    if (i == 1) {
                        SysMenuDrawDigitsWithoutLeadingZeroes(g_MagicWindows[WND_SUPPORT].x +
                                                                  Add(n / 4 * 72, SUPPORT_COUNT_X),
                                                              g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12,
                                                              magic[idx].quadraAttacksLeft, 3, TEXT_WHITE);
                        SysMenuDrawTexturedRect(g_MagicWindows[WND_SUPPORT].x + SUPPORT_TIMES_X + n / 4 * 72,
                                                g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12, 120, 8, 8, 8, 7, 0);
                    } else if (i == 7) {
                        SysMenuDrawDigitsWithoutLeadingZeroes(g_MagicWindows[WND_SUPPORT].x +
                                                                  Add(n / 4 * 72, SUPPORT_TURBO_X),
                                                              g_MagicWindows[WND_SUPPORT].y + 26 + (n & 3) * 12,
                                                              magic[idx].materiaEffectFlags >> 5, 3, TEXT_WHITE);
                    }
                    n++;
                }
#ifdef MENU_LOCALIZED
                setRECT(&rect, 0, 0, 255, 255);
                SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
#endif
            }
            if (n == 0) {
                DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 154, g_MagicWindows[WND_SUPPORT].y + 26,
                                 g_MagicSupportLabels[9], TEXT_WHITE);
            }
        }
        SysMenuDrawTexturedRect(g_MagicWindows[WND_COST].x + 16, g_MagicWindows[WND_COST].y + 6, 0, 16, 40, 16, 1, 0);
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawDigitsWithLeadingZeroes(g_MagicWindows[WND_COST].x + 24, g_MagicWindows[WND_COST].y + 36,
                                               magic[idx].mpCost, 3, TEXT_WHITE);
        }
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        g_MagicScrollbar.visibleRows = LIST_ROWS;
        g_MagicScrollbar.totalRows = SUMMON_ROWS;
        g_MagicScrollbar.topRow = g_MagicMenuTables[MENU_SUMMON].rowOffset;
        g_MagicScrollbar.track.x = 352;
        g_MagicScrollbar.track.y = g_MagicWindows[WND_LIST].y + 4;
        g_MagicScrollbar.track.w = 10;
        g_MagicScrollbar.track.h = g_MagicWindows[WND_LIST].h - 7;
        SysMenuDrawScrollbar(&g_MagicScrollbar);
        setRECT(&rect, 0, 5, 364, 219);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        rows = LIST_ROWS;
        if (g_MagicMenuTables[MENU_SUMMON].scrolling != 0) {
            rows = LIST_ROWS + 1;
        }
        for (j = 0; j < rows; j++) {
            for (i = 0; i < LIST_COLUMNS; i++) {
                if (magic[g_MagicMenuTables[MENU_SUMMON].rowOffset * LIST_COLUMNS + (j * LIST_COLUMNS + i)].id !=
                    MAGIC_NONE) {
                    u8* s = SysKernGetString(
                        STRING_SUMMON,
                        magic[g_MagicMenuTables[MENU_SUMMON].rowOffset * LIST_COLUMNS + (j * LIST_COLUMNS + i)].id,
                        KERNEL_NAME);
                    SysMenuDrawString(i * 176 + 28,
                                      g_MagicWindows[WND_LIST].y + 8 + j * 16 +
                                          g_MagicMenuTables[MENU_SUMMON].scrollAnimY * 4,
                                      s, TEXT_WHITE);
                }
            }
        }
        setRECT(&rect, 0, g_MagicWindows[WND_LIST].y + 4, 364, g_MagicWindows[WND_LIST].h - 7);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&g_MagicWindows[WND_COST]);
        break;
    case MENU_ENEMY_SKILL:
        SysMenuDrawCursor(g_MagicWindows[WND_LIST].x + g_MagicMenuTables[MENU_ENEMY_SKILL].column * 176,
                          g_MagicWindows[WND_LIST].y + g_MagicMenuTables[MENU_ENEMY_SKILL].row * 16 + 11);
        magic = &g_ActiveCharacters[g_MagicPartySlot].enabledMagic[ENEMY_SKILL_START];
        idx = g_MagicMenuTables[MENU_ENEMY_SKILL].column + g_MagicMenuTables[MENU_ENEMY_SKILL].row * LIST_COLUMNS +
              g_MagicMenuTables[MENU_ENEMY_SKILL].rowOffset * LIST_COLUMNS;
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawString(16, g_MagicWindows[WND_HELP].y + 6,
                              SysKernGetString(STRING_ENEMY_SKILL, idx, KERNEL_DESCRIPTION), TEXT_WHITE);
        }
        DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 142, g_MagicWindows[WND_SUPPORT].y + 12,
                         g_MagicSupportLabels[0], TEXT_CYAN);
        if (magic[idx].id != MAGIC_NONE) {
            DrawSupportLabel(g_MagicWindows[WND_SUPPORT].x + 154, g_MagicWindows[WND_SUPPORT].y + 26,
                             g_MagicSupportLabels[9], TEXT_WHITE);
        }
        SysMenuDrawTexturedRect(g_MagicWindows[WND_COST].x + 16, g_MagicWindows[WND_COST].y + 6, 0, 16, 40, 16, 1, 0);
        if (magic[idx].id != MAGIC_NONE) {
            SysMenuDrawDigitsWithLeadingZeroes(g_MagicWindows[WND_COST].x + 24, g_MagicWindows[WND_COST].y + 36,
                                               magic[idx].mpCost, 3, TEXT_WHITE);
        }
        setRECT(&rect, 0, 0, 255, 255);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
        g_MagicScrollbar.visibleRows = LIST_ROWS;
        g_MagicScrollbar.totalRows = ENEMY_SKILL_ROWS;
        g_MagicScrollbar.topRow = g_MagicMenuTables[MENU_ENEMY_SKILL].rowOffset;
        g_MagicScrollbar.track.x = 352;
        g_MagicScrollbar.track.y = g_MagicWindows[WND_LIST].y + 4;
        g_MagicScrollbar.track.w = 10;
        g_MagicScrollbar.track.h = g_MagicWindows[WND_LIST].h - 7;
        SysMenuDrawScrollbar(&g_MagicScrollbar);
        setRECT(&rect, 0, 5, 364, 219);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        rows = LIST_ROWS;
        if (g_MagicMenuTables[MENU_ENEMY_SKILL].scrolling != 0) {
            rows = LIST_ROWS + 1;
        }
        for (j = 0; j < rows; j++) {
            for (i = 0; i < LIST_COLUMNS; i++) {
                if (magic[g_MagicMenuTables[MENU_ENEMY_SKILL].rowOffset * LIST_COLUMNS + (j * LIST_COLUMNS + i)].id !=
                    MAGIC_NONE) {
                    u8* s = SysKernGetString(
                        STRING_ENEMY_SKILL,
                        magic[g_MagicMenuTables[MENU_ENEMY_SKILL].rowOffset * LIST_COLUMNS + (j * LIST_COLUMNS + i)].id,
                        KERNEL_NAME);
                    SysMenuDrawString(i * 176 + 28,
                                      g_MagicWindows[WND_LIST].y + 8 + j * 16 +
                                          g_MagicMenuTables[MENU_ENEMY_SKILL].scrollAnimY * 4,
                                      s, TEXT_WHITE);
                }
            }
        }
        setRECT(&rect, 0, g_MagicWindows[WND_LIST].y + 4, 364, g_MagicWindows[WND_LIST].h - 7);
        SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
        SysMenuDrawWindow(&g_MagicWindows[WND_COST]);
        break;
    }
    DrawCharacterHeader();
    for (i = 0; i <= WND_LIST; i++) {
        SysMenuDrawWindow(&g_MagicWindows[i]);
    }
    SysMenuHandleButtons(&g_MagicMenuTables[g_MagicMenuState]);
    if (SysMenuGetMenuListState() != MENU_LIST_CLOSED) {
        return 0;
    }
    switch (g_MagicMenuState) {
    case MENU_TYPE:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            switch (g_MagicMenuTables[MENU_TYPE].row) {
            case 1:
                if (g_MagicTypesShown & MATERIA_FOUND_SUMMON) {
                    g_MagicMenuState = MENU_SUMMON;
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            case 2:
                if (g_MagicTypesShown & MATERIA_FOUND_ENEMY_SKILL) {
                    g_MagicMenuState = MENU_ENEMY_SKILL;
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                } else {
                    PlaySfx(SFX_MENU_BAD);
                }
                break;
            default:
                g_MagicMenuState = g_MagicMenuTables[MENU_TYPE].row + MENU_MAGIC;
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                break;
            }
        } else if (g_Pad0KeysRepeat & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
            SysMenuLoadMenuFileById(YAMA_NONE);
        } else if (g_Pad0KeysRepeat & PAD_L1) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            do {
                g_MagicPartySlot--;
                if (g_MagicPartySlot < 0) {
                    g_MagicPartySlot = NUM_PARTY - 1;
                }
            } while (Savemap.partyID[g_MagicPartySlot] == CHAR_EMPTY);
        } else if (g_Pad0KeysRepeat & PAD_R1) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            do {
                g_MagicPartySlot++;
                if (g_MagicPartySlot >= NUM_PARTY) {
                    g_MagicPartySlot = 0;
                }
            } while (Savemap.partyID[g_MagicPartySlot] == CHAR_EMPTY);
        }
        break;
    case MENU_TARGET:
        idx = g_MagicMenuTables[MENU_MAGIC].column + g_MagicMenuTables[MENU_MAGIC].row * MAGIC_COLUMNS +
              g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS;
        magic = g_ActiveCharacters[g_MagicPartySlot].enabledMagic;
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (g_ActiveCharacters[g_MagicPartySlot].mp >= magic[idx].mpCost) {
                if (g_MagicTargetAll == 0) {
                    if (Savemap.partyID[g_MagicMenuTables[MENU_TARGET].row] == CHAR_EMPTY) {
                        PlaySfx(SFX_MENU_BAD);
                        return 0;
                    }
                    switch (magic[idx].id) {
                    case SPELL_CURE:
                        if (!IsHpFull(g_MagicMenuTables[MENU_TARGET].row) &&
                            g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp != 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row, value + 110);
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_CURE2:
                        if (!IsHpFull(g_MagicMenuTables[MENU_TARGET].row) &&
                            g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp != 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row, value + 660);
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_CURE3:
                        if (!IsHpFull(g_MagicMenuTables[MENU_TARGET].row) &&
                            g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp != 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row, value + 1760);
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_FULL_CURE: // the only one without SFX_MENU_BAD when it has no effect
                        if (!IsHpFull(g_MagicMenuTables[MENU_TARGET].row) &&
                            g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp != 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row, FULL_HEAL);
                            PlaySfx(SFX_MENU_APPLY);
                        }
                        break;
                    case SPELL_LIFE:
                        if (g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp == 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row,
                                                     g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].maxHp / 4);
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_LIFE2:
                        if (g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].hp == 0) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            SystemMenuAddHpByPartyId(g_MagicMenuTables[MENU_TARGET].row, FULL_HEAL);
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    }
                } else {
                    // Bug of the original: a member without HP counts as one to heal for the Cure spells, so they can
                    // take the MP and do nothing.
                    switch (magic[idx].id) {
                    case SPELL_CURE:
                        for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                            if (Savemap.partyID[i] != CHAR_EMPTY && !IsHpFull(i)) {
                                ok = 1;
                            }
                        }
                        if (ok) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            for (i = 0; i < NUM_PARTY; i++) {
                                if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp != 0) {
                                    SystemMenuAddHpByPartyId(i, (value + 110) * 2 / 3);
                                }
                            }
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_CURE2:
                        for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                            if (Savemap.partyID[i] != CHAR_EMPTY && !IsHpFull(i)) {
                                ok = 1;
                            }
                        }
                        if (ok) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            for (i = 0; i < NUM_PARTY; i++) {
                                if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp != 0) {
                                    SystemMenuAddHpByPartyId(i, (value + 660) * 2 / 3);
                                }
                            }
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_CURE3:
                        for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                            if (Savemap.partyID[i] != CHAR_EMPTY && !IsHpFull(i)) {
                                ok = 1;
                            }
                        }
                        if (ok) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            value = (g_ActiveCharacters[g_MagicPartySlot].magAttack +
                                     Savemap.party[g_BattleCharIdToCharId[Savemap.partyID[g_MagicPartySlot]]].level) *
                                    6;
                            for (i = 0; i < NUM_PARTY; i++) {
                                if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp != 0) {
                                    SystemMenuAddHpByPartyId(i, (value + 1760) * 2 / 3);
                                }
                            }
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_LIFE:
                        for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                            if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp == 0) {
                                ok = 1;
                            }
                        }
                        if (ok) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            for (i = 0; i < NUM_PARTY; i++) {
                                if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp == 0) {
                                    // Bug of the original: the max HP is that of the row of the cursor, not of i.
                                    SystemMenuAddHpByPartyId(
                                        i, g_ActiveCharacters[g_MagicMenuTables[MENU_TARGET].row].maxHp / 8);
                                }
                            }
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    case SPELL_LIFE2:
                        for (i = 0, ok = 0; i < NUM_PARTY; i++) {
                            if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp == 0) {
                                ok = 1;
                            }
                        }
                        if (ok) {
                            if (Savemap.partyID[g_MagicPartySlot] != CHAR_SEPHIROTH) {
                                SystemMenuRemoveMpByPartyId(g_MagicPartySlot, magic[idx].mpCost);
                            }
                            for (i = 0; i < NUM_PARTY; i++) {
                                if (Savemap.partyID[i] != CHAR_EMPTY && g_ActiveCharacters[i].hp == 0) {
                                    SystemMenuAddHpByPartyId(i, FULL_HEAL / 2);
                                }
                            }
                            PlaySfx(SFX_MENU_APPLY);
                        } else {
                            PlaySfx(SFX_MENU_BAD);
                        }
                        break;
                    }
                }
            } else {
                SysMenuRequestAddWindow(g_MagicNotEnoughMp, TEXT_WHITE);
                PlaySfx(SFX_MENU_BAD);
            }
        } else if (g_Pad0KeysPressed & PAD_CROSS) {
            PlaySfx(SFX_MENU_BACK);
            g_MagicMenuState = MENU_MAGIC;
        } else if (magic[idx].allAttacksLeft != 0 && (g_Pad0KeysPressed & (PAD_LEFT | PAD_RIGHT | PAD_L1 | PAD_R1))) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
            g_MagicTargetAll ^= 1;
        }
        break;
    case MENU_MAGIC:
        if (g_Pad0KeysPressed & PAD_CIRCLE) {
            idx = g_MagicMenuTables[MENU_MAGIC].column + g_MagicMenuTables[MENU_MAGIC].row * MAGIC_COLUMNS +
                  g_MagicMenuTables[MENU_MAGIC].rowOffset * MAGIC_COLUMNS;
            magic = g_ActiveCharacters[g_MagicPartySlot].enabledMagic;
            if (magic[idx].id != MAGIC_NONE && g_ActiveCharacters[g_MagicPartySlot].hp != 0) {
                switch (magic[idx].id) {
                case SPELL_CURE:
                case SPELL_CURE2:
                case SPELL_CURE3:
                case SPELL_LIFE:
                case SPELL_LIFE2:
                case SPELL_FULL_CURE:
                    g_MagicTargetAll = 0;
                    PlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_MagicMenuState = MENU_TARGET;
                    break;
                default:
                    PlaySfx(SFX_MENU_BAD);
                    break;
                }
            } else {
                PlaySfx(SFX_MENU_BAD);
            }
            break;
        }
        /* fallthrough */
    case MENU_SUMMON:
    case MENU_ENEMY_SKILL:
        if (g_Pad0KeysRepeat & PAD_CROSS) {
            g_MagicMenuState = MENU_TYPE;
            PlaySfx(SFX_MENU_BACK);
        }
        break;
    }
    return 0;
}

void MGICMENU_Exit(void) {}
