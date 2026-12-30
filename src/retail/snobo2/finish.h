#ifndef RETAIL_SNOW_FINISH_H
#define RETAIL_SNOW_FINISH_H

#include <common.h>
#include <common.h>

typedef struct {
    /* 0x00 */ s32 timer;     // of every state, also before the run
    /* 0x04 */ s32 newRecord; // a trial has beaten an earlier best time
    /* 0x08 */ s32 choice;    // 0 to go again, 1 to leave
    /* 0x0C */ s32 bannerFrame;
    /* 0x10 */ s32 newRank; // place of the trial in the list of the best times, SNOW_RANKS for none
    /* 0x14 */ s32 rank;    // the picture from SnowGetRank
    /* 0x18 */ u32 held;    // the buttons, kept from the rider
    /* 0x1C */ u32 pressed;
} SnowFinish;

SnowFinish g_SnowFinish;
u8 g_SnowRunEnded; // the rider has passed the goal

void SnowRunFrameFinish(void);
void SnowFinishRunTime(void);
s32 SnowGetRank(void);
void SnowMainRestart(void);

void SnowDrawCourseRecordBanner(s32 frame);
void SnowDrawFadeToBlack(s32 level, OT_TYPE* ot);
void SnowStartFadeOut(void);

#endif
