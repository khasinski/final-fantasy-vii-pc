//! PSYQ=3.6 CC1=2.6.3 COMM=true
// SNOBO2 has its own copy of most code of SNOBO. The small files of this folder compile the file of the same name in
// ../snobo again, and this name chooses what differs in the game of the Gold Saucer.
#define SNOW_SECOND_COURSE
#include <game.h>
#include <akao.h>
#include "../snobo/region.h"
#include "../snobo/run.h"
#include "../snobo/run_time.h"
#include "../snobo/tmd.h"
#include "finish.h"
#include "ghost.h"
#include "menu.h"
#include "records.h"

#ifdef RETAIL_JP
#define SNOW_PAD_CHOOSE (SNOW_PAD_START | SNOW_PAD_CROSS | SNOW_PAD_CIRCLE)
#else
#define SNOW_PAD_CHOOSE (SNOW_PAD_START | SNOW_PAD_CIRCLE)
#endif

// The slowest best time on the first course that shows the third ghost, with a decimal digit in every four bits.
#if defined(SNOW_PAL)
#define SNOW_THIRD_GHOST_TIME 0x0104FFFF
#elif defined(RETAIL_JP_INT)
#define SNOW_THIRD_GHOST_TIME 0x0052FFFF
#else
#define SNOW_THIRD_GHOST_TIME 0x0053FFFF
#endif

// What the pause shows.
enum {
    SNOW_PAUSE_RUN,
    SNOW_PAUSE_TRIAL, // has the options above the other choices, in the first release the ghosts
    SNOW_PAUSE_GHOST,
    SNOW_PAUSE_SURFACE, // this and the next one are not in the first release
    SNOW_PAUSE_OPTIONS
};

extern s32 g_SnowGoalMusicOffset;
s16 g_SnowPauseMenu;
s16 g_SnowPauseChoice;

void SnowMainInit(void);
void SnowUpdatePause(void);

// Entry of the module: the snowboard game of the Gold Saucer.
void MINI_Snobo2(void) {
    SnowLoadSounds();
    SnowLoadTextures();
    SnowLoadModels();
    SnowLoadRecords();
    g_SnowFrameIdx = 0;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    ClearImage(&g_SnowScreens, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    g_SnowRunning = 1;
#ifndef RETAIL_JP
    g_SnowCheckered = 1;
#endif
    g_SnowMainState = SnowMainInit;
#ifndef RETAIL_JP
    switch (g_SnowSavedRecords.rider) {
    case CHAR_TIFA:
        g_SnowRiderKind = SNOW_RIDER_TIFA;
        break;
    case CHAR_CID:
        g_SnowRiderKind = SNOW_RIDER_CID;
        break;
    default:
        g_SnowRiderKind = SNOW_RIDER_CLOUD;
        break;
    }
#endif
    while (g_SnowRunning) {
        SnowReadPad();
        SnowSwapDrawBuffers();
        g_SnowMainState();
        g_SnowSavedSp = SetSp(SNOW_SCRATCH_STACK);
        g_SnowPrim = SnowDrawTmdQueue((SnowTmdHeader*)SNOW_MODEL_BUFFER, g_SnowOt, g_SnowPrim);
        SetSp(g_SnowSavedSp);
        SnowSwapBuffers();
        SystemCdromReadChain();
        g_SnowFrameCounter++;
    }
    SnowStoreRecords();
    SnowInitSound();
}

void SnowMainInit(void) {
    SnowInitSound();
    SnowStartAmbience();
    SnowStartRun(0, 0, SNOW_STATE_READY);
    SnowFillScreen(0, g_SnowOt);
    g_SnowMainState = SnowMainFadeIn;
}

void SnowMainFadeIn(void) {
    u8 level = g_SnowFinish.timer;

    SnowFillScreen((level << 16) | (level << 8) | level, g_SnowOt);
    g_SnowFinish.timer += 4;
    if (g_SnowFinish.timer >= 256) {
        g_SnowFinish.timer = 0;
        g_SnowMainState = SnowMainTitle;
    }
}

#include "../snobo/title.c"

void SnowMainRun(void) {
    s32 course;

    SnowSavePosition();
    SnowUpdatePause();
    g_SnowRunActive = !g_SnowPaused;
    if (g_SnowRunActive) {
        SnowMoveRider();
    }
    SNOW_PLACE_RIDER(g_SnowRunView);
    SNOW_DRAW_COURSE(1, g_SnowCourse->tilesAhead[g_SnowSegment] + 1);
    if (g_SnowRunActive) {
        SnowUpdateCameraAngles();
    }
    g_SnowSavedSp = SetSp(SNOW_SCRATCH_STACK);
    SnowDrawRider(&g_SnowRunView, SNOW_SCRATCH, g_SnowRunActive, 1);
    SetSp(g_SnowSavedSp);
    if (g_SnowRunActive) {
        if (g_SnowCloudTimer-- < 0 && g_SnowRider.airborneTicks < 4) {
            SnowSpawnSpray(&g_SnowRider);
            g_SnowCloudTimer = 8;
        }
#ifndef RETAIL_JP
        if (!(g_SnowTimeTrial & g_SnowCheckered))
#endif
        {
            SnowDrawWake(&g_SnowRider, &g_SnowCamMat, SNOW_SCRATCH, g_SnowRunActive);
        }
    }
    if (g_SnowTimeTrial) {
        SnowUpdateMusicTempo();
        SnowRecordGhostFrame();
        SnowUpdateGhost();
    }
    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_GOAL) {
        g_SnowTimerRunning = 0;
        g_SnowFinish.timer = 0;
        // The original compares before SnowFinishRunTime makes the time exact, which only makes it shorter. A record by
        // less than a frame goes into the list but gets no banner.
        g_SnowFinish.newRecord = g_SnowTimeTrial && g_SnowBestTimes[course = g_SnowCourseChoice - 1].value &&
                                 g_SnowRunTime.value < g_SnowBestTimes[course].value;
        SnowFinishRunTime();
        g_SnowFinish.bannerFrame = 16;
        g_SnowRunEnded = 1;
        g_SnowMainState = SnowMainGoal;
        g_AkaoCmd.opcode = AKAO_SET_TEMPO_AND_PITCH;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
        g_AkaoCmd.params[0] = (uintptr_t)(g_SnowGoalMusicOffset + SNOW_SOUND_BUFFER);
        AkaoExec();
    }
    SnowDrawSky();
    SnowUpdateHud();
}

#ifdef RETAIL_JP
// Keeps the choice between the first and the last line of a menu.
#define SNOW_LIMIT_CHOICE(count)                                                                                       \
    if (g_SnowPauseChoice < 0) {                                                                                       \
        g_SnowPauseChoice = 0;                                                                                         \
    } else if (g_SnowPauseChoice >= (count)) {                                                                         \
        g_SnowPauseChoice = (count) - 1;                                                                               \
    }

// The menus of the pause. A trial against a ghost has a menu for the ghost.
void SnowUpdatePause(void) {
    if (!g_SnowPaused) {
        if (!(g_SnowPressedButtons & SNOW_PAD_START)) {
            return;
        }
        g_SnowPaused = 1;
        g_SnowPauseChoice = g_SnowPauseMenu = g_SnowTimeTrial && g_SnowCourseChoice && SNOW_COURSE_GHOST.valid;
        g_AkaoCmd.opcode = AKAO_PAUSE_ALL;
        AkaoExec();
        return;
    }
    if (g_SnowPressedButtons & SNOW_PAD_UP) {
        g_SnowPauseChoice--;
    }
    if (g_SnowPressedButtons & SNOW_PAD_DOWN) {
        g_SnowPauseChoice++;
    }
    switch (g_SnowPauseMenu) {
    case SNOW_PAUSE_RUN:
        SNOW_LIMIT_CHOICE(3);
        SnowDrawRunMenu(g_SnowPauseChoice);
        break;
    case SNOW_PAUSE_TRIAL:
        SNOW_LIMIT_CHOICE(4);
        SnowDrawTrialMenu(g_SnowPauseChoice);
        break;
    case SNOW_PAUSE_GHOST:
        SNOW_LIMIT_CHOICE(3);
        SnowDrawGhostMenu(g_SnowPauseChoice);
        break;
    }
    if (g_SnowPressedButtons & SNOW_PAD_CHOOSE) {
        switch (g_SnowPauseMenu) {
        case SNOW_PAUSE_TRIAL:
            if (g_SnowPauseChoice == 0) {
                g_SnowPauseMenu = SNOW_PAUSE_GHOST;
                g_SnowPauseChoice = g_SnowGhostStyle;
                break;
            }
            g_SnowPauseChoice--;
            // fall through
        case SNOW_PAUSE_RUN:
            switch (g_SnowPauseChoice) {
            case 1:
                g_SnowMainState = SnowMainFadeToRestart;
                g_SnowPaused = 0;
                break;
            case 2:
                g_SnowMainState = SnowMainLeave;
                g_SnowPaused = 0;
                break;
            case 0:
                g_SnowPaused = 0;
                break;
            }
            break;
        case SNOW_PAUSE_GHOST:
            g_SnowGhostStyle = g_SnowPauseChoice;
            g_SnowPaused = 0;
            break;
        }
    }
    if (!g_SnowPaused) {
        g_AkaoCmd.opcode = AKAO_RESUME_ALL;
        AkaoExec();
    }
}
#else
// The menus of the pause. A trial has options for its ghost and the look of the course.
void SnowUpdatePause(void) {
    s16 menu;
    s16 last;

    if (!g_SnowPaused) {
        if (!(g_SnowPressedButtons & SNOW_PAD_START)) {
            return;
        }
        g_SnowPaused = 1;
        if (g_SnowTimeTrial) {
            g_SnowPauseMenu = SNOW_PAUSE_TRIAL;
            g_SnowPauseChoice = 1;
        } else {
            g_SnowPauseMenu = SNOW_PAUSE_RUN;
            g_SnowPauseChoice = 0;
        }
        g_AkaoCmd.opcode = AKAO_PAUSE_ALL;
        AkaoExec();
        return;
    }
    if (g_SnowPressedButtons & SNOW_PAD_UP) {
        g_SnowPauseChoice--;
    }
    if (g_SnowPressedButtons & SNOW_PAD_DOWN) {
        g_SnowPauseChoice++;
    }
    switch (g_SnowPauseMenu) {
    case SNOW_PAUSE_RUN:
        menu = SNOW_MENU_RUN;
        last = 2;
        break;
    case SNOW_PAUSE_TRIAL:
        menu = SNOW_MENU_TRIAL;
        last = 3;
        break;
    case SNOW_PAUSE_GHOST:
        if (g_SnowBestTimes[0].value > SNOW_THIRD_GHOST_TIME) {
            menu = SNOW_MENU_TWO_GHOSTS;
            last = SNOW_GHOST_SLEIGH;
        } else {
            menu = SNOW_MENU_THREE_GHOSTS;
            last = SNOW_GHOST_CACTUAR;
        }
        break;
    case SNOW_PAUSE_SURFACE:
        menu = SNOW_MENU_SURFACE;
        last = 1;
        break;
    case SNOW_PAUSE_OPTIONS:
        menu = SNOW_MENU_OPTIONS;
        last = 1;
        break;
    }
    if (g_SnowPauseChoice < 0) {
        g_SnowPauseChoice = 0;
    }
    if (g_SnowPauseChoice > last) {
        g_SnowPauseChoice = last;
    }
    SnowDrawMenu(menu, g_SnowPauseChoice);
    switch (g_SnowPauseMenu) {
    case SNOW_PAUSE_RUN:
    case SNOW_PAUSE_TRIAL:
        if (g_SnowPressedButtons & SNOW_PAD_CHOOSE) {
            if (g_SnowPauseMenu != SNOW_PAUSE_RUN) {
                g_SnowPauseChoice--;
            }
            switch (g_SnowPauseChoice) {
            case -1:
                g_SnowPauseMenu = SNOW_PAUSE_OPTIONS;
                g_SnowPauseChoice = 0;
                break;
            case 0:
                g_SnowPaused = 0;
                break;
            case 1:
                g_SnowMainState = SnowMainFadeToRestart;
                g_SnowPaused = 0;
                break;
            case 2:
                g_SnowMainState = SnowMainLeave;
                g_SnowPaused = 0;
                break;
            }
        }
        break;
    case SNOW_PAUSE_GHOST:
        g_SnowGhostStyle = g_SnowPauseChoice;
        if (g_SnowPressedButtons & SNOW_PAD_CHOOSE) {
            g_SnowPaused = 0;
        }
        break;
    case SNOW_PAUSE_SURFACE:
        g_SnowCheckered = g_SnowPauseChoice;
        if (g_SnowPressedButtons & SNOW_PAD_CHOOSE) {
            g_SnowPaused = 0;
        }
        break;
    case SNOW_PAUSE_OPTIONS:
        if (g_SnowPressedButtons & SNOW_PAD_CHOOSE) {
            if (g_SnowPauseChoice) {
                g_SnowPauseMenu = SNOW_PAUSE_SURFACE;
                g_SnowPauseChoice = g_SnowCheckered;
            } else {
                g_SnowPauseMenu = SNOW_PAUSE_GHOST;
                g_SnowPauseChoice = g_SnowGhostStyle;
            }
        }
        break;
    }
    if (!g_SnowPaused) {
        g_AkaoCmd.opcode = AKAO_RESUME_ALL;
        AkaoExec();
    }
}
#endif

// The rider has passed the goal and comes to rest.
void SnowMainGoal(void) {
    switch (g_SnowRider.state.bytes[0]) {
    case SNOW_STATE_IDLE:
    case SNOW_STATE_PUSH:
    case SNOW_STATE_TURN_LEFT:
    case SNOW_STATE_TURN_RIGHT:
    case SNOW_STATE_CROUCH:
        g_SnowRider.state.value = SNOW_STATE_TURN_TO_STOP;
        break;
    case SNOW_STATE_RISE_1:
    case SNOW_STATE_RISE_2:
    case SNOW_STATE_RISE_3:
    case SNOW_STATE_RISE:
        g_SnowRider.state.value = SNOW_STATE_STAND;
        break;
    }
    if (g_SnowFinish.newRecord) {
        SnowDrawCourseRecordBanner(g_SnowFinish.bannerFrame++);
    }
    g_SnowPressedButtons = 0;
    g_SnowButtons = 0;
    SnowRunFrameActive();
    g_SnowFinish.timer++;
    if (g_SnowRider.state.bytes[0] == SNOW_STATE_STAND) {
        // Meant for the counter of SnowCalcFinishCamera, which is in g_SnowCamPreset. It does no harm: every run begins
        // with a fresh copy of the preset, and nothing reads this halfword.
        g_SnowCamRig.rot.pad = 0;
        SnowCalcRunScore();
        g_SnowMainState = SnowMainFinish;
    }
}
