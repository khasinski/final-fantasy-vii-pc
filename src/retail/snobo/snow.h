#ifndef RETAIL_SNOW_H
#define RETAIL_SNOW_H

#include <common.h>
#include <libgte.h>

// A state is written as a halfword, and its low byte is read without SNOW_STATE_ENTERED.
typedef union {
    s16 value;
    u8 bytes[2];
} SnowScriptState;

// States of the rider. The scripts enter those which the code does not.
enum {
    SNOW_STATE_STAND,
    SNOW_STATE_IDLE,
    SNOW_STATE_PUSH,
    SNOW_STATE_JUMP,
    SNOW_STATE_JUMP_RIGHT,
    SNOW_STATE_JUMP_LEFT,
    SNOW_STATE_TRICK,
    SNOW_STATE_LANDED,
    SNOW_STATE_TUMBLE_LEFT,
    SNOW_STATE_TUMBLE_RIGHT,
    SNOW_STATE_CRASH,
    SNOW_STATE_FALL, // rolls over until the ride is slow, after a crash or from too high above the ground
    SNOW_STATE_CRASH_BACK,
    SNOW_STATE_DOWN,       // lies in the snow after SNOW_STATE_CRASH_BACK
    SNOW_STATE_CRASH_SPIN, // hits the side of the course while spinning
    SNOW_STATE_DOWN_FALL,  // lies in the snow after SNOW_STATE_FALL or SNOW_STATE_CRASH_SPIN
    SNOW_STATE_READY,
    SNOW_STATE_TURN_LEFT,
    SNOW_STATE_TURN_RIGHT,
    SNOW_STATE_RISE_1, // three ways to get up after a fast crash, each with a gesture first
    SNOW_STATE_RISE_2,
    SNOW_STATE_RISE_3,
    SNOW_STATE_CROUCH,
    SNOW_STATE_SPIN_LEFT,
    SNOW_STATE_SPIN_RIGHT,
    SNOW_STATE_RISE,   // at once, after a slow crash
    SNOW_STATE_THROWN, // a jump that ends in a crash, which nothing enters
    // After the goal of the second game.
    SNOW_STATE_CHEER,
    SNOW_STATE_TURN_TO_STOP,
    SNOW_STATE_SAD,
    SNOW_STATE_GLAD,
    SNOW_STATE_ANGRY,
    SNOW_STATE_COUNT
};

enum { SNOW_RIDER_CLOUD, SNOW_RIDER_TIFA, SNOW_RIDER_CID, SNOW_RIDER_COUNT };

#define SNOW_FLAG_STOPPED 1 // the rider does not move

// Sounds with a use that is clear.
enum {
    SNOW_SFX_SLIDE = 0xED, // the board on the snow
    SNOW_SFX_JUMP = 0xEE,
    SNOW_SFX_CRASH = 0xEF, // the rider hits the ground or the wall, also after a jump
    SNOW_SFX_PROP_HIT = 0xF0,
    SNOW_SFX_BALLOON = 0xF9,
    SNOW_SFX_SLIDE_BARE = 0x105, // on ground that throws up no snow
    SNOW_SFX_KNOCK_AWAY = 0x10C, // a prop hit at speed flies off, or the rider falls from too high
    SNOW_SFX_SLIDE_FALL = 0x10F, // the rider rolling over the snow
    SNOW_SFX_BUMP = 0x135,
    SNOW_SFX_CRYSTAL = 0x189,
    SNOW_SFX_THUD = 0x1AB
};

#define SNOW_STATE_ENTERED 0x8000 // set in the state once its first frame has run

// Positions are world units with 12 more bits for the fraction (20.12), and velocities are the way of one frame in the
// same unit. Positive Y points down. A whole turn is 4096. The speed counts sixteenths of a world unit per frame. The
// display shows speed * 150 / 2048 as km/h.
typedef struct {
    /* 0x00 */ s32 flags; // SNOW_FLAG_*, cleared when the state changes
    /* 0x04 */ s16 drift; // how the ride or the spin turns, positive to the right
    /* 0x06 */ s16 spin;
    /* 0x08 */ s16 spinTicks;
    /* 0x0A */ s16 carve; // grows in sharp turns and shrinks in others, nothing else reads it
    /* 0x0C */ SnowScriptState state;
    /* 0x0E */ s16 stateTicks;    // frames in the state
    /* 0x10 */ s16 lean;          // into a turn, or how deep the rider crouches
    /* 0x12 */ s16 airborneTicks; // frames above the ground
    /* 0x14 */ s16 speed;         // along the ground
    /* 0x16 */ s16 pad16;
    /* 0x18 */ s32 ground;  // height of the course below the rider
    /* 0x1C */ s32 surface; // never written, a negative one would let the rider fall through the ground
    /* 0x20 */ s32 pad20;
    /* 0x24 */ VECTOR position;
    /* 0x34 */ VECTOR velocity;  // see SNOW_RIDER_GRAVITY
    /* 0x44 */ VECTOR direction; // of the velocity, never read
    /* 0x54 */ u8 pad54[8];
    /* 0x5C */ SVECTOR targetTilt; // of the ground, see SnowUpdateTargetTilt
    /* 0x64 */ SVECTOR tilt;       // only Y changes: how far the rider turns out of the heading in a sharp turn
    /* 0x6C */ SVECTOR normal;     // of the ground, and the shift that makes slopes gentler
    /* 0x74 */ s16 pitch;          // only cleared
    /* 0x76 */ s16 heading;
    /* 0x78 */ s16 roll; // only cleared
    /* 0x7A */ s16 pad7A[9];
    /* 0x8C */ s16 fall[3]; // only cleared
    /* 0x92 */ s16 pad92[3];
    /* 0x98 */ MATRIX matrix;
} SnowRider;

// What the fall gains in every frame, in the spare word of the velocity.
#define SNOW_RIDER_GRAVITY(rider) ((rider)->velocity.pad)

typedef struct {
    s32 x, y, z;
} SnowPoint;

typedef struct {
    /* 0x00 */ s16 segmentCount;
    /* 0x02 */ u8 closed;     // the rider cannot enter it, only in the second game
    /* 0x03 */ u8 previous;   // the course before this one, SNOW_NO_COURSE for none
    /* 0x04 */ u8 next;       // after a fork, to the right of the rider, 0 without a fork
    /* 0x05 */ u8 nextBranch; // to the left
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ u8* tiles;
    /* 0x0C */ u8* flags;
    /* 0x10 */ u8* tilesAhead; // how many tiles to draw beyond the current one
    /* 0x14 */ s32* models;    // up to four model numbers a segment
    /* 0x18 */ s16* headings;
    /* 0x1C */ SnowPoint* points; // origins of the segments in whole world units
} SnowCourse;

#define SNOW_NO_COURSE 0xFF

// Flags of a segment.
#define SNOW_SEGMENT_RAMP 1 // a fast jump becomes a trick, as on SNOW_SURFACE_RAMP
#define SNOW_SEGMENT_FOG 2
#define SNOW_SEGMENT_QUIET 4       // the music fades away
#define SNOW_SEGMENT_FIXED_PITCH 8 // the camera does not follow the slope up and down
#define SNOW_SEGMENT_NO_SPRAY 0x10
#define SNOW_SEGMENT_KEEPS_GROUND 0x20 // the board follows the ground instead of leaving it
#define SNOW_SEGMENT_GOAL 0x80

// Bits of the surface of a polygon.
#define SNOW_SURFACE_NO_SPRAY 4
#define SNOW_SURFACE_RAMP 8 // before a ledge

#define SNOW_PAD_L2 1
#define SNOW_PAD_R2 2
#define SNOW_PAD_L1 4
#define SNOW_PAD_R1 8
#define SNOW_PAD_TRIANGLE 0x10
#define SNOW_PAD_CIRCLE 0x20
#define SNOW_PAD_CROSS 0x40
#define SNOW_PAD_SQUARE 0x80
#define SNOW_PAD_START 0x800
#define SNOW_PAD_UP 0x1000
#define SNOW_PAD_RIGHT 0x2000
#define SNOW_PAD_DOWN 0x4000
#define SNOW_PAD_LEFT 0x8000

// Work areas of the functions that move and draw, and the top of the stack while the longest of them run.
#define SNOW_SCRATCH ((void*)PSX_SCRATCHPAD(0x000))
#define SNOW_SCRATCH_STACK PSX_SCRATCHPAD(0x3FC)

// The beginning of the scratchpad while the rider, the camera, the snow and the ghost are worked out.
typedef struct {
    /* 0x00 */ union {
        s32 value;
        DVECTOR screen;
    } words[2];
    /* 0x08 */ u8 pad08[8];
    /* 0x10 */ SVECTOR local;
    /* 0x18 */ u8 pad18[8];
    /* 0x20 */ VECTOR vector;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ MATRIX matrix;
    /* 0x60 */ MATRIX matrix2;
} SnowWork;

// Where the music and the sound of the wind are loaded.
#ifdef SNOW_SECOND_COURSE
#define SNOW_SOUND_BUFFER PSX_RAM(0x801F8000)
#else
#define SNOW_SOUND_BUFFER PSX_RAM(0x801FC000)
#endif

// The ordering table. The higher an entry, the farther away and the earlier drawn.
#define SNOW_OT_SIZE 0x1000

typedef u8 SnowCommand[4];

// The later releases of SNOBO2 have three riders, each with poses and scripts of its own. Elsewhere only Cloud rides.
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
#define SNOW_VARIABLE_POSE
typedef struct {
    s32* pose;
    s16* offset;
} SnowNamedPose;

typedef struct {
    s16 poseComponents;
    s16 poseWords;
    s32* poses;
    s16 (*offsets)[3];
    SnowCommand* commands;
    SnowNamedPose upright;
    SnowNamedPose rise;
    SnowNamedPose leanLeft;
    SnowNamedPose leanRight;
    SnowNamedPose crouch;
} SnowScriptData;

SnowScriptData* g_SnowScriptData;
#endif

typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 level;
} SnowFade;

typedef s32 (*SnowCurve)(s32 progress);

#ifdef SNOW_VARIABLE_POSE
#define SNOW_POSE_WORDS 32 // room for the largest skeleton
#else
#define SNOW_POSE_WORDS 29
#define SNOW_POSE_ANGLES 57 // three of each of the 19 bones
#endif

typedef struct {
    s16 x, y, z;
} SnowAngles;

// The angles of the bones. A pose is copied by words and mixed by half-words.
typedef union {
    s32 words[SNOW_POSE_WORDS];
    s16 values[SNOW_POSE_WORDS * 2];
    SnowAngles bones[SNOW_POSE_WORDS * 2 / 3];
} SnowPose;

SnowPose g_SnowPose;
SnowPose g_SnowPoseFrom;
SnowPose g_SnowPoseTo;
SVECTOR g_SnowOffset;
SVECTOR g_SnowOffsetFrom;
SVECTOR g_SnowOffsetTo;
SnowCurve g_SnowPoseCurve;
extern s16 g_SnowPoseId;
s16 g_SnowPoseFrames;
extern s16 g_SnowPoseFramesLeft;
void SnowCopyPose(s32* dst, const s32* src);

extern SnowRider g_SnowRider;
SnowCourse* g_SnowCourse;
s16 g_SnowSegment;
u8 g_SnowTriggerPending[4];

// The run.
s16 g_SnowCourseId; // the piece of course the rider is on
s16 g_SnowCurSec;   // the segment, counted through all the courses
extern s16 g_SnowCourseFirstSec[];
s16 g_SnowPolyIdx;   // of the tile below the rider
s16 g_SnowTimeTrial; // a trial against the time
u8 g_SnowTimerRunning;
SnowFade g_SnowFade;        // only in the first game, see SnowFinish
VECTOR g_SnowSavedPosition; // before the last step
s16 g_SnowRunActive;        // the clock and the props move
s16 g_SnowPaused;
s16 g_SnowCrashCount;
// Where a prop was hit, 0 for none. Balloons near there fly off, and a walker who hops there turns to look.
s16 g_SnowHitSection;
typedef void (*SnowEventHandler)(s32 section, s32 first);
extern SnowEventHandler g_SnowHandlers[]; // by section, called while it is drawn
s16 g_SnowTrackYaw;
extern SnowPoint g_SnowSectionOrigins[]; // of the segments of all courses
// What is drawn is relative to this point: the origin of the current segment, or the camera at the goal of the first
// game.
SnowPoint g_SnowViewOrigin;
MATRIX g_SnowCamMat;
u32 g_SnowButtons;
u32 g_SnowPressedButtons;
OT_TYPE* g_SnowOt;
u8* g_SnowPrim; // the next free place for primitives

// What several files of the two games share.

// Setup and frames.
s32 g_SnowFrameIdx;
u16 g_SnowFrameCounter;
u32 g_SnowSavedSp;
void (*g_SnowMainState)(void); // called once a frame
// The original ran on a stack in the scratchpad here. The host has its own.
#define SetSp(sp) 0
void SnowInitHud(void);
void SnowLoadModels(void);
void SnowReadPad(void);
void SnowStartRun(s32 courseId, s32 segment, s32 state);

// The run.
s16 g_SnowBalloonCount; // points of the balloons in the first game
s16 g_SnowBalloonScore; // the same for the total, and in the second game while riding
u16 g_SnowSpeedDigits;  // km/h for the display, with a decimal digit in every four bits
s16 g_SnowCloudTimer;   // frames up to the next cloud of snow
extern s16 g_SnowGhostStyle;   // the ghost to race, or whether to show one at all
s16 g_SnowTotalScore;   // of the first game, see g_SnowScore for the second one
s16 g_SnowRunScored;
s16 g_SnowRunScoredCopy; // never read
u8 g_SnowGoalReady;
u8 g_SnowRunning;  // cleared to leave the minigame
u16 SnowToBcd(u16 value); // to a decimal digit in every four bits
void SnowRecordGhostFrame(void);
void SnowRunFrameActive(void);
void SnowUpdateHud(void);
void SnowMainFadeToRestart(void);
void SnowUpdateGhost(void);
void SnowMainLeave(void);

// The rider.
SVECTOR g_SnowLocal;     // the rider on the current tile
SVECTOR g_SnowRiderView; // where the rider is drawn while a run ends, see SNOW_PLACE_RIDER
s16 g_SnowLoopDepth;
s16 g_SnowRiderKind; // SNOW_RIDER_*
s16 g_SnowScriptIndex;
s16 g_SnowDoublePush; // the bonus of SNOW_BALLOON_SPEED_UP: the slope pushes twice as much
u8 g_SnowSurfaceType;
u8 g_SnowTriggerEnabled[4];
s32 SnowPlaneHeight(SVECTOR* p, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2);
void SnowMoveRider(void);
s16 SnowStepAngle(s32 target, s32 current, s32 limit); // at most the limit nearer to the target
void SnowNormalToAngles(SVECTOR* normal, SVECTOR* angles);
void SnowPullTrigger(s32 trigger); // lets a script go on that waits for SNOW_TRIGGER_*
void SnowResetScript(void);
void SnowSavePosition(void);
void SnowRestorePosition(void);
void SnowSpawnSpray(SnowRider* rider);
void SnowUpdateJump(SnowRider* rider);

// The camera and the course.
MATRIX g_SnowSegmentMatrix;
extern s16 g_SnowCourseGoalSec[];
s16 g_SnowCourseChoice; // which course of the second game, from 1, 0 before the choice
s16 g_SnowCurveAngle;
void SnowFollowTrack(VECTOR* position, VECTOR* previous);
void SnowLoadSegmentOrigin(void);
void SnowUpdateCamera(s32 mode);
void SnowUpdateCameraAngles(void);

// The screen.
void SnowFillScreen(u32 color, OT_TYPE* ot);
s16 g_SnowCheckered; // the choice of the player for the trials, not in the first release
void SnowDrawSky(void);
void SnowLoadTextures(void);
void SnowSwapBuffers(void);
void SnowSwapDrawBuffers(void);

// The sound.
s16 g_SnowSlideSound;
s16 g_SnowSlideVolume;
extern s32 g_SnowAmbienceOffset;
extern s32 g_SnowBgmOffset;
u8 g_SnowMusicQuiet; // SNOW_SEGMENT_QUIET of the last frame
void SnowInitSound(void);
void SnowLoadSounds(void);
void SnowPlaySfx(s32 channel, s32 id, s32 volume);
void SnowStartAmbience(void);
void SnowUpdateMusicVolume(void);

// Clear the effects and section history at the start of a run.
void SnowClearSpray(void);
void SnowResetEvents(void);
void SnowClearProps(void);

#endif
