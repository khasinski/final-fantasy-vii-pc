// The state before the run, which both games have between their other states: states.c of SNOBO and main.c of
// SNOBO2 include it at its place.
#include "run.h"
#include "script.h"

#ifdef SNOW_SECOND_COURSE
#include "../snobo2/finish.h"
#define SNOW_TITLE_TIMER g_SnowFinish.timer
#else
#define SNOW_TITLE_TIMER g_SnowFade.timer
#endif
#define SNOW_INTRO_FRAMES 256

// Moves the camera around the waiting rider until the run starts.
void SnowMainTitle(void) {
    s32 time;

#ifdef SNOW_SECOND_COURSE
    if (g_SnowPressedButtons & SNOW_PAD_START) {
        SnowPullTrigger(SNOW_TRIGGER_LANDED); // ends the waiting pose
        SNOW_TITLE_TIMER = SNOW_INTRO_FRAMES - 1;
    }
#endif
    time = ++SNOW_TITLE_TIMER;
    if (time < 128) {
        SnowDrawFadeToWhite(0x100 - time * 2, g_SnowOt);
    }
    if (time < SNOW_INTRO_FRAMES) {
        g_SnowCamPreset.rot.vx = ((time * 0x60) >> 8) - 0x20;
        g_SnowCamPreset.rot.vy = 0x1000 - ((time * 0x800) >> 8);
        g_SnowCamPreset.rot.vz = 0;
        g_SnowCamPreset.offset.vx = 0;
        g_SnowCamPreset.offset.vy = ((time * 0x40) >> 8) + 0x40;
        g_SnowCamPreset.offset.vz = ((time * 0xE0) >> 8) + 0x60;
    } else {
        g_SnowCamPreset = g_SnowDefaultCamPreset;
    }
    SnowFollowTrack(&g_SnowRider.position, &g_SnowRider.position);
    SnowLoadSegmentOrigin();
    SnowCalcCameraFixed(SNOW_SCRATCH);
    SNOW_DRAW_COURSE(1, 2);
    SNOW_PLACE_RIDER(g_SnowTitleView);
    SnowDrawRider(&g_SnowTitleView, SNOW_SCRATCH, 1, 1);
    SnowDrawSky();
    SnowUpdateHud();
    if (g_SnowRider.state.bytes[0] != SNOW_STATE_READY && SNOW_TITLE_TIMER > SNOW_INTRO_FRAMES) {
#ifndef SNOW_SECOND_COURSE
        g_SnowTimerRunning = 1;
#endif
        g_SnowMainState = SnowMainRun;
#ifdef SNOW_SECOND_COURSE
        SNOW_TITLE_TIMER = 0;
#endif
    }
}
