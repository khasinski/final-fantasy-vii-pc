//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "menu.h"
#include "menu_layout.h"

#define SNOW_DIGIT_SIZE 0x000B0008
#define SNOW_SMALL_DIGIT_SIZE 0x00090008
#define SNOW_CLUT (SNOW_MENU_CLUT << 16)
#define SNOW_CURSOR (SNOW_CLUT | 0x2478)
#define SNOW_SCORE_COLOR 0x808080
#define SNOW_RECORD_COLOR 0x707070

void SnowDrawSprite(SnowSprite* sprite, u32 uv, u32 wh, u32 xy);
void SnowDrawPicture(u32 color, u32 xy, u32 uvClut, u32 wh);
void SnowDrawPictureAlone(u32 color, u32 xy, u32 uvClut, u32 wh);
void SnowDrawScoreLine(OT_TYPE* ot, u32* pictures, u32 points, u32 color);

// Adds the mode for the pictures before it. The last one added to an entry of the table is drawn first.
#define SNOW_END_TEXT(prim, ot)                                                                                        \
    *(DR_MODE*)(prim) = g_SnowHudMode;                                                                                 \
    addPrim(ot, prim);                                                                                                 \
    g_SnowPrim = (u8*)((DR_MODE*)(prim) + 1)

void SnowDrawTimes(SnowTime time, s16 x, s16 y) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;
    s32 xy;
    s32 i;
    s32 digits;

    xy = SNOW_PAIR(x, y);
    for (i = 0; i < 3; i++) {
        SnowDrawSprite(sprite++, g_SnowRunTimeUv[i], g_SnowRunTimeWh[i], xy + g_SnowTimeX[i]);
    }
    if (g_SnowCourseChoice) {
        for (i = 0, digits = time.value >> 4; i < SNOW_TIME_DIGITS; i++, digits >>= 4) {
            SnowDrawSprite(sprite++, (digits & 0xF) * 8, SNOW_DIGIT_SIZE, xy + g_SnowDigitX[i]);
        }
    } else {
        for (i = 0; i < SNOW_TIME_DIGITS; i++) {
            SnowDrawSprite(sprite++, 0x2470, SNOW_DIGIT_SIZE, xy + g_SnowDigitX[i]);
        }
    }
    xy = SNOW_PAIR(x, y + 14);
    for (i = 0; i < 3; i++) {
        SnowDrawSprite(sprite++, g_SnowBestTimeUv[i], g_SnowBestTimeWh[i], xy + g_SnowTimeX[i]);
    }
    if (g_SnowCourseChoice && (digits = g_SnowBestTimes[g_SnowCourseChoice - 1].value >> 4)) {
        for (i = 0; i < SNOW_TIME_DIGITS; i++, digits >>= 4) {
            SnowDrawSprite(sprite++, (digits & 0xF) * 8 | 0x7600, SNOW_SMALL_DIGIT_SIZE, xy + g_SnowDigitX[i]);
        }
    } else {
        for (i = 0; i < SNOW_TIME_DIGITS; i++) {
            SnowDrawSprite(sprite++, 0x7678, SNOW_SMALL_DIGIT_SIZE, xy + g_SnowDigitX[i]);
        }
    }
    SNOW_END_TEXT(sprite, &g_SnowOt[1]);
}

void SnowDrawSprite(SnowSprite* sprite, u32 uv, u32 wh, u32 xy) {
    SNOW_SET_TAG(sprite, 4);
    sprite->colorCode = SNOW_SPRITE_RAW;
    sprite->uvClut = uv | SNOW_CLUT;
    sprite->wh = wh;
    sprite->xy = xy;
    addPrim(&g_SnowOt[1], sprite);
}

// SnowDrawSprite for the speed. One of them for both gives other code.
static inline void SnowPutSprite(SnowSprite* prim, u32 xy, u32 wh, u16 uv) {
    SNOW_SET_TAG(prim, 4);
    prim->colorCode = SNOW_SPRITE_RAW;
    prim->xy = xy;
    prim->uvClut = uv | SNOW_CLUT;
    prim->wh = wh;
    addPrim(&g_SnowOt[1], prim);
}

// Three packed digits without the leading zeros, between the two parts of the label.
void SnowDrawSpeed(u16 speed, s16 x, s16 y) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;
    s32 xy;
    s16 shift;
    u16 started;
    s32 digit;

    xy = SNOW_PAIR(x, y);
    SnowPutSprite(sprite++, xy, 0x000B0026, 0xC40);
    xy += 38;
    started = 0;
    for (shift = 8; shift > 0; shift -= 4) {
        digit = (speed >> shift) & 0xF;
        if (started || digit) {
            SnowPutSprite(sprite++, xy, SNOW_DIGIT_SIZE, digit * 8);
            started = 1;
        }
        xy += 8;
    }
    SnowPutSprite(sprite++, xy, SNOW_DIGIT_SIZE, (speed & 0xF) * 8);
    SnowPutSprite(sprite++, xy + 10, 0x000B001E, 0xC00);
    SNOW_END_TEXT(sprite, &g_SnowOt[1]);
}

static inline void SnowDrawItems(SnowMenuItem* items, s32 count, s16 choice, u32 chosen) {
    SnowMenuItem* item;
    s32 i;
    u32 color;

    for (i = 0, item = items; i < count; i++, item++) {
        color = SNOW_ITEM_COLOR;
        if (i == choice) {
            color = chosen;
        }
        SnowDrawPicture(color, item->xy, item->uvClut, item->wh);
    }
}

#define SNOW_DRAW_MENU_PANEL(left, top, w, h)                                                                          \
    SNOW_PANEL->x = left;                                                                                              \
    SNOW_PANEL->y = top;                                                                                               \
    SNOW_PANEL->width = w;                                                                                             \
    SNOW_PANEL->height = h;                                                                                            \
    SnowDrawPanel(SNOW_PANEL, 0x100, &g_SnowOt[1])

void SnowDrawFinishMenu(s16 choice) {
    u32 level;

    level = g_SnowFrameCounter & 0x1F;
    if (level > 16) {
        level = 32 - level;
    }
    level = level * 2 + 0x60;
    level = SNOW_GREY(level);
    SnowDrawItems(g_SnowFinishItems, LEN(g_SnowFinishItems), choice, level);
    SnowDrawPicture(level, SNOW_PAIR(-32, choice * 16 + 48), SNOW_CURSOR, SNOW_DIGIT_SIZE);
    SNOW_DRAW_MENU_PANEL(-38, 42, 76, 40);
}

// The menus of a pause pulse twice as fast as the one at the goal.
#define SNOW_DRAW_PAUSE_MENU(items, choice, left, top, w)                                                              \
    {                                                                                                                  \
        u32 level;                                                                                                     \
                                                                                                                       \
        level = g_SnowFrameCounter & 0xF;                                                                              \
        if (level > 8) {                                                                                               \
            level = 16 - level;                                                                                        \
        }                                                                                                              \
        level = level * 4 + 0x60;                                                                                      \
        level = SNOW_GREY(level);                                                                                      \
        SnowDrawItems(items, LEN(items), choice, level);                                                               \
        SnowDrawPicture(level, SNOW_PAIR((left) + 6, choice * 16 + (top) + 7), SNOW_CURSOR, SNOW_DIGIT_SIZE);          \
        SNOW_DRAW_MENU_PANEL(left, top, w, LEN(items) * 16 + 8);                                                       \
    }

void SnowDrawRunMenu(s16 choice) { SNOW_DRAW_PAUSE_MENU(g_SnowRunItems, choice, -43, -30, 86); }

void SnowDrawTrialMenu(s16 choice) { SNOW_DRAW_PAUSE_MENU(g_SnowTrialItems, choice, -48, -38, 96); }

void SnowDrawGhostMenu(s16 choice) { SNOW_DRAW_PAUSE_MENU(g_SnowGhostItems, choice, -43, -30, 86); }

// A sign and the mode that takes it from its texture page. The signs get lighter and darker again every 16 frames.
#define SNOW_DRAW_SIGN(frame, position, texture, size)                                                                 \
    {                                                                                                                  \
        SnowSprite* sprite;                                                                                            \
        SnowDrawMode* mode;                                                                                            \
        u32 level = (frame) & 0xF;                                                                                     \
                                                                                                                       \
        if (level > 8) {                                                                                               \
            level = 16 - level;                                                                                        \
        }                                                                                                              \
        level = level * 16 + 0x40;                                                                                     \
        level = SNOW_GREY(level);                                                                                      \
        sprite = (SnowSprite*)g_SnowPrim;                                                                              \
        SNOW_SET_TAG(sprite, 4);                                                                                       \
        sprite->colorCode = level | SNOW_CODE_SPRITE | SNOW_SEMI_TRANS;                                                \
        sprite->xy = position;                                                                                         \
        sprite->uvClut = texture;                                                                                      \
        sprite->wh = size;                                                                                             \
        addPrim(&g_SnowOt[1], sprite);                                                                                 \
        sprite++;                                                                                                      \
        mode = (SnowDrawMode*)sprite;                                                                                  \
        SNOW_SET_TAG(mode, 1);                                                                                         \
        mode->mode = SNOW_SIGN_MODE;                                                                                   \
        addPrim(&g_SnowOt[1], mode);                                                                                   \
        g_SnowPrim = (u8*)(mode + 1);                                                                                  \
    }

void SnowDrawTimeAttackBanner(s32 frame) {
    SNOW_DRAW_SIGN(frame, SNOW_TIME_ATTACK_XY, SNOW_TIME_ATTACK_UV, SNOW_TIME_ATTACK_WH);
}

void SnowDrawCourseRecordBanner(s32 frame) {
    SNOW_DRAW_SIGN(frame, SNOW_COURSE_RECORD_XY, SNOW_COURSE_RECORD_UV, SNOW_COURSE_RECORD_WH);
}

void SnowDrawSpeedUpBanner(s32 frame) { SNOW_DRAW_SIGN(frame, SNOW_SPEED_UP_XY, SNOW_SPEED_UP_UV, SNOW_SPEED_UP_WH); }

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
    addPrim(&g_SnowOt[1], sprite);
    sprite++;
    mode = (SnowDrawMode*)sprite;
    SNOW_SET_TAG(mode, 1);
    mode->mode = picture->mode;
    addPrim(&g_SnowOt[1], mode);
    g_SnowPrim = (u8*)(mode + 1);
}

// Darkens the whole screen. Nothing calls it.
void SnowDrawShade(OT_TYPE* ot) {
    SnowRect* rect = (SnowRect*)g_SnowPrim;

    SNOW_SET_TAG(rect, 3);
    rect->colorCode = SNOW_CODE_TILE_SEMI_TRANS;
    rect->xy = SNOW_SCREEN_XY;
    rect->wh = SNOW_SCREEN_WH;
    addPrim(ot, rect);
    rect++;
    *(DR_MODE*)rect = g_SnowHudMode;
    addPrim(ot, rect);
    rect = (SnowRect*)((DR_MODE*)rect + 1);
    g_SnowPrim = (u8*)rect;
}

// The points of the run. The lines appear one after the other.
void SnowDrawScore(SnowPanel* panel, s32 frame, OT_TYPE* ot) {
    s32 scale;

    if (frame >= 16) {
        panel->value = ((frame - 16) >> 4) + 1;
        if (panel->value > SNOW_SCORE_LINES) {
            panel->value = SNOW_SCORE_LINES;
        }
        for (panel->color = 0; panel->color < panel->value; panel->color++) {
            SnowDrawScoreLine(ot, g_SnowScoreLabels[panel->color],
                              panel->color == SNOW_SCORE_BEST ? g_SnowBestScores[g_SnowCourseChoice - 1]
                                                              : g_SnowScore[panel->color],
                              SNOW_SCORE_COLOR);
        }
    }
    scale = frame << 4;
    panel->x = -79;
    panel->y = -62;
    panel->width = 159;
    panel->height = 86;
    if (scale > 0x100) {
        scale = 0x100;
    }
    if (scale) {
        SnowDrawPanel(panel, scale, ot);
    }
    {
        DR_MODE* mode = (DR_MODE*)g_SnowPrim;

        SNOW_END_TEXT(mode, ot);
    }
}

typedef union {
    u32 word;
    DVECTOR point;
} SnowScreenXY;

void SnowDrawScoreLine(OT_TYPE* ot, u32* pictures, u32 points, u32 color) {
    SnowSprite* sprite;
    s32 i;
    u32 digit;
    SnowScreenXY xy;
    u8 leading;

    sprite = (SnowSprite*)g_SnowPrim;
    color |= SNOW_CODE_SPRITE;
    for (i = 0; i < 4; i += 3) {
        SNOW_SET_TAG(sprite, 4);
        sprite->colorCode = color;
        sprite->xy = pictures[i];
        sprite->uvClut = pictures[i + 1];
        sprite->wh = pictures[i + 2];
        addPrim(ot, sprite);
        sprite++;
    }
    points = SnowToBcd(points);
    leading = 1;
    xy.word = pictures[0];
    xy.point.vx += 70;
    for (i = 8; i >= 0; i -= 4, xy.point.vx += 8) {
        digit = (points >> i) & 0xF;
        if (digit || !leading || i == 0) {
            SNOW_SET_TAG(sprite, 4);
            sprite->colorCode = color;
            sprite->xy = xy.word;
            sprite->uvClut = (digit * 8 + 0x80) | SNOW_CLUT;
            sprite->wh = SNOW_DIGIT_SIZE;
            addPrim(ot, sprite);
            sprite++;
            leading = 0;
        }
    }
    xy.word = pictures[0];
    xy.point.vx += 121;
    SNOW_SET_TAG(sprite, 4);
    sprite->colorCode = color;
    sprite->xy = xy.word;
    sprite->uvClut = SNOW_CLUT | 0xC20;
    sprite->wh = 0x000B001A;
    addPrim(ot, sprite);
    g_SnowPrim = (u8*)(sprite + 1);
}

static inline void SnowPutPicture(SnowSprite* sprite, u32 color, u32 xy, u32 uvClut, u32 wh) {
    SNOW_SET_TAG(sprite, 4);
    sprite->colorCode = color | SNOW_CODE_SPRITE;
    sprite->xy = xy;
    sprite->uvClut = uvClut;
    sprite->wh = wh;
    addPrim(&g_SnowOt[1], sprite);
}

void SnowDrawPicture(u32 color, u32 xy, u32 uvClut, u32 wh) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;

    SnowPutPicture(sprite, color, xy, uvClut, wh);
    sprite++;
    *(DR_MODE*)sprite = g_SnowHudMode;
    addPrim(&g_SnowOt[1], sprite);
    sprite = (SnowSprite*)((DR_MODE*)sprite + 1);
    g_SnowPrim = (u8*)sprite;
}

// The five best times of a course. The new one pulses.
void SnowDrawRecords(s32 course, s32 newRank, s32 frame) {
    s32 lines;
    s32 i;
    s32 j;
    s32 level;
    u32 color;
    u32 y;
    u32 digits;

    lines = (frame - 16) >> 2;
    if (lines > SNOW_RANKS) {
        lines = SNOW_RANKS;
    }
    if (lines > 0) {
        level = g_SnowFrameCounter & 0x1F;
        if (level > 16) {
            level = 32 - level;
        }
        level = level * 2 + 0x60;
        level = SNOW_GREY(level);
        SnowDrawPictureAlone(SNOW_RECORD_COLOR, SNOW_PAIR(-50, -58), SNOW_CLUT | 0xC80, 0x0009002A);
        SnowDrawPictureAlone(SNOW_RECORD_COLOR, SNOW_PAIR(-4, -58), (course * 8 + 212) | (SNOW_CLUT | 0xC00),
                             SNOW_SMALL_DIGIT_SIZE);
        SnowDrawPictureAlone(SNOW_RECORD_COLOR, SNOW_PAIR(8, -58), SNOW_CLUT | 0xCAA, 0x0009002A);
        for (i = 0; i < lines; i++) {
            y = (i * 14 - 42) << 16;
            color = SNOW_RECORD_COLOR;
            digits = g_SnowRecords[course][i].value >> 4;
            if (i == newRank) {
                color = level;
            }
            if (digits) {
                for (j = 0; j < SNOW_TIME_DIGITS; j++, digits >>= 4) {
                    SnowDrawPictureAlone(color, y | (u16)(g_SnowRecordDigitX[j] - 18),
                                         (digits & 0xF) * 8 | (SNOW_CLUT | 0x7600), SNOW_SMALL_DIGIT_SIZE);
                }
            } else {
                for (j = 0; j < SNOW_TIME_DIGITS; j++) {
                    SnowDrawPictureAlone(color, y | (u16)(g_SnowRecordDigitX[j] - 18), SNOW_CLUT | 0x7678,
                                         SNOW_SMALL_DIGIT_SIZE);
                }
            }
            SnowDrawPictureAlone(color, y | (u16)-50, (i * 24 + 0x80) | (SNOW_CLUT | 0x1500), 0x00090018);
            SnowDrawPictureAlone(color, y | (u16)-2, SNOW_CLUT | 0x7650, 0x00090004);
            SnowDrawPictureAlone(color, y | 20, SNOW_CLUT | 0x7654, 0x00090006);
        }
    }
    SNOW_PANEL->x = -60;
    SNOW_PANEL->y = -64;
    SNOW_PANEL->width = 120;
    SNOW_PANEL->height = 92;
    i = frame << 4;
    if (i > 0x100) {
        i = 0x100;
    }
    if (i) {
        SnowDrawPanel(SNOW_PANEL, i, &g_SnowOt[1]);
    }
    {
        DR_MODE* mode = (DR_MODE*)g_SnowPrim;

        SNOW_END_TEXT(mode, &g_SnowOt[1]);
    }
}

// Leaves the mode to the caller.
void SnowDrawPictureAlone(u32 color, u32 xy, u32 uvClut, u32 wh) {
    SnowSprite* sprite = (SnowSprite*)g_SnowPrim;

    SnowPutPicture(sprite, color, xy, uvClut, wh);
    g_SnowPrim = (u8*)(sprite + 1);
}
