// Exchange screen: a list of the characters with their slots, and the materia inventory.
#define EXCHANGE_VISIBLE 4 // characters in the window
#define EXCHANGE_HEIGHT 42 // of one character

// g_ExchangeScrolling. The list moves by one character in EXCHANGE_SCROLL_FRAMES.
enum { EXCHANGE_SCROLL_NONE, EXCHANGE_SCROLL_DOWN, EXCHANGE_SCROLL_UP };
#define EXCHANGE_SCROLL_FRAMES 8
#define EXCHANGE_SCROLL_STEP 5 // pixels in one frame

// Rows of EX_ROW: what of a character is exchanged.
enum { EXCHANGE_ROW_BOTH, EXCHANGE_ROW_WEAPON, EXCHANGE_ROW_ARMOR };

u8 g_ExchangeCount;
u8 g_ExchangeMembers[NUM_CHARACTERS];

// Swap only positions which are present on both pieces of equipment.
static void MateriaExchangeSwapRow(u8* leftSlots, u8* rightSlots, u32* left, u32* right) {
    s32 i;
    u32 tmp;

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (*leftSlots != SLOT_NONE && *rightSlots != SLOT_NONE) {
            tmp = *left;
            *left = *right;
            *right = tmp;
        }
        right++;
        left++;
        rightSlots++;
        leftSlots++;
    }
}

static void MateriaExchangeInit(void) {
    s32 i;
    s32 count;
    u8 empty = CHAR_EMPTY;
    u8* members = g_ExchangeMembers;

    for (i = NUM_CHARACTERS - 1; i >= 0; i--) {
        members[i] = empty;
    }
    for (i = 0, count = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            g_ExchangeMembers[count++] = i;
        }
    }
    g_ExchangeCount = count;
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_EXCHANGE], 0, 0, 1, MATERIA_LIST_ROWS, 0, 0, 1,
                             MAX_MATERIA_COUNT, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_EXCHANGE_SLOTS], 0, 0, NUM_MATERIA_ROW, 2, 0, 0,
                             NUM_MATERIA_ROW, 2, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_MateriaMenuTables[MATERIA_STATE_EXCHANGE_ROW], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE,
                             WRAP_NONE, SCROLL_NONE);
}

static s32 MateriaExchangeDrawName(s32 x, s32 y, s32 materia) {
    RECT rect;
    s32 id = MATERIA_ID(materia);
    s32 color;
    s32 i;

    SysMenuDrawString(x + 16, y, SysGetMateriaName(id), TEXT_WHITE);
    color = SysMenuGetMateriaColor(id);
    SysMenuDrawTexturedRect(x, y - 1, 128, 32, 16, 16, color, 0);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    SysParseMateriaEquip(materia);
    if (id != MATERIA_MASTER_COMMAND && id != MATERIA_MASTER_MAGIC && id != MATERIA_MASTER_SUMMON &&
        id != MATERIA_ENEMY_SKILL) {
        for (i = 0; i < g_MateriaMenuInfo->maxStars; i++) {
            if (i < g_MateriaMenuInfo->stars) {
                SysMenuDrawTexturedRect(i * 15 + 170, 11, 144, 32, 16, 16, color, 0);
            } else {
                SysMenuDrawTexturedRect(i * 15 + 170, 11, 144, 48, 16, 16, color, 0);
            }
        }
    }
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    return color;
}

static void MateriaExchangeDraw(s32 frame) {
    MenuRect window;
    RECT rect;
    s32 i;
    s32 x;
    s32 rows;
    s32 index;
    s32 lastTop = g_ExchangeCount - EXCHANGE_VISIBLE;
    SavePartyMember* member = &Savemap.party[g_ExchangeMembers[g_ExchangeTop + g_ExchangeRow]];

    if (g_ExchangePicked) {
        switch (g_ExchangePick.focus) {
        case EXCHANGE_SLOTS:
            if ((frame & 2) && g_ExchangePick.member - g_ExchangeTop >= 0) {
                SysMenuDrawCursor(g_ExchangePick.column * 16 + 41,
                                  ExchangePosition(g_ExchangePick.row * 12,
                                                   (g_ExchangePick.member - g_ExchangeTop) * EXCHANGE_HEIGHT + 68) +
                                      g_ExchangeScroll * EXCHANGE_SCROLL_STEP);
            }
            break;
        case EXCHANGE_ROW:
            if ((frame & 2) && g_ExchangePick.member - g_ExchangeTop >= 0) {
                SysMenuDrawCursor(7, ExchangePosition(g_ExchangePick.row * 12,
                                                      (g_ExchangePick.member - g_ExchangeTop) * EXCHANGE_HEIGHT + 56) +
                                         g_ExchangeScroll * EXCHANGE_SCROLL_STEP);
            }
            break;
        }
    }
    g_MateriaInfoMode = 1;
    switch (g_ExchangeFocus) {
    case EXCHANGE_SLOTS:
        x = EX_SLOTS.column * 16 + 43;
        SysMenuDrawCursor(x, ExchangePosition(EX_SLOTS.row * 12, g_ExchangeRow * EXCHANGE_HEIGHT + 70));
        SysMenuDebugMark(0x80);
        switch (EX_SLOTS.row) {
        case MATERIA_SLOTS_WEAPON:
            if (member->materia_weapon[EX_SLOTS.column] != MATERIA_EMPTY) {
                SysMenuDrawString(16, 35, MateriaGetDescription(1, MATERIA_ID(member->materia_weapon[EX_SLOTS.column])),
                                  TEXT_WHITE);
                MateriaExchangeDrawName(16, 11, member->materia_weapon[EX_SLOTS.column]);
            }
            break;
        case MATERIA_SLOTS_ARMOR:
            if (member->materia_armor[EX_SLOTS.column] != MATERIA_EMPTY) {
                SysMenuDrawString(16, 35, MateriaGetDescription(1, MATERIA_ID(member->materia_armor[EX_SLOTS.column])),
                                  TEXT_WHITE);
                MateriaExchangeDrawName(16, 11, member->materia_armor[EX_SLOTS.column]);
            }
            break;
        }
        break;
    case EXCHANGE_INVENTORY:
        SysMenuDrawCursor(g_ExchangeWindows[2].x - 11, ExchangePosition(g_ExchangeWindows[2].y, EX_INV.row * 16 + 8));
        if (Savemap.materia[CURSOR_ROW(EX_INV)] != MATERIA_EMPTY) {
            SysMenuDrawString(16, 35, MateriaGetDescription(1, MATERIA_ID(Savemap.materia[CURSOR_ROW(EX_INV)])),
                              TEXT_WHITE);
            MateriaExchangeDrawName(16, 11, Savemap.materia[CURSOR_ROW(EX_INV)]);
        }
        break;
    case EXCHANGE_ROW:
        SysMenuDrawCursor(9, ExchangePosition(EX_ROW.row * 12, g_ExchangeRow * EXCHANGE_HEIGHT + 58));
        break;
    }
    rows = EXCHANGE_VISIBLE + 1; // one more is partly visible while the list moves
    MateriaExchangeDrawInventory();
    SysMenuDrawWindow(&g_ExchangeWindows[0]);
    SysMenuDrawWindow(&g_ExchangeWindows[1]);
    SysMenuDrawWindow(&g_ExchangeWindows[2]);
    if (g_ExchangeScrolling == EXCHANGE_SCROLL_NONE) {
        rows = EXCHANGE_VISIBLE;
    }
    setRECT(&rect, 0, 5, 364, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    for (i = 0; i < rows; i++) {
        s32 y;
        s32 top;

        index = g_ExchangeTop + i;
        top = g_ExchangeScroll * EXCHANGE_SCROLL_STEP + 53;
        y = i * EXCHANGE_HEIGHT + top;
        if (g_ExchangeMembers[index] != CHAR_EMPTY) {
            MateriaDrawSlots(67, y + 15, g_WeaponTable[g_MateriaParty[g_ExchangeMembers[index]].weapon].materiaSlot,
                             (Materia*)g_MateriaParty[g_ExchangeMembers[index]].materia_weapon);
            MateriaDrawSlots(67, y + 27, g_ArmorTable[g_MateriaParty[g_ExchangeMembers[index]].armor].materiaSlot,
                             (Materia*)g_MateriaParty[g_ExchangeMembers[index]].materia_armor);
#ifdef RETAIL_JP_INT
            SysMenuDraw8widthFont(33, y + 18, g_MateriaText[MATERIA_TEXT_WEAPON], TEXT_CYAN);
            SysMenuDraw8widthFont(33, y + 30, g_MateriaText[MATERIA_TEXT_ARMOR], TEXT_CYAN);
#endif
            setRECT(&rect, 0, 0, 255, 255);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
            SysMenuDrawString(33, y + 4, Savemap.party[g_ExchangeMembers[index]].name, TEXT_WHITE);
#ifdef MENU_LOCALIZED
            SysMenuDrawString(33, y + 16, g_MateriaText[MATERIA_TEXT_WEAPON], TEXT_CYAN);
            SysMenuDrawString(33, y + 28, g_MateriaText[MATERIA_TEXT_ARMOR], TEXT_CYAN);
#endif
        }
        SysMenuSetWindowRect(&window, 0, y, 205, EXCHANGE_HEIGHT);
        SysMenuDrawWindow(&window);
    }
    setRECT(&rect, 0, 53, 364, 168);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    if (lastTop > 0) {
        g_MateriaScrollbar.visibleRows = EXCHANGE_VISIBLE;
        g_MateriaScrollbar.totalRows = g_ExchangeCount;
        g_MateriaScrollbar.topRow = g_ExchangeTop;
        g_MateriaScrollbar.track.x = g_ExchangeWindows[3].x + 6;
        g_MateriaScrollbar.track.y = 56;
        g_MateriaScrollbar.track.w = 10;
        g_MateriaScrollbar.track.h = 162;
        SysMenuDrawScrollbar(&g_MateriaScrollbar);
    }
    SysMenuDrawWindow(&g_ExchangeWindows[3]);
}

#define EX_CURRENT Savemap.party[g_ExchangeMembers[g_ExchangeTop + g_ExchangeRow]]
#define EX_SOURCE Savemap.party[g_ExchangeMembers[g_ExchangePick.member]]

static inline u8* ExchangeSlotLayout(void) {
    if (EX_SLOTS.row == MATERIA_SLOTS_WEAPON) {
        return g_WeaponTable[EX_CURRENT.weapon].materiaSlot;
    }
    return g_ArmorTable[EX_CURRENT.armor].materiaSlot;
}

static s32 MateriaExchangeUpdate(void) {
    s32 lastRow = EXCHANGE_VISIBLE - 1;
    s32 lastTop;
    s32 i;
    s32 previousRow, previousColumn;
    MenuTable* rowCursor;
    u32* source;
    u32* target;
    u32 tmp;
    u8* destSlots;
    u8* slots;

    if (g_ExchangeCount <= EXCHANGE_VISIBLE) {
        lastRow = g_ExchangeCount - 1;
    }
    lastTop = g_ExchangeCount - EXCHANGE_VISIBLE;
    if (g_ExchangeScrolling == EXCHANGE_SCROLL_NONE) {
        if (g_Pad0KeysPressed & PAD_CROSS) {
            if (g_ExchangePicked == 0) {
                MateriaPlaySfx(SFX_MENU_BACK);
                g_MateriaExchangeActive = 0;
                g_MateriaState = MATERIA_STATE_ARRANGE;
                for (i = 0; i < NUM_PARTY; i++) {
                    SysInitPlayerStatFromEquip(i);
                    SysInitPlayerStatFromMateria((u8)i);
                }
                SysCalcTotalLureGilPreempVal();
            } else {
                g_ExchangePicked = 0;
                if (g_ExchangeFocus == EXCHANGE_INVENTORY) {
                    g_ExchangeFocus = EXCHANGE_SLOTS;
                }
            }
        } else if ((g_Pad0KeysPressed & PAD_TRIANGLE) && g_ExchangeFocus == EXCHANGE_SLOTS) {
            switch (EX_SLOTS.row) {
            case MATERIA_SLOTS_WEAPON:
                destSlots = g_WeaponTable[EX_CURRENT.weapon].materiaSlot;
                source = &EX_CURRENT.materia_weapon[EX_SLOTS.column];
                if (destSlots[EX_SLOTS.column] != SLOT_NONE && *source != MATERIA_EMPTY) {
                    i = SysMenuAddMateria(*source);
                    if (i == -1) {
                        MateriaPlaySfx(SFX_MENU_EQUIP);
                        *source = MATERIA_EMPTY;
                        return 0;
                    }
                }
                MateriaPlaySfx(SFX_MENU_BAD);
                break;
            case MATERIA_SLOTS_ARMOR:
                destSlots = g_ArmorTable[EX_CURRENT.armor].materiaSlot;
                source = &EX_CURRENT.materia_armor[EX_SLOTS.column];
                // Original bug: tests the column of the regular menu instead of the one of this screen.
                if (destSlots[g_MateriaMenuTables[MATERIA_STATE_SLOT].column] != SLOT_NONE &&
                    *source != MATERIA_EMPTY) {
                    i = SysMenuAddMateria(*source);
                    if (i == -1) {
                        MateriaPlaySfx(SFX_MENU_EQUIP);
                        *source = MATERIA_EMPTY;
                        return 0;
                    }
                }
                MateriaPlaySfx(SFX_MENU_BAD);
                break;
            }
        } else if (g_Pad0KeysPressed & PAD_CIRCLE) {
            if (!g_ExchangePicked) {
                g_ExchangePick.focus = g_ExchangeFocus;
                switch (g_ExchangeFocus) {
                case EXCHANGE_SLOTS:
                    destSlots = ExchangeSlotLayout();
                    if (destSlots[EX_SLOTS.column] != SLOT_NONE) {
                        g_ExchangePick.column = EX_SLOTS.column;
                        g_ExchangePick.row = EX_SLOTS.row;
                        g_ExchangePick.member = g_ExchangeTop + g_ExchangeRow;
                        g_ExchangePicked = 1;
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                    } else {
                        MateriaPlaySfx(SFX_MENU_BAD);
                    }
                    break;
                case EXCHANGE_ROW:
                    g_ExchangePick.column = 0;
                    g_ExchangePick.row = EX_ROW.row;
                    g_ExchangePick.member = g_ExchangeTop + g_ExchangeRow;
                    g_ExchangePicked = 1;
                    break;
                }
            } else {
                switch (g_ExchangePick.focus) {
                case EXCHANGE_SLOTS:
                    if (g_ExchangeFocus == EXCHANGE_SLOTS) {
                        destSlots = ExchangeSlotLayout();
                        if (destSlots[EX_SLOTS.column] == SLOT_NONE) {
                            MateriaPlaySfx(SFX_MENU_BAD);
                            return 0;
                        }
                    }
                    if (g_ExchangePick.row == MATERIA_SLOTS_WEAPON) {
                        source = &EX_SOURCE.materia_weapon[g_ExchangePick.column];
                    } else {
                        source = &EX_SOURCE.materia_armor[g_ExchangePick.column];
                    }
                    switch (g_ExchangeFocus) {
                    case EXCHANGE_SLOTS:
                        if (EX_SLOTS.row == MATERIA_SLOTS_WEAPON) {
                            target = &EX_CURRENT.materia_weapon[EX_SLOTS.column];
                        } else {
                            target = &EX_CURRENT.materia_armor[EX_SLOTS.column];
                        }
                        break;
                    case EXCHANGE_INVENTORY:
                        target = (u32*)&Savemap.materia[CURSOR_ROW(EX_INV)];
                        break;
                    }
                    tmp = *source;
                    *source = *target;
                    *target = tmp;
                    g_ExchangePicked = 0;
                    if (g_ExchangeFocus == EXCHANGE_INVENTORY) {
                        g_ExchangeFocus = EXCHANGE_SLOTS;
                    }
                    break;
                case EXCHANGE_ROW:
                    // The name selects both rows. Weapon and armor can also be swapped individually.
                    switch (g_ExchangePick.row) {
                    case EXCHANGE_ROW_BOTH:
                        if (EX_ROW.row != EXCHANGE_ROW_BOTH) {
                            MateriaPlaySfx(SFX_MENU_BAD);
                            return 0;
                        }
                        MateriaExchangeSwapRow(g_WeaponTable[EX_SOURCE.weapon].materiaSlot,
                                               g_WeaponTable[EX_CURRENT.weapon].materiaSlot, EX_SOURCE.materia_weapon,
                                               EX_CURRENT.materia_weapon);
                        MateriaExchangeSwapRow(g_ArmorTable[EX_SOURCE.armor].materiaSlot,
                                               g_ArmorTable[EX_CURRENT.armor].materiaSlot, EX_SOURCE.materia_armor,
                                               EX_CURRENT.materia_armor);
                        g_ExchangePicked = 0;
                        break;
                    case EXCHANGE_ROW_WEAPON:
                    case EXCHANGE_ROW_ARMOR:
                        if (EX_ROW.row == EXCHANGE_ROW_BOTH) {
                            MateriaPlaySfx(SFX_MENU_BAD);
                            return 0;
                        }
                        if (g_ExchangePick.row == EXCHANGE_ROW_WEAPON) {
                            source = EX_SOURCE.materia_weapon;
                            slots = g_WeaponTable[EX_SOURCE.weapon].materiaSlot;
                        } else {
                            source = EX_SOURCE.materia_armor;
                            slots = g_ArmorTable[EX_SOURCE.armor].materiaSlot;
                        }
                        if (EX_ROW.row == EXCHANGE_ROW_WEAPON) {
                            target = EX_CURRENT.materia_weapon;
                            destSlots = g_WeaponTable[EX_CURRENT.weapon].materiaSlot;
                        } else {
                            target = EX_CURRENT.materia_armor;
                            destSlots = g_ArmorTable[EX_CURRENT.armor].materiaSlot;
                        }
                        MateriaExchangeSwapRow(slots, destSlots, source, target);
                        g_ExchangePicked = 0;
                        break;
                    }
                    break;
                }
            }
        } else {
            switch (g_ExchangeFocus) {
            case EXCHANGE_SLOTS:
                previousColumn = EX_SLOTS.column;
                previousRow = EX_SLOTS.row;
                SysMenuHandleButtons(&EX_SLOTS);
                if ((g_Pad0KeysRepeat & PAD_RIGHT) && previousColumn == EX_SLOTS.column) {
                    if (g_ExchangePicked) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ExchangeFocus = EXCHANGE_INVENTORY;
                    }
                } else if ((g_Pad0KeysRepeat & PAD_DOWN) && previousRow == EX_SLOTS.row) {
                    if (g_ExchangeRow < lastRow) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        EX_SLOTS.row = MATERIA_SLOTS_WEAPON;
                        g_ExchangeRow++;
                    } else if (g_ExchangeRow == EXCHANGE_VISIBLE - 1 && g_ExchangeTop < lastTop) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ExchangeScrolling = EXCHANGE_SCROLL_DOWN;
                        g_ExchangeScroll = -1;
                        EX_SLOTS.row = MATERIA_SLOTS_WEAPON;
                    }
                } else if ((g_Pad0KeysRepeat & PAD_UP) && previousRow == EX_SLOTS.row) {
                    if (g_ExchangeRow != 0) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        EX_SLOTS.row = MATERIA_SLOTS_ARMOR;
                        g_ExchangeRow--;
                    } else if (g_ExchangeTop > 0) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ExchangeScrolling = EXCHANGE_SCROLL_UP;
                        g_ExchangeScroll = 1 - EXCHANGE_SCROLL_FRAMES;
                        EX_SLOTS.row = MATERIA_SLOTS_ARMOR;
                        g_ExchangeTop--;
                    }
                } else if ((g_Pad0KeysRepeat & PAD_LEFT) && previousColumn == EX_SLOTS.column && !g_ExchangePicked) {
                    MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_ExchangeFocus = EXCHANGE_ROW;
                    EX_ROW.row = EX_SLOTS.row + 1;
                }
                break;
            case EXCHANGE_INVENTORY:
                SysMenuHandleButtons(&EX_INV);
                if ((g_Pad0KeysPressed & PAD_LEFT) && !EX_INV.scrolling) {
                    MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_ExchangeFocus = EXCHANGE_SLOTS;
                }
                break;
            case EXCHANGE_ROW:
                rowCursor = &EX_ROW;
                previousRow = rowCursor->row;
                SysMenuHandleButtons(rowCursor);
                if ((g_Pad0KeysPressed & PAD_RIGHT) && EX_ROW.row != EXCHANGE_ROW_BOTH && !g_ExchangePicked) {
                    MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                    g_ExchangeFocus = EXCHANGE_SLOTS;
                    EX_SLOTS.row = EX_ROW.row - 1;
                } else if ((g_Pad0KeysRepeat & PAD_DOWN) && previousRow == EX_ROW.row) {
                    if (g_ExchangeRow < lastRow) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        EX_ROW.row = EXCHANGE_ROW_BOTH;
                        g_ExchangeRow++;
                    } else if (g_ExchangeRow == EXCHANGE_VISIBLE - 1 && g_ExchangeTop < lastTop) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ExchangeScrolling = EXCHANGE_SCROLL_DOWN;
                        g_ExchangeScroll = -1;
                        EX_ROW.row = EXCHANGE_ROW_BOTH;
                    }
                } else if ((g_Pad0KeysRepeat & PAD_UP) && previousRow == EX_ROW.row) {
                    if (g_ExchangeRow != 0) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        EX_ROW.row = EXCHANGE_ROW_ARMOR;
                        g_ExchangeRow--;
                    } else if (g_ExchangeTop > 0) {
                        MateriaPlaySfx(SFX_MENU_CURSOR_MOVE);
                        g_ExchangeScrolling = EXCHANGE_SCROLL_UP;
                        g_ExchangeScroll = 1 - EXCHANGE_SCROLL_FRAMES;
                        EX_ROW.row = EXCHANGE_ROW_ARMOR;
                        g_ExchangeTop--;
                    }
                }
                break;
            }
        }
    } else {
        switch (g_ExchangeScrolling) {
        case EXCHANGE_SCROLL_UP:
            if (++g_ExchangeScroll == 0) {
                g_ExchangeScroll = 0;
                g_ExchangeScrolling = EXCHANGE_SCROLL_NONE;
            }
            break;
        case EXCHANGE_SCROLL_DOWN:
            if (--g_ExchangeScroll == -EXCHANGE_SCROLL_FRAMES) {
                g_ExchangeScroll = 0;
                g_ExchangeScrolling = EXCHANGE_SCROLL_NONE;
                g_ExchangeTop++;
            }
            break;
        }
    }
    return 0;
}
