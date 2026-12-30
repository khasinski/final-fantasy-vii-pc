#ifndef RETAIL_SNOW_MENU_H
#define RETAIL_SNOW_MENU_H

#define SNOW_SECOND_COURSE
#include "menu_ids.h"
#include "records.h"
#include "finish.h"
#include "../snobo/snow.h"
#include "../snobo/prims.h"
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ u32 xy[4];
    /* 0x18 */ u32 end;
} SnowOutline;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ u32 xy;
} SnowDot;

typedef struct {
    /* 0x00 */ u32 uvClut;
    /* 0x04 */ s32 wh;
} SnowGlyph;

typedef struct {
    /* 0x00 */ u32 xy;
    /* 0x04 */ u32 uvClut;
    /* 0x08 */ u32 wh;
    /* 0x0C */ u32 mode;
} SnowPicture;

typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 width; // of the texts, the panel is 32 wider
    /* 0x08 */ s16 pulse; // the chosen line pulses in 32 frames, 1 for twice as fast
    /* 0x0C */ u8** items;
} SnowMenu;

// The first release has its texts as pictures.
typedef struct {
    /* 0x00 */ u32 xy;
    /* 0x04 */ u32 uvClut;
    /* 0x08 */ u32 wh;
} SnowMenuItem;

// Work area in the scratchpad.
typedef struct {
    /* 0x00 */ s32 value; // the color of the frame, or the number of lines
    /* 0x04 */ s32 color; // of a line of the score, or its number in the first release
    /* 0x08 */ u8 pad08[0x78];
    /* 0x80 */ s16 x;
    /* 0x82 */ s16 y;
    /* 0x84 */ s16 width;
    /* 0x86 */ s16 height;
    /* 0x88 */ DVECTOR points[4];
} SnowPanel;

#define SNOW_PANEL ((SnowPanel*)SNOW_SCRATCH)
#define SNOW_TEXT_COLOR 0x787878
#define SNOW_ITEM_COLOR 0x505050 // a line of a menu that is not the chosen one
#define SNOW_GREY(level) ((level) | (((level) << 16) | ((level) << 8)))

#define SNOW_MENU_CLUT 0x7840
// Two of the signs that appear in a run, packed with their CLUTs.
#define SNOW_TIME_ATTACK_UV 0x79C00000
#define SNOW_SPEED_UP_UV 0x7A408000
#define SNOW_TIME_DIGITS 7 // of a time on the screen, up to the thousandths

extern SnowPicture g_SnowRankPictures[];

void SnowDrawPanel(SnowPanel* panel, s32 scale, OT_TYPE* ot);

void SnowDrawScore(SnowPanel* panel, s32 frame, OT_TYPE* ot);
void SnowDrawRecords(s32 course, s32 newRank, s32 frame);
void SnowDrawRankPicture(s32 rank);
void SnowDrawTimeAttackBanner(s32 frame);
void SnowDrawSpeedUpBanner(s32 frame);

#ifdef RETAIL_JP
// Only the first Japanese release draws its menu choices from pictures.
void SnowDrawFinishMenu(s16 choice);
void SnowDrawRunMenu(s16 choice);
void SnowDrawTrialMenu(s16 choice);
void SnowDrawGhostMenu(s16 choice);

extern s16 g_SnowDigitX[SNOW_TIME_DIGITS];
extern u16 g_SnowRunTimeUv[3];
extern u32 g_SnowRunTimeWh[3];
extern u16 g_SnowTimeX[3];
extern u16 g_SnowBestTimeUv[3];
extern u32 g_SnowBestTimeWh[3];
extern SnowMenuItem g_SnowFinishItems[2];
extern SnowMenuItem g_SnowRunItems[3];
extern SnowMenuItem g_SnowTrialItems[4];
extern SnowMenuItem g_SnowGhostItems[3];
extern u32 g_SnowScoreLabels[SNOW_SCORE_LINES][6]; // a name and the most points: XY, UV with the CLUT, size
extern u8 g_SnowRecordDigitX[SNOW_TIME_DIGITS];
#endif

#endif
