//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "run.h"
#include "run_time.h"

// Before the first fork, because the balloons at the start of some later courses depend on the score.
#define SNOW_SCORE_SECTION 278

#define SNOW_TECH_MAX 30
#define SNOW_TIME_MAX 30
#define SNOW_BALLOON_MAX 40
#define SNOW_PAR_SECONDS 120

// Scores the run once, when the rider reaches that section.
void SnowScoreBeforeFork(void) {
    if (!g_SnowRunScored && g_SnowCurSec == SNOW_SCORE_SECTION) {
        SnowCalcRunScore();
    }
}

void SnowCalcRunScore(void) {
    s32 score;
    u32 packedTime;
    s32 seconds;
    s32 balloonPoints;

    score = SNOW_TECH_MAX - g_SnowCrashCount;
    if (score < 0) {
        score = 0;
    }
    g_SnowTechScore = score;

    packedTime = g_SnowRunTime.value;
    seconds = SNOW_SECONDS(packedTime);
    // Lose a point per complete pair of seconds over par. The timer
    // stores BCD digits and SNOW_SECONDS ignores the fractional digits.
    score = SNOW_TIME_MAX - ((seconds - SNOW_PAR_SECONDS) >> 1);
    if (score > SNOW_TIME_MAX) {
        score = SNOW_TIME_MAX;
    } else if (score < 0) {
        score = 0;
    }
    g_SnowTimeScore = score;

    balloonPoints = g_SnowBalloonCount;
    if (balloonPoints > SNOW_BALLOON_MAX) {
        balloonPoints = SNOW_BALLOON_MAX;
    }
    g_SnowBalloonScore = balloonPoints;
    g_SnowRunScored = 1;
    g_SnowRunScoredCopy = 1;
    g_SnowTotalScore = g_SnowTechScore + score + balloonPoints;
}
