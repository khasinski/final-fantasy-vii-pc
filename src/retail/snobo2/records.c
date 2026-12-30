//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include "../snobo/run_time.h"
#include "../snobo/snow.h"
#include "records.h"

void SnowLoadRecords(void) {
    SnowTime time;
    s32 course;
    s32 rank;
    SnowSavedRecords* saved = &g_SnowSavedRecords;

    for (course = 0; course < SNOW_COURSES; course++) {
        time.bytes.byte0 = saved->times[course][0];
        time.bytes.byte1 = saved->times[course][1];
        time.bytes.byte2 = saved->times[course][2];
        time.bytes.byte3 = saved->times[course][3];
        g_SnowBestTimes[course] = time;
        g_SnowBestScores[course] = *(saved->scores + course); // an index adds the two in another order
    }
    for (course = 0; course < SNOW_COURSES; course++) {
        g_SnowRecords[course][0] = g_SnowBestTimes[course];
        for (rank = 1; rank < SNOW_RANKS; rank++) {
            g_SnowRecords[course][rank].value = 0;
        }
    }
}

void SnowStoreRecords(void) {
    SnowTime time;
    s32 course;
    SnowSavedRecords* saved = &g_SnowSavedRecords;

    for (course = 0; course < SNOW_COURSES; course++) {
        time = g_SnowBestTimes[course];
        saved->times[course][0] = time.bytes.byte0;
        saved->times[course][1] = time.bytes.byte1;
        saved->times[course][2] = time.bytes.byte2;
        saved->times[course][3] = time.bytes.byte3;
        *(saved->scores + course) = g_SnowBestScores[course]; // see SnowLoadRecords
    }
}

// Keeps the best time and the best points of a run that is no trial.
void SnowRecordRun(void) {
    s32 course = g_SnowCourseChoice - 1;

    if (g_SnowBestTimes[course].value == 0 || g_SnowRunTime.value < g_SnowBestTimes[course].value) {
        g_SnowBestTimes[course].value = g_SnowRunTime.value;
    }
    if (g_SnowBestScores[course] < g_SnowScore[SNOW_SCORE_TOTAL]) {
        g_SnowBestScores[course] = g_SnowScore[SNOW_SCORE_TOTAL];
    }
}

// Puts the time of a trial among the best ones. Returns its place from 0, or SNOW_RANKS if it is slower than all.
s32 SnowRecordTrial(void) {
    s32 rank;
    s32 i;
    u32 time = g_SnowRunTime.value;
    SnowTime* times = g_SnowRecords[g_SnowCourseChoice - 1];

    for (rank = 0; rank < SNOW_RANKS; rank++) {
        if (times[rank].value == 0 || time < times[rank].value) {
            break;
        }
    }
    if (rank < SNOW_RANKS) {
        for (i = SNOW_RANKS - 2; i >= rank; i--) {
            times[i + 1] = times[i];
        }
        times[rank].value = time;
        if (rank == 0) {
            g_SnowBestTimes[g_SnowCourseChoice - 1].value = time;
        }
    }
    return rank;
}
