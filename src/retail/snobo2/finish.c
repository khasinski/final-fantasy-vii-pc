//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include <game.h>
#include <akao.h>
#include "../snobo/region.h"
#include "../snobo/run_time.h"
#include "../snobo/run.h"
#include "finish.h"
#include "ghost.h"
#include "menu.h"
#include "records.h"
#include <libgpu.h>

// Four seconds from the goal.
#ifdef SNOW_PAL
#define SNOW_FINISH_FRAMES 200
#else
#define SNOW_FINISH_FRAMES 240
#endif

#define SNOW_PAD_CONFIRM (SNOW_PAD_START | SNOW_PAD_CROSS | SNOW_PAD_CIRCLE)
#define SNOW_SFX_NEW_RECORD 0x1B9

#ifdef RETAIL_JP
// Rank zero beats the best time, including the time loaded from the save. An empty slot accepts any rank.
#define SNOW_REPLACE_GHOST() (!g_SnowFinish.newRank || !SNOW_COURSE_GHOST.valid)
#else
// Later releases race the fastest recording in this session independently of the records table.
#define SNOW_REPLACE_GHOST() (g_SnowRunTime.value < SNOW_COURSE_GHOST.time.value)
#define SnowDrawFinishMenu(choice) SnowDrawMenu(SNOW_MENU_FINISH, choice)
#endif

void SnowMainScore(void);
void SnowMainRecords(void);
void SnowMainMenu(void);

void SnowMainFinish(void) {
    if (g_SnowFinish.newRecord != 0) {
        SnowDrawCourseRecordBanner(g_SnowFinish.bannerFrame++);
    }

    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowRunFrameFinish();

    if (g_SnowFinish.timer++ > SNOW_FINISH_FRAMES) {
        g_SnowFinish.timer = 0;
        if (g_SnowTimeTrial != 0) {
            g_SnowFinish.newRank = SnowRecordTrial();
        } else {
            SnowRecordRun();
        }
        g_SnowMainState = (g_SnowTimeTrial != 0) ? SnowMainRecords : SnowMainScore;
    }
}

// Shows the points of the run. The rider cheers, is glad, does not care, is sad or gets angry.
void SnowMainScore(void) {
    SnowDrawScore(SNOW_PANEL, g_SnowFinish.timer, &g_SnowOt[1]);
    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowRunFrameFinish();
    if (g_SnowFinish.timer++ >= 80) {
        g_SnowRider.state.value =
            g_SnowScore[SNOW_SCORE_TOTAL] < 100
                ? (g_SnowScore[SNOW_SCORE_TOTAL] < SNOW_OPENING_SCORE
                       ? (g_SnowScore[SNOW_SCORE_TOTAL] < 50
                              ? (g_SnowScore[SNOW_SCORE_TOTAL] >= 30 ? SNOW_STATE_SAD : SNOW_STATE_ANGRY)
                              : SNOW_STATE_STAND)
                       : SNOW_STATE_GLAD)
                : SNOW_STATE_CHEER;
        g_SnowFinish.choice = 0;
        g_SnowFinish.rank = SnowGetRank();
        g_SnowMainState = SnowMainMenu;
    }
}

// Shows the records of a trial.
void SnowMainRecords(void) {
    SnowDrawRecords(g_SnowCourseChoice - 1, g_SnowFinish.newRank, g_SnowFinish.timer);
    if (g_SnowFinish.newRecord && g_SnowFinish.timer == 0) {
        SnowPlaySfx(4, SNOW_SFX_NEW_RECORD, AKAO_VOL_MAX);
    }
    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowRunFrameFinish();
    if (++g_SnowFinish.timer > 36) {
        s32 state;

        if (!g_SnowFinish.newRecord) {
            s32 time = g_SnowScore[SNOW_SCORE_TIME];

            if (time < 30) {
                if (time >= 15) {
                    state = SNOW_STATE_SAD;
                } else {
                    state = SNOW_STATE_ANGRY;
                }
            } else {
                state = SNOW_STATE_STAND;
            }
        } else {
            state = SNOW_STATE_GLAD;
        }
        g_AkaoCmd.opcode = AKAO_SLIDE_VOL_BALANCE_SLOT3;
        g_SnowRider.state.value = state;
        g_AkaoCmd.params[0] = 300;
        g_AkaoCmd.params[1] = 0;
        AkaoExec();
        g_SnowFinish.choice = 0;
        g_SnowFinish.rank = SnowGetRank();
        g_SnowMainState = SnowMainMenu;
    }
}

// Lets the player choose to go again or to leave.
void SnowMainMenu(void) {
    if (g_SnowFinish.choice) {
        if (g_SnowPressedButtons & SNOW_PAD_UP) {
            g_SnowFinish.choice = 0;
        }
    } else if (g_SnowPressedButtons & SNOW_PAD_DOWN) {
        g_SnowFinish.choice = 1;
    }
    SnowDrawFinishMenu(g_SnowFinish.choice);
    SnowDrawRankPicture(g_SnowFinish.rank);
    if (g_SnowTimeTrial) {
        SnowDrawRecords(g_SnowCourseChoice - 1, g_SnowFinish.newRank, g_SnowFinish.timer);
    } else {
        SnowDrawScore(SNOW_PANEL, g_SnowFinish.timer, &g_SnowOt[1]);
    }
    // The rider doesn't see the buttons.
    g_SnowFinish.held = g_SnowButtons;
    g_SnowFinish.pressed = g_SnowPressedButtons;
    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowRunFrameFinish();
    g_SnowPressedButtons = g_SnowFinish.pressed;
    g_SnowButtons = g_SnowFinish.held;
    if (g_SnowPressedButtons & SNOW_PAD_CONFIRM) {
        g_SnowFinish.timer = 0;
        g_SnowMainState = g_SnowFinish.choice ? SnowMainLeave : SnowMainFadeToRestart;
    }
}

void SnowMainFadeToRestart(void) {
    if (g_SnowFinish.timer == 0) {
        SnowStartFadeOut();
    }
    g_SnowFinish.timer += 8;
    if (g_SnowFinish.timer < 0x100) {
        SnowDrawFadeToWhite(g_SnowFinish.timer, g_SnowOt);
        g_SnowPressedButtons = 0;
        g_SnowButtons = 0;
        g_SnowRunActive = 0;
        SnowRunFrameActive();
    } else {
        // A full buffer disqualifies the run, even if the last recorded frame was enough to reach the goal.
        if (g_SnowRunEnded != 0 && g_SnowTimeTrial != 0 && SNOW_RECORDING.frame < SNOW_GHOST_FRAMES &&
            SNOW_REPLACE_GHOST()) {
            SnowSaveGhost();
        }
        SnowFillScreen(0xFFFFFF, g_SnowOt);
        g_SnowMainState = SnowMainRestart;
    }
}

void SnowMainLeave(void) {
    if (g_SnowFinish.timer == 0) {
        SnowStartFadeOut();
    }
    g_SnowFinish.timer += 8;
    if (g_SnowFinish.timer < 0x100) {
        SnowDrawFadeToBlack(g_SnowFinish.timer, g_SnowOt);
        g_SnowPressedButtons = 0;
        g_SnowButtons = 0;
        g_SnowRunActive = 0;
        SnowRunFrameActive();
    } else {
        SnowFillScreen(0, g_SnowOt);
        g_SnowRunning = 0;
    }
}
