//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "camera.h"
#include "music.h"
#include "region.h"
#include "run_time.h"
#include "yaw.h"
#ifdef SNOW_SECOND_COURSE
#include "../snobo2/finish.h"
#endif

// What moves with every frame of a run: the camera, the clock and the music.

// Moves the pitch an eighth and the yaw a quarter of the way to the target.
void SnowUpdateCameraAngles(void) {
    s32 delta;
    s32 step;

    delta = g_SnowCameraTargetPitch - g_SnowCameraPitch;
    if (delta != 0) {
        step = (delta < 0 ? -delta : delta) >> 3;
        if (step == 0) {
            step = 1;
        }
        if (delta < 0) {
            step = -step;
        }
        g_SnowCameraPitch += step;
    }

    delta = g_SnowCameraTargetYaw - g_SnowCameraYaw;
    if (delta != 0) {
        step = (delta < 0 ? -delta : delta) >> 2;
        if (step == 0) {
            step = 1;
        }
        if (delta < 0) {
            step = -step;
        }
        g_SnowCameraYaw += step;
    }
}

#ifdef SNOW_SECOND_COURSE
#define SNOW_CLOCK_X -152
#define SNOW_CLOCK_Y -96

// How long a frame lasts, with a decimal digit in every four bits.
#ifdef SNOW_PAL
#define SNOW_FRAME_DIGITS 0x200
#else
#define SNOW_FRAME_DIGITS 0x167
#endif

// Moves the clock and the speedometer and draws both.
void SnowUpdateHud(void) {
#ifdef SNOW_PAL
    SnowTime time;

#endif
    if (g_SnowRunActive) {
        if (g_SnowTimerRunning) {
            g_SnowPreviousRunTime = g_SnowRunTime;
            g_SnowRunTime = SnowTickTimer(g_SnowRunTime, SNOW_FRAME_DIGITS);
        }
        if (g_SnowFrameCounter & 1) {
            g_SnowSpeedDigits = SnowToBcd(g_SnowRider.speed * 150 / 2048);
        }
    }
#ifdef SNOW_PAL
    time = g_SnowRunTime;
    // A frame has no thousandths here, so make some up while the clock is running.
    if (!g_SnowRunEnded) {
        time.digits.thousandths = time.digits.hundredths;
    }
    SnowDrawTimes(time, SNOW_CLOCK_X, SNOW_CLOCK_Y);
#else
    SnowDrawTimes(g_SnowRunTime, SNOW_CLOCK_X, SNOW_CLOCK_Y);
#endif
    SnowDrawSpeed(g_SnowSpeedDigits, 50, SNOW_CLOCK_Y);
}

// The faster the rider goes, the faster the music plays.
void SnowUpdateMusicTempo(void) {
    if (!(g_SnowFrameCounter & 0xF)) {
        g_AkaoCmd.opcode = AKAO_SET_TEMPO;
        g_AkaoCmd.params[0] = g_SnowRider.speed >> 5;
        AkaoExec();
    }
}
#else
#ifdef SNOW_PAL
#define SNOW_SPEED_X 0x58
#else
#define SNOW_SPEED_X 0x5C
#endif

void SnowUpdateHud(void) {
#ifdef SNOW_PAL
    if (g_SnowRunActive && g_SnowTimerRunning) {
        g_SnowRunTime = SnowTickTimer(g_SnowRunTime, 0x200);
#else
    if (g_SnowRunActive) {
        if (g_SnowTimerRunning) {
            g_SnowRunTime = SnowTickTimer(g_SnowRunTime);
        }
#endif
        if (g_SnowFrameCounter & 1) {
            g_SnowSpeedDigits = SnowToBcd((g_SnowRider.speed * 150) / 2048);
        }
    }
    SnowDrawTimer(g_SnowRunTime, -0x98, -0x60);
    SnowDrawSpeed(g_SnowSpeedDigits, SNOW_SPEED_X, -0x60);
    if (g_SnowPaused) {
        SnowDrawPauseSign();
    }
}

void SnowUpdateMusicVolume(void) {
    u8 flag = g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_QUIET;

    if (flag != g_SnowMusicQuiet) {
        g_SnowMusicQuiet = flag;
        if (flag != 0) {
            g_AkaoCmd.params[0] = 0x1E;
            g_AkaoCmd.params[1] = 1;
        } else {
            g_AkaoCmd.params[0] = 8;
            g_AkaoCmd.params[1] = AKAO_VOL_MAX;
        }
        g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
        AkaoExec();
    }
}
#endif

// Finds out where the course leads and moves the camera. Mode 0, the only one in use, keeps it behind the rider. Mode 1
// turns it to the angle of the preset from the course, and any other mode is like 0 at the place of the preset.
void SnowUpdateCamera(s32 mode) {
    SnowTile* tile = &g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment]];

    g_SnowTrackYaw = SnowCalcCourseHeading(&g_SnowLocal, tile) & 0xFFF;
    SnowYawMatrix(g_SnowTrackYaw, &g_SnowTrackMatrix);
    g_SnowSegYaw = g_SnowCourse->headings[g_SnowSegment];
    SnowYawMatrix(g_SnowSegYaw, &g_SnowSegmentMatrix);
    SnowCalcCameraTarget(&g_SnowLocal, tile, SNOW_CAM_WORK);
    if (mode) {
        SnowFollowCamera(SNOW_CAM_WORK, mode);
    } else {
        SnowTurnCamera(SNOW_CAM_WORK);
    }
}
