#ifndef RETAIL_SNOW_RECORDS_H
#define RETAIL_SNOW_RECORDS_H

#include <game.h>
#include "../snobo/run_time.h"

// The lines of the score. The best one so far comes after them on the screen.
enum {
    SNOW_SCORE_TECHNIQUE,
    SNOW_SCORE_TIME,
    SNOW_SCORE_BALLOONS,
    SNOW_SCORE_TOTAL,
    SNOW_SCORE_COUNT,
    SNOW_SCORE_BEST = SNOW_SCORE_COUNT,
    SNOW_SCORE_LINES
};

s16 g_SnowScore[SNOW_SCORE_COUNT];

#define SNOW_COURSES 3
#define SNOW_RANKS 5 // places in the list of the best times

// The points that open the next course. On the last course they bring the balloon that starts a time trial.
#define SNOW_OPENING_SCORE 70

// The part of the save map that keeps the records of the snowboard game: memory_bank_3 from 0x70.
typedef struct {
    /* 0x00 */ u8 times[SNOW_COURSES][4];
    /* 0x0C */ u8 scores[SNOW_COURSES];
    /* 0x0F */ u8 rider; // number of the character who rides
} SnowSavedRecords;

#define g_SnowSavedRecords (*(SnowSavedRecords*)&Savemap.memory_bank_3[0x70])

// Of every course. The records begin with the best time, 0 stands for an empty place.
u8 g_SnowBestScores[SNOW_COURSES];
SnowTime g_SnowBestTimes[SNOW_COURSES];
SnowTime g_SnowRecords[SNOW_COURSES][SNOW_RANKS];

void SnowLoadRecords(void);
void SnowStoreRecords(void);
s32 SnowRecordTrial(void);
void SnowRecordRun(void);

#endif
