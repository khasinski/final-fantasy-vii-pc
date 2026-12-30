#ifdef MENU_LOCALIZED
#define MATERIA_DIGIT_Y 154
#else
#define MATERIA_DIGIT_Y 152
#endif

static void MateriaDrawStats(void) {
    s32 i;
    s32 line;
    s32 color;

    for (i = 0, line = 0; i < LEN(g_MateriaMenuInfo->statBonus); i++) {
        if (g_MateriaMenuInfo->statBonus[i] != 0) {
            if (MateriaIsNegative(g_MateriaMenuInfo->statBonus[i])) {
                SysMenuDrawSingleFontLetter(180, line * 11 + MATERIA_DIGIT_Y, FONT_MINUS, TEXT_WHITE);
                color = TEXT_RED;
            } else {
                SysMenuDrawSingleFontLetter(180, line * 11 + MATERIA_DIGIT_Y, FONT_PLUS, TEXT_WHITE);
                color = TEXT_YELLOW;
            }
            SysMenuDrawDigitsWithLeadingZeroes(188, line * 11 + MATERIA_DIGIT_Y,
                                               MateriaAbs(g_MateriaMenuInfo->statBonus[i]), 2, color);
#ifdef MENU_LOCALIZED
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
            SysMenuDrawString(120, line * 11 + 152, g_MateriaText[MATERIA_TEXT_STATS + i], TEXT_WHITE);
#else
            SysMenuDraw8widthFont(120, line * 11 + 152, g_MateriaText[MATERIA_TEXT_STATS + i], TEXT_WHITE);
#endif
            if (i >= 6) {
                SysMenuDrawSingleFontLetter(202, line * 11 + MATERIA_DIGIT_Y, FONT_PERCENT, TEXT_WHITE);
            }
            line++;
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
}

#undef MATERIA_DIGIT_Y

#ifdef MENU_LOCALIZED
extern u8 g_MateriaElements[9][ELEMENT_NAME_SIZE];
#define MATERIA_NAME_X 24
#define MATERIA_ORB_X 8
#define MATERIA_ORB_Y 99
#define DrawMateriaEffect SysMenuDrawString
#if defined(RETAIL_PAL_DE)
#define MATERIA_NEXT_X 28
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define MATERIA_NEXT_X 34
#else
#define MATERIA_NEXT_X 60
#endif
#if !defined(RETAIL_USA) && !defined(RETAIL_PAL)
#define MATERIA_FIT_BONUS
#endif
#else
#define MATERIA_NAME_X 30
#define MATERIA_ORB_X 16
#define MATERIA_ORB_Y 100
#define DrawMateriaEffect SysMenuDraw8widthFont
#endif

#ifdef MENU_LOCALIZED
// The translated PAL menus put the bonus behind the label, by the width of the label.
#ifdef MATERIA_FIT_BONUS
// Keep the label address live across the draw and width calls with this compiler.
#define DrawMateriaBonus(label, x, digits) {                                                                           \
    s32 width;                                                                                                         \
    SysMenuDrawString(18, 152, label, TEXT_WHITE);                                                                     \
    width = SysGetSingleStringWidth(label);                                                                            \
    SysMenuDrawSingleFontLetter(width + 22, 154, FONT_PLUS, TEXT_WHITE);                                               \
    SysMenuDrawDigitsWithLeadingZeroes(width + 30, 154, g_MateriaMenuInfo->attributes[0].unlockedOrValue, digits, TEXT_YELLOW); \
    SysMenuDrawSingleFontLetter(width + (digits == 3 ? 51 : 44), 154, FONT_PERCENT, TEXT_WHITE);                       \
}
#else
static inline void DrawMateriaBonus(u8* label, s32 x, s32 digits) {
    SysMenuDrawString(18, 152, label, TEXT_WHITE);
    SysMenuDrawDigitsWithLeadingZeroes(x, 154, g_MateriaMenuInfo->attributes[0].unlockedOrValue, digits, TEXT_YELLOW);
    SysMenuDrawSingleFontLetter(x - (digits == 3 ? 7 : 8), 154, FONT_PLUS, TEXT_WHITE);
    SysMenuDrawSingleFontLetter(x + digits * 7, 154, FONT_PERCENT, TEXT_WHITE);
}
#endif
#endif

// Describes a materia: its element, stars, AP, abilities and stat changes. The
// Enemy Skill materia shows its known skills in a list that scrolls with frame.
static void MateriaDrawInfo(s32 materia, s32 frame, DRAWENV* env) {
    RECT rect;
    s32 id;
#ifndef MENU_LOCALIZED
    u8* elements;
#endif
    s32 color;
    s32 i;
    s32 j;
    s32 line;
    s32 skill;
    s32 skills;
    s32 row;
    s32 scroll;
    u32 ap;

    id = MATERIA_ID(materia);
    if (materia == MATERIA_EMPTY) {
        return;
    }
#ifdef MENU_LOCALIZED
    // The original lookup remains even though this menu uses its own element names.
    SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ELEMENTS, KERNEL_NAME);
#else
    elements = SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ELEMENTS, KERNEL_NAME);
#endif
    j = g_MateriaData[id].elementIndex;
    if (j < 9) {
#ifdef MENU_LOCALIZED
        SysMenuDrawString(24, 114, g_MateriaElements[j], TEXT_YELLOW);
#else
        SysMenuDrawSingleLetter(38, 118, TEXT_YELLOW, (elements[j * 2 + 1] << 8) | elements[j * 2]);
#endif
    }
    SysMenuDrawString(MATERIA_NAME_X, 100, SysGetMateriaName(id), TEXT_WHITE);
    color = SysMenuGetMateriaColor(id);
    SysMenuDrawTexturedRect(MATERIA_ORB_X, MATERIA_ORB_Y, 128, 32, 16, 16, color, 0);
    if (id != MATERIA_MASTER_COMMAND && id != MATERIA_MASTER_MAGIC && id != MATERIA_MASTER_SUMMON &&
        id != MATERIA_ENEMY_SKILL) {
        for (i = 0; i < g_MateriaMenuInfo->maxStars; i++) {
            if (i < g_MateriaMenuInfo->stars) {
                SysMenuDrawTexturedRect(i * 15 + 124, 99, 144, 32, 16, 16, color, 0);
            } else {
                SysMenuDrawTexturedRect(i * 15 + 124, 99, 144, 48, 16, 16, color, 0);
            }
        }
        SysMenuDrawDigitsWithoutLeadingZeroes(150, 126, g_MateriaMenuInfo->apToNextStar, 7, TEXT_WHITE);
#ifdef MENU_LOCALIZED
        ap = MATERIA_AP(materia);
        if (ap != MATERIA_AP_MASTER) {
            SysMenuDrawDigitsWithoutLeadingZeroes(143, 114, ap, 8, TEXT_WHITE);
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
        } else {
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
            SysMenuDrawString(150, 114, g_MateriaText[MATERIA_TEXT_MASTER], TEXT_WHITE);
        }
        SysMenuDrawString(MATERIA_NEXT_X, 126, g_MateriaText[MATERIA_TEXT_NEXT_LEVEL], TEXT_CYAN);
        // The localized code submits the equipment effects heading twice.
        SysMenuDrawString(112, 140, g_MateriaText[MATERIA_TEXT_EQUIP_EFFECTS], TEXT_CYAN);
        SysMenuDrawString(124, 114, g_MateriaText[MATERIA_TEXT_AP], TEXT_CYAN);
        SysMenuDrawString(8, 140, g_MateriaText[MATERIA_TEXT_ABILITIES], TEXT_CYAN);
        SysMenuDrawString(112, 140, g_MateriaText[MATERIA_TEXT_EQUIP_EFFECTS], TEXT_CYAN);
#else
        SysMenuDraw8widthFont(60, 126, g_MateriaText[MATERIA_TEXT_NEXT_LEVEL], TEXT_CYAN);
        ap = MATERIA_AP(materia);
        if (ap != MATERIA_AP_MASTER) {
            SysMenuDrawDigitsWithoutLeadingZeroes(143, 114, ap, 8, TEXT_WHITE);
        } else {
            SysMenuDraw8widthFont(150, 114, g_MateriaText[MATERIA_TEXT_MASTER], TEXT_WHITE);
        }
        SysMenuDraw8widthFont(124, 114, g_MateriaText[MATERIA_TEXT_AP], TEXT_CYAN);
        SysMenuDraw8widthFont(8, 140, g_MateriaText[MATERIA_TEXT_ABILITIES], TEXT_CYAN);
        SysMenuDraw8widthFont(112, 140, g_MateriaText[MATERIA_TEXT_EQUIP_EFFECTS], TEXT_CYAN);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
#endif
        switch (g_MateriaInfoType) {
        case MATERIA_INFO_MAGIC:
            for (i = 0, line = 0; i < LEN(g_MateriaMenuInfo->attributes); i++) {
                if (g_MateriaMenuInfo->attributes[i].abilityId != MAGIC_NONE) {
                    color = g_MateriaMenuInfo->attributes[i].unlockedOrValue ? TEXT_WHITE : TEXT_GREY;
                    SysMenuDrawString(
                        24, line * 12 + 152,
                        SysKernGetString(STRING_MAGIC, g_MateriaMenuInfo->attributes[i].abilityId, KERNEL_NAME), color);
                    line++;
                }
            }
            break;
        case MATERIA_INFO_SUMMON:
            SysMenuDrawString(20, 152,
                              SysKernGetString(STRING_SUMMON, g_MateriaMenuInfo->attributes[0].abilityId, KERNEL_NAME),
                              TEXT_WHITE);
            break;
        case MATERIA_INFO_COMMAND:
        case MATERIA_INFO_ATTACK_COMMAND:
            for (i = 0, line = 0; i < LEN(g_MateriaMenuInfo->attributes); i++) {
                if (g_MateriaMenuInfo->attributes[i].abilityId != CMD_NONE) {
                    color = g_MateriaMenuInfo->attributes[i].unlockedOrValue ? TEXT_WHITE : TEXT_GREY;
                    SysMenuDrawString(
                        24, line * 12 + 152,
                        SysKernGetString(STRING_COMMAND, g_MateriaMenuInfo->attributes[i].abilityId, KERNEL_NAME),
                        color);
                    line++;
                }
            }
            break;
        default:
            switch (id) {
#ifdef MENU_LOCALIZED
            case MATERIA_MP_PLUS:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_MAX_MP_UP], 84, 2);
                break;
            case MATERIA_HP_PLUS:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_MAX_HP_UP], 84, 2);
                break;
            case MATERIA_SPEED_PLUS:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_SPEED_UP], 86, 2);
                break;
            case MATERIA_MAGIC_PLUS:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_MAGIC_UP], 68, 2);
                break;
            case MATERIA_LUCK_PLUS:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_LUCK_UP], 60, 2);
                break;
            case MATERIA_COVER:
                DrawMateriaBonus(g_MateriaText[MATERIA_TEXT_COVER_UP], 68, 3);
                break;
#else
            case MATERIA_MP_PLUS:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_MAX_MP_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(60, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
            case MATERIA_HP_PLUS:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_MAX_HP_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(60, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
            case MATERIA_SPEED_PLUS:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_SPEED_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(52, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
            case MATERIA_MAGIC_PLUS:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_MAGIC_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(52, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
            case MATERIA_LUCK_PLUS:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_LUCK_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(36, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
            case MATERIA_COVER:
                SysMenuDraw8widthFont(18, 152, g_MateriaText[MATERIA_TEXT_COVER_UP], TEXT_WHITE);
                SysMenuDrawDigitsWithoutLeadingZeroes(44, 152, g_MateriaMenuInfo->attributes[0].unlockedOrValue, 3,
                                                      TEXT_YELLOW);
                break;
#endif
            case MATERIA_EXP_PLUS:
            case MATERIA_GIL_PLUS:
            case MATERIA_ENEMY_AWAY:
            case MATERIA_ENEMY_LURE:
            case MATERIA_CHOCOBO_LURE:
            case MATERIA_PRE_EMPTIVE:
            case MATERIA_LONG_RANGE:
            case MATERIA_MEGA_ALL:
            case MATERIA_COUNTER_ATTACK:
            case MATERIA_SLASH_ALL:
            case MATERIA_DOUBLE_CUT:
                DrawMateriaEffect(18, 152, g_MateriaText[MATERIA_TEXT_EFFECTS + id], TEXT_WHITE);
                break;
            default:
                DrawMateriaEffect(18, 152, SysGetMateriaName(id), TEXT_WHITE);
                break;
            }
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
            break;
        }
        MateriaDrawStats();
    } else {
        switch (id) {
        case MATERIA_MASTER_MAGIC:
            break;
        case MATERIA_MASTER_SUMMON:
            break;
        case MATERIA_ENEMY_SKILL:
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
            setRECT(&rect, 0, 5, 364, 219);
            SysMenuSetDrawenv(env, &rect);
            skills = materia >> 8;
            for (i = 0; i < 7; i++) {
                for (j = 0; j < 2; j++) {
                    skill = i * 2 + j + (frame / 12) * 2;
                    row = i * 12;
                    scroll = frame % 12 - 144;
                    if ((skills >> (skill % NUM_ENEMY_SKILLS)) & 1) {
                        SysMenuDrawString(j != 0 ? 122 : 29, row - scroll,
                                          SysKernGetString(STRING_ENEMY_SKILL, skill % NUM_ENEMY_SKILLS, KERNEL_NAME),
                                          TEXT_WHITE);
                    }
                }
            }
            setRECT(&rect, 24, 143, 180, 73);
            SysMenuSetDrawenv(env, &rect);
            setRECT(&rect, 24, 142, 180, 75);
            SysMenuDrawScrollbarTrack(&rect);
            for (i = 0; i < NUM_ENEMY_SKILLS; i++) {
                if ((skills >> i) & 1) {
                    SysMenuDrawTexturedRect((i % 12) * 15 + 24, (i / 12) * 13 + 115, 144, 32, 16, 16, color, 0);
                } else {
                    SysMenuDrawTexturedRect((i % 12) * 15 + 24, (i / 12) * 13 + 115, 144, 48, 16, 16, color, 0);
                }
            }
            SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
            break;
        }
    }
}
