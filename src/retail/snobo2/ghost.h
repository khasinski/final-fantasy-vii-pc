#ifndef RETAIL_SNOW_GHOST_H
#define RETAIL_SNOW_GHOST_H

#include "../snobo/run_time.h"

// One frame, 15 bytes, high byte first. Dropping the low byte of a position leaves four of its twelve fractional bits.
typedef struct {
    u8 x[3];
    u8 y[3];
    u8 z[3];
    u8 pitch[2]; // this and the roll come from the tilt of the rider, where only the Y changes: always 0
    u8 heading[2];
    u8 roll[2];
} SnowGhostFrame;

// Slot zero records the current trial. Slots 1..3 play back the run saved for that course.
#define SNOW_RECORDING g_SnowGhosts[0]
#define SNOW_COURSE_GHOST g_SnowGhosts[g_SnowCourseChoice]

// The whole slot is copied on a restart, including the space after the last complete frame.
// The recorder stops at the frame limit even though the slot could fit a few more frames.
#ifdef RETAIL_JP
#define SNOW_GHOST_BASE PSX_RAM(0x80100000)
#define SNOW_GHOST_BYTES 0x20000
#define SNOW_GHOST_FRAMES 8736
enum { SNOW_GHOST_BOARD, SNOW_GHOST_SLEIGH, SNOW_GHOST_OFF };
#else
#define SNOW_GHOST_BASE PSX_RAM(0x80110000)
#define SNOW_GHOST_BYTES 0x1A000
#define SNOW_GHOST_FRAMES 7088
enum { SNOW_GHOST_OFF, SNOW_GHOST_BOARD, SNOW_GHOST_SLEIGH, SNOW_GHOST_CACTUAR };
#endif
#define SNOW_GHOST_BUFFER(slot) ((SnowGhostFrame*)(SNOW_GHOST_BASE + (slot) * SNOW_GHOST_BYTES))

typedef struct {
    /* 0x00 */ s16 valid;
    /* 0x02 */ s16 frame;      // recording: next frame to write. Playback: current frame, -1 before the first.
    /* 0x04 */ s16 frameCount; // playback only
    /* 0x06 */ s16 pad06;
    /* 0x08 */ SnowGhostFrame* frames;
#ifndef RETAIL_JP // the first release keeps no times with them
    /* 0x0C */ SnowTime time;
#endif
} SnowGhost;

extern SnowGhost g_SnowGhosts[4];

void SnowSaveGhost(void);

#endif
