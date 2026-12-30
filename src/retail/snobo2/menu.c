//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "menu.h"
#include "menu_layout.h"
#include "menu_texts.h"

// The times as text: characters from 0x10 are large digits, and '-' and 0x1F stand for a missing time.
u8 g_SnowRunTimeText[] = "\x20\x20\x1A\x20\x20\x1B\x20\x20\x20";
u8 g_SnowNoRunTimeText[] = "\x1F\x1F\x1A\x1F\x1F\x1B\x1F\x1F\x1F";
u8 g_SnowBestTimeText[] = "  '  \"   ";
u8 g_SnowNoBestTimeText[] = "--'--\"---";
// SnowDrawSpeed writes its digits into this.
u8 g_SnowSpeedText[] = TEXT_SPEED;

#define SNOW_HUD_COLOR 0x808080
#define SNOW_LARGE_ZERO 0x10 // the first glyph

// By the address, because an index gives other code.
#define SNOW_GLYPH(code) ((SnowGlyph*)(((code) - SNOW_LARGE_ZERO) * sizeof(SnowGlyph) + (u8*)g_SnowGlyphs))

void SnowDrawText(u8* text, s32 x, s32 y, s32 color);

void SnowWriteDigits(u8* dst, u32 value, s32 zero);

void SnowDrawTimes(SnowTime time, s16 x, s16 y) {
    SnowDrawText("\x1C", x, y, SNOW_HUD_COLOR);
    SnowDrawText(TEXT_BEST_TIME, x + SNOW_BEST_LABEL_X, y + 14, SNOW_HUD_COLOR);
    x += SNOW_TIMES_X;
    if (g_SnowCourseChoice) {
        SnowWriteDigits(g_SnowRunTimeText, time.value, SNOW_LARGE_ZERO);
        SnowDrawText(g_SnowRunTimeText, x, y, SNOW_HUD_COLOR);
    } else {
        SnowDrawText(g_SnowNoRunTimeText, x, y, SNOW_HUD_COLOR);
    }
    // Before the choice of a course the original reads what is in front of the table, and does not use it.
    time = g_SnowBestTimes[g_SnowCourseChoice - 1];
    if (g_SnowCourseChoice && time.value) {
        SnowWriteDigits(g_SnowBestTimeText, time.value, '0');
        SnowDrawText(g_SnowBestTimeText, x, y + 14, SNOW_HUD_COLOR);
    } else {
        SnowDrawText(g_SnowNoBestTimeText, x, y + 14, SNOW_HUD_COLOR);
    }
}

// Writes the seven digits of a time around the two separators of the text. The third parameter is the character for 0.
static inline void SnowPutDigits(u8* dst, u32 value, s32 zero) {
    dst[0] = zero + (value >> 28);
    dst[1] = zero + ((value >> 24) & 15);
    dst[3] = zero + ((value >> 20) & 15);
    dst[4] = zero + ((value >> 16) & 15);
    dst[6] = zero + ((value >> 12) & 15);
    dst[7] = zero + ((value >> 8) & 15);
    dst[8] = zero + ((value >> 4) & 15);
}

void SnowWriteDigits(u8* dst, u32 value, s32 zero) { SnowPutDigits(dst, value, zero); }

// Three packed digits, with blanks for the leading zeros.
void SnowDrawSpeed(u16 speed, s16 x, s16 y) {
    s16 i;
    s32 shift;

    for (i = SNOW_SPEED_DIGIT, shift = 8; i < SNOW_SPEED_DIGIT + 3; i++, shift -= 4) {
        g_SnowSpeedText[i] = ((speed >> shift) & 0xF) + SNOW_LARGE_ZERO;
    }
    for (i = SNOW_SPEED_DIGIT; i < SNOW_SPEED_DIGIT + 2; i++) {
        if (g_SnowSpeedText[i] != SNOW_LARGE_ZERO) {
            break;
        }
        g_SnowSpeedText[i] = '@';
    }
#ifdef RETAIL_PAL_DE
    SnowDrawText("GESCHWINDIGKEIT", x - 6, y, SNOW_HUD_COLOR);
#endif
    SnowDrawText(g_SnowSpeedText, x + SNOW_SPEED_X, y + SNOW_SPEED_Y, SNOW_HUD_COLOR);
}

// The lines of the menus. A run without a trial has no options, and the last ghost only comes after a fast time on
// the first course.
u8* g_SnowFinishTexts[2] = {TEXT_AGAIN, TEXT_EXIT};
u8* g_SnowPauseTexts[4] = {TEXT_OPTION, TEXT_CONTINUE, TEXT_RETRY, TEXT_EXIT};
u8* g_SnowGhostTexts[4] = {TEXT_OFF, TEXT_BOARD, TEXT_SLEIGH, "? ? ?"};
u8* g_SnowSurfaceTexts[2] = {TEXT_SNOW, TEXT_CHECKED};
u8* g_SnowOptionTexts[2] = {TEXT_GHOST, TEXT_SURFACE};

// The lines of a pause are around the middle of the screen, and the chosen one pulses twice as fast as at the goal.
#define PAUSE_MENU(count, width, texts) {0, -SNOW_MENU_LINE * (count) / 2, count, width, 1, texts}
SnowMenu g_SnowMenus[SNOW_MENU_COUNT] = {
    [SNOW_MENU_FINISH] = {0, 48, 2, SNOW_FINISH_WIDTH, 0, g_SnowFinishTexts},
    [SNOW_MENU_RUN] = PAUSE_MENU(3, SNOW_PAUSE_WIDTH, &g_SnowPauseTexts[1]),
    [SNOW_MENU_TRIAL] = PAUSE_MENU(4, SNOW_PAUSE_WIDTH, g_SnowPauseTexts),
    [SNOW_MENU_TWO_GHOSTS] = PAUSE_MENU(3, SNOW_GHOST_WIDTH, g_SnowGhostTexts),
    [SNOW_MENU_THREE_GHOSTS] = PAUSE_MENU(4, SNOW_GHOST_WIDTH, g_SnowGhostTexts),
    [SNOW_MENU_SURFACE] = PAUSE_MENU(2, SNOW_SURFACE_WIDTH, g_SnowSurfaceTexts),
    [SNOW_MENU_OPTIONS] = PAUSE_MENU(2, SNOW_OPTIONS_WIDTH, g_SnowOptionTexts),
};

void SnowDrawMenu(s32 id, s32 choice) {
    SnowMenu* menu = &g_SnowMenus[id];
    s32 x;
    s32 y;
    s32 i;
    s32 level;
    s32 chosen;

    // Here and below the compiler needs the counter with a sign, though only its lowest bits count.
    level = (s16)g_SnowFrameCounter << menu->pulse;
    level &= 0x1F;
    x = menu->x - (menu->width >> 1);
    y = menu->y;
    if (level > 16) {
        level = 32 - level;
    }
    level = level * 2 + 0x60;
    chosen = SNOW_GREY(level);
    for (i = 0; i < menu->count; i++, y += SNOW_MENU_LINE) {
        SnowDrawText(menu->items[i], x, y, i == choice ? chosen : SNOW_ITEM_COLOR);
    }
    SnowDrawText(">", x - 9, choice * SNOW_MENU_LINE + menu->y, chosen);
    SNOW_PANEL->x = -(menu->width + 32) / 2;
    SNOW_PANEL->y = menu->y - SNOW_MENU_TOP;
    SNOW_PANEL->width = menu->width + 32;
    SNOW_PANEL->height = menu->count * SNOW_MENU_LINE + SNOW_MENU_TOP + 2;
    SnowDrawPanel(SNOW_PANEL, 0x100, &g_SnowOt[1]);
}

// A sign and the mode that takes it from its texture page. The signs get lighter and darker again every 16 frames.
static inline void SnowDrawSign(u32 color, u32 xy, u32 uvClut, u32 wh) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;
    SnowDrawMode* mode;

    SNOW_SET_TAG(sprite, 4);
    sprite->colorCode = color | SNOW_CODE_SPRITE | SNOW_SEMI_TRANS;
    sprite->xy = xy;
    sprite->uvClut = uvClut;
    sprite->wh = wh;
    addPrim(&g_SnowOt[1], sprite);
    sprite++;
    mode = (SnowDrawMode*)sprite;
    SNOW_SET_TAG(mode, 1);
    mode->mode = SNOW_SIGN_MODE;
    addPrim(&g_SnowOt[1], mode);
    g_SnowPrim = (u8*)(mode + 1);
}

static inline u32 SnowSignColor(s32 frame) {
    s32 level = frame & 0xF;

    if (level > 8) {
        level = 16 - level;
    }
    level = level * 16 + 0x40;
    return SNOW_GREY(level);
}

void SnowDrawTimeAttackBanner(s32 frame) {
    frame = SnowSignColor(frame);
    SnowDrawSign(frame, SNOW_TIME_ATTACK_XY, SNOW_TIME_ATTACK_UV, SNOW_TIME_ATTACK_WH);
}

void SnowDrawCourseRecordBanner(s32 frame) {
    frame = SnowSignColor(frame);
    SnowDrawSign(frame, SNOW_COURSE_RECORD_XY, SNOW_COURSE_RECORD_UV, SNOW_COURSE_RECORD_WH);
}

void SnowDrawSpeedUpBanner(s32 frame) {
    frame = SnowSignColor(frame);
    SnowDrawSign(frame, SNOW_SPEED_UP_XY, SNOW_SPEED_UP_UV, SNOW_SPEED_UP_WH);
}

#include "rank_pictures.inc"

// The Japanese versions draw the picture in front of the score, the others behind it.
#ifdef SNOW_JAPAN
#define SNOW_RANK_LAYER 1
#else
#define SNOW_RANK_LAYER 2
#endif

void SnowDrawRankPicture(s32 rank) {
    SnowPicture* picture;
    SnowSprite* sprite;
    SnowDrawMode* mode;

    sprite = (SnowSprite*)g_SnowPrim;
    picture = &g_SnowRankPictures[rank];
    SNOW_SET_TAG(sprite, 4);
    sprite->colorCode = SNOW_SPRITE_RAW;
    sprite->xy = picture->xy;
    sprite->uvClut = picture->uvClut;
    sprite->wh = picture->wh;
    addPrim(&g_SnowOt[SNOW_RANK_LAYER], sprite);
    sprite++;
    mode = (SnowDrawMode*)sprite;
    SNOW_SET_TAG(mode, 1);
    mode->mode = picture->mode;
    addPrim(&g_SnowOt[SNOW_RANK_LAYER], mode);
    g_SnowPrim = (u8*)(mode + 1);
}

u8* g_SnowScoreNames[SNOW_SCORE_LINES] = {TEXT_TECHNIQUE, TEXT_TIME, TEXT_BALLOON, TEXT_TOTAL, TEXT_BEST};
// SnowDrawScore writes the points into these.
u8* g_SnowScoreTexts[SNOW_SCORE_LINES] = {"  0/30", "  1/30", "  2/40", "  3/#", "  4/#"};

// The Y of the lines of the score.
s16 g_SnowScoreLines[SNOW_SCORE_LINES] = {-48, -36, -24, -8, 8};

// SnowDrawRecords writes the letter of the course and the times into the first two.
u8 g_SnowRecordTitle[] = TEXT_RECORD;
u8 g_SnowRecordText[] = "00'00\"000";
u8 g_SnowNoRecordText[] = "--'--\"---";

// The points of the run. The lines appear one after the other.
void SnowDrawScore(SnowPanel* panel, s32 frame, OT_TYPE* ot) {
    s32 i;
    s32 level;
    s32 scale;
    s32 points;
    s32 digit;
    u8* text;

    if (frame >= 16) {
        panel->value = ((frame - 16) >> 4) + 1;
        if (panel->value > SNOW_SCORE_LINES) {
            panel->value = SNOW_SCORE_LINES;
        }
        for (i = 0; i < panel->value; i++) {
            text = g_SnowScoreTexts[i];
            if (i >= SNOW_SCORE_BEST) {
                points = g_SnowBestScores[g_SnowCourseChoice - 1];
            } else {
                points = g_SnowScore[i];
            }
            if (points >= 100) {
                *(u32*)text = 0x2F303031; // "100/"
            } else {
                text[0] = '@';
                digit = points / 10;
                if (digit) {
                    text[1] = digit + '0';
                } else {
                    text[1] = '@';
                }
                digit = points % 10;
                text[2] = digit + '0';
            }
        }
        for (i = 0; i < panel->value; i++) {
            if (i == SNOW_SCORE_TOTAL) {
                level = (s16)g_SnowFrameCounter;
                level &= 0x1F;
                if (level > 16) {
                    level = 32 - level;
                }
                level = level * 2 + 0x60;
                level = SNOW_GREY(level);
                panel->color = level;
            } else {
                panel->color = SNOW_TEXT_COLOR;
            }
            SnowDrawText(g_SnowScoreNames[i], -69, g_SnowScoreLines[i], panel->color);
            SnowDrawText(g_SnowScoreTexts[i], -7, g_SnowScoreLines[i], panel->color);
            SnowDrawText("PTS.", 44, g_SnowScoreLines[i], panel->color);
        }
    }
    scale = frame << 4;
    panel->x = -77;
    panel->y = -54;
    panel->width = 153;
    panel->height = 76;
    if (scale > 0x100) {
        scale = 0x100;
    }
    if (scale) {
        SnowDrawPanel(panel, scale, ot);
    }
}

u8* g_SnowRankNames[SNOW_RANKS] = TEXT_RANKS;

// The five best times of a course. The new one pulses.
void SnowDrawRecords(s32 course, s32 newRank, s32 frame) {
    s32 lines;
    s32 i;
    s32 level;
    s32 pulse;
    s32 color;
    SnowTime time;
    u8* text;

    lines = (frame - 16) >> 2;
    if (lines > SNOW_RANKS) {
        lines = SNOW_RANKS;
    }
    if (lines > 0) {
        level = (s16)g_SnowFrameCounter;
        level &= 0x1F;
        if (level > 16) {
            level = 32 - level;
        }
        level = level * 2 + 0x60;
        g_SnowRecordTitle[SNOW_TITLE_COURSE] = 'A' + course;
        pulse = SNOW_GREY(level);
        SnowDrawText(g_SnowRecordTitle, SNOW_TITLE_X, -58, SNOW_TEXT_COLOR);
        for (i = 0; i < lines; i++) {
            color = SNOW_TEXT_COLOR;
            if (i == newRank) {
                color = pulse;
            }
            SnowDrawText(g_SnowRankNames[i], SNOW_RANK_X, i * 14 - 42, color);
            time = g_SnowRecords[course][i];
            if (time.value) {
                SnowPutDigits(g_SnowRecordText, time.value, '0');
                text = g_SnowRecordText;
            } else {
                text = g_SnowNoRecordText;
            }
            SnowDrawText(text, SNOW_RECORD_X, i * 14 - 42, color);
        }
    }
    i = frame << 4;
    SNOW_PANEL->x = -SNOW_RECORDS_WIDTH / 2;
    SNOW_PANEL->y = -64;
    SNOW_PANEL->width = SNOW_RECORDS_WIDTH;
    SNOW_PANEL->height = 92;
    if (i > 0x100) {
        i = 0x100;
    }
    if (i) {
        SnowDrawPanel(SNOW_PANEL, i, &g_SnowOt[1]);
    }
}

#ifndef SNOW_PAL
// Left from the first release, which draws the records with it.
u8 g_SnowRecordDigitX[SNOW_TIME_DIGITS] = {60, 52, 44, 30, 22, 8, 0};
#endif

// The characters from 0x10 on. The European releases have accents from 0x28 on.
#define GLYPH(u, v, w, h) {UV_CLUT(u, v, SNOW_MENU_CLUT), SNOW_PAIR(w, h)}
#define NO_GLYPH GLYPH(0, 0, 0, 0)
SnowGlyph g_SnowGlyphs[] = {
    GLYPH(0, 0, 8, 11),     // large 0
    GLYPH(8, 0, 8, 11),     // large 1
    GLYPH(16, 0, 8, 11),    // large 2
    GLYPH(24, 0, 8, 11),    // large 3
    GLYPH(32, 0, 8, 11),    // large 4
    GLYPH(40, 0, 8, 11),    // large 5
    GLYPH(48, 0, 8, 11),    // large 6
    GLYPH(56, 0, 8, 11),    // large 7
    GLYPH(64, 0, 8, 11),    // large 8
    GLYPH(72, 0, 8, 11),    // large 9
    GLYPH(80, 0, 6, 5),     // minutes, for the large digits
    GLYPH(86, 0, 8, 5),     // seconds, for the large digits
#if defined(RETAIL_PAL_FR)
    GLYPH(0, 11, 41, 11),   // the word before the time
#elif defined(RETAIL_PAL_DE)
    GLYPH(0, 11, 31, 11),   // the word before the time
#elif defined(SNOW_SPANISH)
    GLYPH(0, 11, 45, 11),   // the word before the time
#else
    GLYPH(96, 0, 30, 11),   // the word before the time
#endif
#if defined(SNOW_TRANSLATED)
    GLYPH(98, 0, 30, 11),   // the unit of the speed
#else
    GLYPH(0, 11, 30, 11),   // the unit of the speed
#endif
    GLYPH(96, 11, 30, 9),   // the word before the best time
#if defined(SNOW_TRANSLATED)
    GLYPH(88, 40, 8, 7),    // no digit
#else
    GLYPH(72, 11, 8, 7),    // no digit
#endif
    NO_GLYPH,
    NO_GLYPH,
    GLYPH(102, 40, 8, 4),   // "
    GLYPH(82, 31, 18, 9),   // # is "100"
#if defined(RETAIL_PAL_FR)
    GLYPH(42, 11, 53, 11),  // the word before the speed
#elif defined(RETAIL_PAL_DE)
    NO_GLYPH,
#elif defined(SNOW_SPANISH)
    GLYPH(46, 11, 70, 11),  // the word before the speed
#elif defined(SNOW_PAL)
    GLYPH(30, 11, 36, 11),  // the word before the speed
#else
    GLYPH(30, 11, 38, 11),  // the word before the speed
#endif
    NO_GLYPH,
    NO_GLYPH,
    GLYPH(96, 40, 6, 4),    // '
#if defined(SNOW_PAL)
    GLYPH(110, 40, 6, 4),   // ( is an acute accent
    GLYPH(116, 40, 6, 4),   // ) is a grave accent
    GLYPH(122, 40, 6, 4),   // * is a circumflex
    GLYPH(110, 44, 6, 4),   // + is an umlaut
    GLYPH(122, 31, 4, 9),   // ,
#else
    NO_GLYPH,
    NO_GLYPH,
    NO_GLYPH,
    NO_GLYPH,
    NO_GLYPH,
#endif
#if defined(SNOW_TRANSLATED)
    GLYPH(88, 41, 8, 6),    // -
#elif defined(SNOW_PAL)
    GLYPH(88, 40, 8, 6),    // -
#else
    GLYPH(88, 40, 8, 9),    // -
#endif
    GLYPH(108, 31, 4, 9),   // .
    GLYPH(112, 31, 10, 9),  // /
    GLYPH(0, 40, 8, 9),     // 0
    GLYPH(8, 40, 8, 9),     // 1
    GLYPH(16, 40, 8, 9),    // 2
    GLYPH(24, 40, 8, 9),    // 3
    GLYPH(32, 40, 8, 9),    // 4
    GLYPH(40, 40, 8, 9),    // 5
    GLYPH(48, 40, 8, 9),    // 6
    GLYPH(56, 40, 8, 9),    // 7
    GLYPH(64, 40, 8, 9),    // 8
    GLYPH(72, 40, 8, 9),    // 9
    NO_GLYPH,
    NO_GLYPH,
    NO_GLYPH,
    NO_GLYPH,
    GLYPH(80, 40, 7, 9),    // >
    GLYPH(100, 31, 8, 9),   // ?
    GLYPH(120, 31, 8, 0),   // @ is a blank as wide as a digit
    GLYPH(0, 22, 8, 9),     // A
    GLYPH(8, 22, 8, 9),     // B
    GLYPH(16, 22, 8, 9),    // C
    GLYPH(24, 22, 8, 9),    // D
    GLYPH(32, 22, 7, 9),    // E
    GLYPH(39, 22, 7, 9),    // F
    GLYPH(46, 22, 8, 9),    // G
    GLYPH(54, 22, 8, 9),    // H
    GLYPH(62, 22, 6, 9),    // I
    GLYPH(68, 22, 8, 9),    // J
    GLYPH(76, 22, 8, 9),    // K
    GLYPH(84, 22, 7, 9),    // L
    GLYPH(92, 22, 9, 9),    // M
    GLYPH(102, 22, 8, 9),   // N
    GLYPH(110, 22, 8, 9),   // O
    GLYPH(118, 22, 8, 9),   // P
    GLYPH(0, 31, 8, 9),     // Q
    GLYPH(8, 31, 8, 9),     // R
    GLYPH(16, 31, 8, 9),    // S
    GLYPH(24, 31, 8, 9),    // T
    GLYPH(32, 31, 8, 9),    // U
    GLYPH(40, 31, 8, 9),    // V
    GLYPH(48, 31, 9, 9),    // W
    GLYPH(58, 31, 8, 9),    // X
    GLYPH(66, 31, 8, 9),    // Y
    GLYPH(74, 31, 8, 9),    // Z
};

#ifdef SNOW_PAL
#define SNOW_IS_ACCENT(c) ((c) >= '(' && (c) <= '+')

// The accents are glyphs of their own, drawn above the letter before them.
void SnowDrawText(u8* text, s32 x, s32 y, s32 color) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;
    SnowGlyph* glyph;
    u8 c;
    s32 left;
    s32 top;

    while ((c = *text++) != 0) {
        s32 code = c;

        if (code == ' ') {
            x += 4;
        } else {
            if (SNOW_IS_ACCENT(c)) {
                top = y - 3;
                left = x - ((u8)glyph->wh >> 1) - 2;
                glyph = SNOW_GLYPH(code);
            } else {
                left = x;
                glyph = SNOW_GLYPH(code);
                top = y;
                x = left + (u8)glyph->wh - 1;
            }
            SNOW_SET_TAG(sprite, 4);
            sprite->colorCode = color | SNOW_CODE_SPRITE;
            sprite->xy = SNOW_PAIR(left, top);
            sprite->uvClut = glyph->uvClut;
            sprite->wh = glyph->wh;
            addPrim(&g_SnowOt[1], sprite);
            sprite++;
        }
    }
    *(DR_MODE*)sprite = g_SnowHudMode;
    addPrim(&g_SnowOt[1], sprite);
    sprite = (SnowSprite*)((DR_MODE*)sprite + 1);
    g_SnowPrim = (u8*)sprite;
}
#else
void SnowDrawText(u8* text, s32 x, s32 y, s32 color) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;
    SnowGlyph* glyph;
    u8 c;
    u32 word; // one variable for two words keeps the first of them in the loop

    while ((c = *text++) != 0) {
        s32 code = c;

        if (code == ' ') {
            x += 4;
        } else {
            SNOW_SET_TAG(sprite, 4);
            glyph = SNOW_GLYPH(code);
            sprite->colorCode = color | SNOW_CODE_SPRITE;
            word = SNOW_PAIR(x, y);
            sprite->xy = word;
            sprite->uvClut = glyph->uvClut;
            sprite->wh = glyph->wh;
            addPrim(&g_SnowOt[1], sprite);
            sprite++;
            x = x + (u8)glyph->wh - 1;
        }
    }
    *(DR_MODE*)sprite = g_SnowHudMode;
    addPrim(&g_SnowOt[1], sprite);
    sprite = (SnowSprite*)((DR_MODE*)sprite + 1);
    g_SnowPrim = (u8*)sprite;
}
#endif
