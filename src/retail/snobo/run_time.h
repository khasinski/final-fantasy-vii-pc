#ifndef RETAIL_SNOW_RUN_TIME_H
#define RETAIL_SNOW_RUN_TIME_H

#include <common.h>
#include "region.h"

// Decimal digits of the time of a run, from 100 microseconds up.
typedef struct {
    u32 tenThousandths : 4;
    u32 thousandths : 4;
    u32 hundredths : 4;
    u32 tenths : 4;
    u32 seconds : 4;
    u32 tensOfSeconds : 4;
    u32 minutes : 4;
    u32 tensOfMinutes : 4;
} SnowTimeDigits;

// The bytes in which the save map keeps a time.
typedef struct {
    u32 byte0 : 8;
    u32 byte1 : 8;
    u32 byte2 : 8;
    u32 byte3 : 8;
} SnowTimeBytes;

typedef union {
    SnowTimeDigits digits;
    SnowTimeBytes bytes;
    u32 value;
} SnowTime;

SnowTime g_SnowRunTime;
SnowTime g_SnowPreviousRunTime;

// The whole seconds of a time that was read as a word. The original takes the tens of minutes for hours.
#define SNOW_SECONDS(time)                                                                                             \
    ((((time) >> 16) & 0xF) + (((time) >> 20) & 0xF) * 10 + (((time) >> 24) & 0xF) * 60 + ((time) >> 28) * 3600)

#if defined(SNOW_PAL) || defined(SNOW_SECOND_COURSE)
SnowTime SnowTickTimer(SnowTime time, u16 step);
#else
SnowTime SnowTickTimer(SnowTime time);
#endif

#ifdef SNOW_SECOND_COURSE
void SnowDrawTimes(SnowTime time, s16 x, s16 y);
void SnowDrawSpeed(u16 speed, s16 x, s16 y);
void SnowUpdateMusicTempo(void);
#else
void SnowDrawTimer(SnowTime time, s32 x, s32 y);
void SnowDrawSpeed(u16 speed, s32 x, s32 y);
void SnowDrawPauseSign(void);
#endif

#endif
