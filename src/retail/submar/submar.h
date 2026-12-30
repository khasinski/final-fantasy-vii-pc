#ifndef RETAIL_SUBMAR_H
#define RETAIL_SUBMAR_H

// The battle of the submarines. World coordinates of what moves have 12 bits of fraction; the sea is
// a square of 64 cells by 64, and every cell is 64 units wide.

#include <game.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <akao.h>

#if defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define SUB_SPANISH
#endif

#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(SUB_SPANISH)
#define SUB_TRANSLATED // the texts are neither English nor Japanese
#endif

#if defined(RETAIL_PAL) || defined(SUB_TRANSLATED)
#define SUB_PAL
#endif

// The picture, and the origin of its coordinates in each of the two buffers.
#define SUB_SCREEN_W 320
#define SUB_SCREEN_H 240
#define SUB_CENTER_X 160
#define SUB_CENTER_Y 150

// 1 as a part of a direction, a rotation or a way: 12 bits of fraction, as the GTE has them.
#define SUB_ONE 0x1000

#define SUB_CIRCLE 0x1000
#define SUB_HALF_CIRCLE 0x800

// Brings an angle that is less than a circle too far into the range of a half circle to both sides.
#define SUB_WRAP_ANGLE(angle)                                                                      \
    if ((angle) > SUB_HALF_CIRCLE) {                                                               \
        (angle) -= SUB_CIRCLE;                                                                     \
    }                                                                                              \
    if ((angle) < -SUB_HALF_CIRCLE) {                                                              \
        (angle) += SUB_CIRCLE;                                                                     \
    }

// The same angle from 0 to a whole circle.
#define SUB_FULL_ANGLE(angle) (((angle) + SUB_CIRCLE) & (SUB_CIRCLE - 1))

#define SUB_MAP_SIDE 64
#define SUB_MAP_CELLS (SUB_MAP_SIDE * SUB_MAP_SIDE)
#define SUB_CELL_SIZE 64
#define SUB_MISSIONS 6 // the story and the five levels of the Gold Saucer
#define SUB_ENEMIES 12
#define SUB_TUBES 4
#define SUB_WAYPOINTS 128
#define SUB_MINES 500
#define SUB_TORPEDOES 32 // the first half belongs to the player
#define SUB_PLAYER_TORPEDOES 16
#define SUB_TRAIL_POINTS 5
#define SUB_OT_LENGTH 1536

// X and Z go from -SUB_SEA_HALF to SUB_SEA_HALF, Y from the surface at 0 down to SUB_SEA_DEPTH.
#define SUB_SEA_HALF 0x800
#define SUB_SEA_DEPTH 1024
#define SUB_DEPTH_STEPS 16 // from the surface to the ground
#define SUB_DEPTH_STEP (SUB_SEA_DEPTH / SUB_DEPTH_STEPS)
#define SUB_DEPTH_TICK 64 // between two ticks of the lines that show the depth of a submarine
// A number of squares as a coordinate with its fraction, and whether one is beyond the border.
#define SUB_CELLS_TO_POS(cells) ((cells) << 18)
#define SUB_IS_BEYOND(pos) ((u32)((pos) + (SUB_SEA_HALF << 12)) > SUB_SEA_HALF * 2 << 12)

#define SUB_PLAYER_HP 0x4000
#define SUB_TORPEDO_DAMAGE 0x100
#ifdef RETAIL_JP
#define SUB_MINE_DAMAGE 0x1000
#else
#define SUB_MINE_DAMAGE 0x800
#endif

// The levels of speed of the player. The first and the last one hold only as long as the button is held.
#define SUB_SPEEDS 19
#define SUB_SPEED_STOP 9

// Where a TIM file is unpacked.
#define SUB_TIM_BUFFER PSX_RAM(0x80100000)

// How a level ends. In the first mission sinking the leader is enough.
#define SUB_END_WON 1
#define SUB_END_DEAD 2
#define SUB_END_TIME 3
#define SUB_END_QUIT 5

// The command of a sprite, alone and in the word of its colour (BGR); BLEND is half transparent.
#define SUB_SPRITE_CODE 0x64
#define SUB_SEMI_TRANS 2
#define SUB_SPRITE_COLOR(color) (SUB_SPRITE_CODE << 24 | (color))
#define SUB_SPRITE_BLEND(color) ((SUB_SPRITE_CODE | SUB_SEMI_TRANS) << 24 | (color))

// The palettes of the display, by their distance from the first one, which most instruments have.
#define SUB_CLUT_ALARM 1 // and the beams of the dials
#define SUB_CLUT_DIAL 2
#define SUB_CLUT_LAMP 3 // and the warnings
#define SUB_CLUT_HELP 4
#define SUB_CLUT_TEXT 5
#define SUB_CLUT_CLOCK 7

// The messages of g_SubMessagePrims. For the first three ends the number is that of the message.
#define SUB_MESSAGE_NONE 0
#define SUB_MESSAGE_INCOMPLETE SUB_END_DEAD
#define SUB_MESSAGE_PAUSE 4
#define SUB_MESSAGE_QUIT 5
#define SUB_MESSAGE_SCORE 6
#define SUB_MESSAGE_TARGET 7
#define SUB_MESSAGES 8

// The layers of the display, see g_SubHudPrims. The instruments come first and appear one after another.
#define SUB_LAYER_INSTRUMENTS 14 // their number
#define SUB_LAYER_TEXT_MODE 14
#define SUB_LAYER_HELP 15
#define SUB_LAYER_MESSAGE 16
#define SUB_LAYER_SECOND_MESSAGE 17
#define SUB_LAYER_TINT 19
#define SUB_LAYERS 20
#define SUB_ALERT_LAYERS 8 // of g_SubAlertOt; three are used

// The sounds. Each of the four slots has its use: the sonar, the engines, the torpedoes, and shots and bursts.
#define SUB_SOUND_SONAR 0x195
#define SUB_SOUND_FIRE 0x1D2
#define SUB_SOUND_MINE 0x229
#define SUB_SOUND_HIT 0x22A
#define SUB_SOUND_TORPEDOES 0x230 // goes on all the time
#define SUB_SOUND_ENGINES 0x238   // as well

// A torpedo tube of either side: a state above the frames that are left.
#define SUB_TUBE_LOADING 0x10000
#define SUB_TUBE_READY 0x20000
#define SUB_TUBE_FRAMES 0xFFFF

// What the player is warned of. No code reads the "BEHIND" bits.
#ifdef RETAIL_JP
#define SUB_ALERT_FLOOR_MASK 0x0003
#define SUB_ALERT_FLOOR_NEAR 0x0001
#define SUB_ALERT_FLOOR_HIT 0x0002 // or the border of the sea, or the surface
#define SUB_ALERT_MINE 0x0004
#define SUB_ALERT_ENEMY_BEHIND 0x0100
#define SUB_ALERT_TORPEDO_BEHIND 0x0200
#define SUB_ALERT_ENEMY 0x0400
#define SUB_ALERT_TORPEDO 0x0800
#else
// Something is in the way. Then the submarine turns by itself.
#define SUB_ALERT_AHEAD 0x0001
#define SUB_ALERT_LEFT 0x0004
#define SUB_ALERT_RIGHT 0x0008
#define SUB_ALERT_FLOOR_MASK 0x0300
#define SUB_ALERT_FLOOR_NEAR 0x0100
#define SUB_ALERT_FLOOR_HIT 0x0200 // or the border of the sea
#define SUB_ALERT_MINE 0x0400
#define SUB_ALERT_ENEMY_BEHIND 0x1000
#define SUB_ALERT_TORPEDO_BEHIND 0x2000
#define SUB_ALERT_ENEMY 0x4000
#define SUB_ALERT_TORPEDO 0x8000
#endif

// Sounds are heard up to this distance.
#ifdef RETAIL_JP
#define SUB_SND_RANGE 320
#define SUB_SND_VOL_DIV 4
#define SUB_SND_STEPS 2 // of the slide to a new volume or side
#else
#define SUB_SND_RANGE 256
#define SUB_SND_VOL_DIV 2
#define SUB_SND_STEPS 4
#endif

typedef struct {
    /* 0x0 */ s32 lba;
    /* 0x4 */ s32 size;
} SubFile;

typedef struct {
    /* 0x00 */ u32 mode;
    /* 0x04 */ RECT pixelRect;
    /* 0x0C */ RECT clutRect;
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clut;
} SubTimInfo;

// A square of the sea floor. Y grows downward. Where the sonar finds a mine, a column rises from the floor to the mine
// and sinks again; SubUpdateColumns moves it and tells the neighbours.
typedef struct {
    /* 0x0 */ u16 topY;  // of the column; floorY without one
    /* 0x2 */ u16 downY; // topY of the neighbours
    /* 0x4 */ u16 leftY;
    /* 0x6 */ u16 rightY;
    /* 0x8 */ u16 upY;
    /* 0xA */ u16 flags;
    /* 0xC */ u16 mineY; // without a mine floorY
    /* 0xE */ u16 floorY;
} SubMapCell;

#define SUB_CELL_SONAR 0x1000
#define SUB_CELL_MINE 0x2000
#define SUB_CELL_EXPLODING 0x8000 // the low byte counts the frames
#define SUB_CELL_FRAMES 0xFF
#define SUB_CELL_BURST_TIME 0x80
// Whether something at this height touches the mine of a square.
#define SUB_AT_MINE(y, cell) ((u32)((y) - (cell)->mineY + 63) < 63)

typedef struct SubWaypoint SubWaypoint;
struct SubWaypoint {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s32 radius; // near enough to go on to the next one
    /* 0x14 */ s32 speed;
    /* 0x18 */ union {
        u32 idx; // in the file
        SubWaypoint* ptr;
    } next;
    /* 0x1C */ s32 pad1C; // no code reads it
};

typedef struct {
    /* 0x0 */ s32 range;
    /* 0x4 */ s32 speed;
    /* 0x8 */ s32 life; // range divided by speed
} SubTorpedoSpec;

// Start of the player in the file of a level.
typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s32 hp;
    /* 0x14 */ SVECTOR rot;
    /* 0x1C */ s32 speed; // the speeds of g_SubSpeeds are sixteenths of it
    /* 0x20 */ s32 camera;
    /* 0x24 */ s32 model;
} SubPlayerStart;

// Start of an enemy in the file of a level.
typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s32 hp;
    /* 0x14 */ SVECTOR rot;
    /* 0x1C */ s32 speed;
    /* 0x20 */ s32 targetSpeed;
    /* 0x24 */ s32 flags;
    /* 0x28 */ s32 model;
    /* 0x2C */ s32 waypoint;
} SubEnemyStart;

typedef struct {
    /* 0x0 */ u32 color[3];
} SubFaceColors;

typedef struct {
    /* 0x0 */ SVECTOR* points;
    /* 0x4 */ u32* faces; // a byte for each of the three points
    /* 0x8 */ SubFaceColors* colors;
    /* 0xC */ s32 count; // one more than there are faces
} SubModel;

#define SUB_MODEL_POLYS 200 // room for the faces of a model; the large one has 150

// The models of g_SubModels.
enum SubModelNumber {
    SUB_MODEL_YELLOW = 0, // most enemies
    SUB_MODEL_BLUE = 1,   // the player
    SUB_MODEL_LARGE = 2,  // red
    SUB_MODEL_RED = 3
};

// States of the lock on an enemy.
#define SUB_LOCK_MASK 0xF00 // any of them
#define SUB_LOCK_FOUND 0x100
#define SUB_LOCK_SEEN 0x200
#define SUB_LOCK_READY 0x400
#define SUB_LOCK_ON 0x800
#define SUB_LOCK_TIME 45 // frames until the lock goes back one state

#define SUB_ENEMY_ALIVE 0x01
#define SUB_ENEMY_STOPPED 0x02 // it came to the border of the sea
#define SUB_ENEMY_PRESENT (SUB_ENEMY_ALIVE | SUB_ENEMY_STOPPED)
#define SUB_ENEMY_AHEAD 0x04 // before the player
#define SUB_ENEMY_AIMS 0x08  // the player is before it
#define SUB_ENEMY_SEEN 0x10  // within the range of the sonar
#define SUB_ENEMY_SINKING 0x20

// Shared prefix of SubEnemy and SubPlayer, pointed to by SubTorpedo.target.
typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s32 hp;
} SubTarget;

typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s32 hp;
    /* 0x14 */ SVECTOR dir;
    /* 0x1C */ SVECTOR rot;
    /* 0x24 */ SVECTOR targetRot;
    /* 0x2C */ s32 speed;
    /* 0x30 */ s32 targetSpeed;
    /* 0x34 */ u32 flags;
    /* 0x38 */ u32 lockState;
    /* 0x3C */ s32 lockTimer;
    /* 0x40 */ s32 dist; // from the player
    /* 0x44 */ s32 fwdDot;
    /* 0x48 */ s32 sideDot;
    /* 0x4C */ SVECTOR relPos;
    /* 0x54 */ SubModel* model;
    /* 0x58 */ SubWaypoint* waypoint;
    /* 0x5C */ s32 waypointDist;
    /* 0x60 */ s32 tubes[SUB_TUBES];
#ifndef RETAIL_JP
    /* 0x70 */ s32 cell;
#endif
} SubEnemy;

#define SUB_TORPEDO_FREE 0x01
#define SUB_TORPEDO_RUNS 0x02
#define SUB_TORPEDO_STRAIGHT 0x04 // it lost its target
#define SUB_TORPEDO_MOVES (SUB_TORPEDO_RUNS | SUB_TORPEDO_STRAIGHT)
#define SUB_TORPEDO_GROUNDED 0x08 // it met the sea floor or a mine
#define SUB_TORPEDO_SPENT 0x10
#define SUB_TORPEDO_HIT 0x20

typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ VECTOR targetPos;
    /* 0x20 */ SVECTOR rot;
    /* 0x28 */ SVECTOR right; // the axes of the rotation
    /* 0x30 */ SVECTOR up;
    /* 0x38 */ SVECTOR dir;
    /* 0x40 */ SVECTOR targetRot;
    /* 0x48 */ SVECTOR targetDir;
    /* 0x50 */ SVECTOR relPos; // from the player
    /* 0x58 */ s32 dist;
    /* 0x5C */ s32 sideDot;
    /* 0x60 */ s32 fwdDot;
    /* 0x64 */ s32 targetDist;
    /* 0x68 */ s32 aim;
    /* 0x6C */ s32 maxSpeed;
    /* 0x70 */ s32 speed;
    /* 0x74 */ s32 life;
    /* 0x78 */ s32 hitDist; // nearer than this it hits the target
    /* 0x7C */ u32 flags;
    /* 0x80 */ s32 cell;
    /* 0x84 */ void* target; // a SubEnemy or the SubPlayer, which start alike
    /* 0x88 */ s32 trailTimer;
    /* 0x8C */ SVECTOR* trail[SUB_TRAIL_POINTS]; // the newest first
    /* 0xA0 */ SVECTOR trailPoints[SUB_TRAIL_POINTS];
} SubTorpedo;

typedef struct {
    /* 0x000 */ VECTOR pos;
    /* 0x010 */ s32 hp;
    /* 0x014 */ SVECTOR rot;
    /* 0x01C */ SVECTOR right; // the axes of the rotation
    /* 0x024 */ SVECTOR up;
    /* 0x02C */ SVECTOR dir;
    /* 0x034 */ SVECTOR turn;
    /* 0x03C */ SVECTOR camTilt; // the camera follows the turns
    /* 0x044 */ SVECTOR camRot;
    /* 0x04C */ SVECTOR heading;  // rot without the roll, for the camera
    /* 0x054 */ SVECTOR pad54;    // no code reads or writes it
    /* 0x05C */ SVECTOR lightRot; // of the searchlight: it turns with the submarine, but does not pitch
    /* 0x064 */ SVECTOR lightDir;
    /* 0x06C */ s32 camera;
    /* 0x070 */ s32 farCamera; // SUB_CAMERA_FAR is on
    /* 0x074 */ s32 camDist;
    /* 0x078 */ s32 pad78[4];    // no code reads or writes it
    /* 0x088 */ SVECTOR viewPos; // where the searchlight meets the deepest ground
    /* 0x090 */ s32 cell;
    /* 0x094 */ s32 camMode;  // 0: the camera and the submarine do not lean in turns
    /* 0x098 */ s32 camFixed; // the camera does not pitch with the submarine
    /* 0x09C */ u32 alerts;
#ifndef RETAIL_JP
    /* 0x0A0 */ s32 turnsAway; // it turns without the pad, because something is ahead
    /* 0x0A4 */ s32 lastTurn;  // see SUB_TURN_RIGHT
#endif
    /* 0x0A8 */ s32 speedLevel; // see g_SubSpeeds; in JP this and the rest are 8 bytes nearer to the start
    /* 0x0AC */ s32 speed;
    /* 0x0B0 */ SubModel* model;
    /* 0x0B4 */ s32 tubes[SUB_TUBES];
} SubPlayer;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ s32 dist;
    /* 0x0C */ s32 fov; // see g_SubFov
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 fixed;
    /* 0x18 */ s32 tubeSide;
    /* 0x1C */ s32 tubeUp;
    /* 0x20 */ s32 sonarRange;
    /* 0x24 */ s32 sonarWidth;
    /* 0x28 */ s32 sonarSpeed;
    /* 0x2C */ s32 pad2C; // no code reads it
} SubCamPreset;

// The cameras that a button goes through, and the one that another button switches on.
#define SUB_CAMERAS 4
#define SUB_CAMERA_FAR 4

// Which way the player turned last.
#define SUB_TURN_RIGHT 1
#define SUB_TURN_LEFT 2

// The way from one camera to another.
typedef struct {
    /* 0x00 */ SVECTOR srcRot;
    /* 0x08 */ SVECTOR dstRot;
    /* 0x10 */ SVECTOR diffRot;
    /* 0x18 */ s32 srcDist;
    /* 0x1C */ s32 dstDist;
    /* 0x20 */ s32 diffDist;
    /* 0x24 */ s32 srcFov;
    /* 0x28 */ s32 dstFov;
    /* 0x2C */ s32 diffFov;
    /* 0x30 */ s32 interpT; // up to 0x1000
    /* 0x34 */ s32 interpStep;
    /* 0x38 */ s32 active;
} SubCamInterp;

// Shakes the picture. The sizes have 8 bits of fraction, the angles are 4096 to a turn.
typedef struct {
    /* 0x00 */ s32 request; // no code sets it, hits add to size
    /* 0x04 */ s16 startX;  // the angles at the start
    /* 0x06 */ s16 startY;
    /* 0x08 */ s32 startSize;
    /* 0x0C */ s32 sizeStep;
    /* 0x10 */ s16 speedX;
    /* 0x12 */ s16 angleX;
    /* 0x14 */ s16 speedY;
    /* 0x16 */ s16 angleY;
    /* 0x18 */ s32 size;
    /* 0x1C */ s16 x;
    /* 0x1E */ s16 y;
} SubShake;

// The origin of the coordinates in the two pictures, see SUB_CENTER_X.
typedef struct {
    /* 0x0 */ s16 x[2];
    /* 0x4 */ s16 y[2];
    /* 0x8 */ s16 shakeX; // what the shaking adds now
    /* 0xA */ s16 shakeY;
} SubScreen;

// Times in frames of the screen, but for seconds and minutes: both are the whole time that has passed, counted with 60
// frames to a second, also in PAL.
typedef struct {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 last;
    /* 0x08 */ s32 now;
    /* 0x0C */ s32 delta;
    /* 0x10 */ s32 seconds;
    /* 0x14 */ s32 minutes;
    /* 0x18 */ s32 elapsed;
    /* 0x1C */ s32 left;
    /* 0x20 */ s32 limit;
    /* 0x24 */ s32 endLeft; // until the overlay is left
} SubTimer;

typedef struct {
    /* 0x0 */ void* head;
    /* 0x4 */ void* tail;
} SubPrimSpan;

// The last letter or digit of every text of the display.
#if defined(RETAIL_PAL_FR)
#define SUB_COMPLETE_LAST 15
#define SUB_INCOMPLETE_LAST 17
#define SUB_TIME_LIMIT_LAST 10
#define SUB_PAUSE_LAST 4
#define SUB_QUIT_LAST 9
#define SUB_TARGET_LAST 9
#define SUB_SCORE_LAST 10
#elif defined(RETAIL_PAL_DE)
#define SUB_COMPLETE_LAST 13
#define SUB_INCOMPLETE_LAST 18
#define SUB_TIME_LIMIT_LAST 13
#define SUB_PAUSE_LAST 4
#define SUB_QUIT_LAST 10
#define SUB_TARGET_LAST 8
#define SUB_SCORE_LAST 10
#elif defined(SUB_SPANISH)
#define SUB_COMPLETE_LAST 14
#define SUB_INCOMPLETE_LAST 16
#define SUB_TIME_LIMIT_LAST 14
#define SUB_PAUSE_LAST 4
#define SUB_QUIT_LAST 9
#define SUB_TARGET_LAST 12
#define SUB_SCORE_LAST 10
#else
#define SUB_COMPLETE_LAST 14
#define SUB_INCOMPLETE_LAST 16
#define SUB_TIME_LIMIT_LAST 8
#define SUB_PAUSE_LAST 4
#define SUB_QUIT_LAST 7
#define SUB_TARGET_LAST 10
#define SUB_SCORE_LAST 9
#endif

// The parts of the display over the picture. A DR_MODE says where the texture of the next sprites is.
typedef struct {
    /* 0x00 */ DR_MODE mode;
    /* 0x0C */ SPRT sprite;
} SubModeSprite;

// A scale at the border with its title.
typedef struct {
    /* 0x00 */ DR_MODE titleMode;
    /* 0x0C */ SPRT title;
    /* 0x20 */ DR_MODE mode;
    /* 0x2C */ SPRT parts[7];
} SubGauge;

// A pointer on a scale with the number.
typedef struct {
    /* 0x00 */ SPRT pointer;
    /* 0x14 */ SPRT digits[4];
} SubReadout;

typedef struct {
    /* 0x00 */ DR_MODE barMode;
    /* 0x0C */ POLY_G4 bar;
    /* 0x30 */ DR_MODE mode;
    /* 0x3C */ SPRT frame;
} SubHullBar;

// A round instrument with a beam that runs over it.
typedef struct {
    /* 0x00 */ SPRT parts[2];
    /* 0x28 */ POLY_GT4 beam;
    /* 0x5C */ SPRT label;
} SubDial;

// The rectangle that makes the picture red when the battle is lost: its colour is added.
typedef struct {
    /* 0x0 */ DR_MODE mode;
    /* 0xC */ TILE tile;
} SubTint;

// The length of a primitive in words of the PS1, without its tag.
#define SUB_LENGTH(type) PACKET_WORDS(type)
// Puts a primitive at the head of an entry of the ordering table.
#define SUB_LINK(entry, prim, type)                                                                \
    do {                                                                                           \
        setlen(prim, SUB_LENGTH(type));                                                            \
        addPrim(entry, prim);                                                                      \
    } while (0)
// Two halfwords or four bytes at once, such as a place on the screen or a colour.
#define WORD(value) (*(s32*)&(value))
// Where a field is, for loads and stores in assembly that take an offset.
#define OFFSET_OF(type, field) ((s32)offsetof(type, field))
// The address that ends a list, and the tag of a primitive that is the last one.
#define SUB_LIST_END 0xFFFFFF
#define SUB_LAST_TAG(type) SUB_LIST_END, SUB_LENGTH(type)

// The commands of primitives in the word of their first colour. All but POLY_G3 are half transparent.
#define SUB_CODE_LINE_F2 0x42000000
#define SUB_CODE_LINE_F3 0x4A000000
#define SUB_CODE_POLY_F3 0x22000000
#define SUB_CODE_POLY_F4 0x2A000000
#define SUB_CODE_POLY_G3 0x30000000
#define SUB_CODE_POLY_G4 0x3A000000
#define SUB_LINE_END 0x55555555 // the end of a line of several points

#define SUB_PAUSED 1
#define SUB_FINISHED 2
#define SUB_ASK_QUIT 4 // in the pause of the later missions
#define SUB_QUIT_YES 8

#define g_SubSinCos g_GteSinCos // the sine is in the low half
#define SUB_SINCOS(angle) g_SubSinCos[SUB_FULL_ANGLE(angle)]
s16 g_SubAtan[1025];

// The table by its halves.
typedef struct {
    s16 sine;
    s16 cosine;
} SubSinCos;

#define SUB_SINCOS_PAIR(angle) (((SubSinCos*)g_SubSinCos)[SUB_FULL_ANGLE(angle)])

// Neighbours below are often single variables on purpose. As members of one structure the compiler reaches several of
// them through one register, and then a function that uses them differs: the sonar, the tubes, the counts of enemies,
// g_SubDrawPos and g_SubDrawRot, the buttons, the tables of the tilt, the axes, and g_SubBuffer with g_SubOtFar. The
// parts of the file of the level are single as well: with g_SubWaypoints in one structure, SubLoadLevel differs.

// Files.
extern SubFile g_SubMusicFiles[2];
extern SubFile g_SubTextTim;
extern SubFile g_SubGaugeTim;
// The place and the size of each level by turns. As SubFile, or as rows of two, SubLoadLevel differs.
#define SUB_FILE_LBA 0
#define SUB_FILE_SIZE 1
extern s32 g_SubLevelFiles[SUB_MISSIONS * 2];

// The buttons of the pads. In the last word of the first pad those of g_SubRepeatButtons repeat.
#define SUB_REPEAT_BUTTONS 5
#define SUB_REPEAT_DELAY 10 // the first repetition comes in the frame after so many
extern u16 g_SubPadHeld;
extern u16 g_SubPadLast;
extern u16 g_SubPadPressed;
extern u16 g_SubPadRepeated;
extern u16 g_SubPad2Held;
extern u16 g_SubPad2Last;
extern u16 g_SubPad2Pressed;
extern u16 g_SubPad2Repeated;
extern u16 g_SubRepeatTimers[SUB_REPEAT_BUTTONS + 1]; // the last entry of both is not used
extern u16 g_SubRepeatButtons[SUB_REPEAT_BUTTONS + 1];

extern u8 g_SubMission; // 0 in the story, then the levels of the Gold Saucer
extern s16 g_SubResult;
extern s32 g_SubEnd;
#ifdef RETAIL_JP
extern s32 g_SubRunning; // cleared when the main loop has to end
#endif
extern s32 g_SubPause;
extern SubTimer g_SubTimer;
extern s32 g_SubTimeBonus;
extern s16 g_SubBuffer;
extern s16 g_SubOtFar;  // where the drawing starts
extern s16 g_SubOtNear; // and where it ends; no code reads it
extern SubScreen g_SubScreen;
extern MATRIX g_SubZeroMatrix;
extern VECTOR g_SubAxisX; // all three point to the negative side
extern VECTOR g_SubAxisY;
extern VECTOR g_SubAxisZ;
VECTOR g_SubUp;
extern s32 g_SubFov; // the distance of the screen from the eye: the higher, the narrower is the view

// The squares whose columns and filled ground are drawn: the first and the last one, counted from that of viewPos of
// the player.
extern s16 g_SubWindowX[2];
extern s16 g_SubWindowZ[2];

// The searchlight of the player: it lights only the columns. Beyond its cone they are black, and
// beyond its distance they are not drawn.
typedef struct {
    /* 0x0 */ SVECTOR pos;
    /* 0x8 */ SVECTOR dir;
} SubLight;

extern SubLight g_SubLight; // SubMovePlayer moves it with the submarine
extern CVECTOR g_SubLightColor;
extern s32 g_SubLightFar;
extern s32 g_SubLightMinCos;
extern s16 g_SubLightFalloff[129]; // from the edge of the cone to its middle
extern u32 g_SubColumnColors[SUB_DEPTH_STEPS + 1];

// Square roots of 1 to 4, and what a vector of such a length is multiplied with.
extern u16 g_SubSqrt[192];
extern u16 g_SubInvSqrt[192];

// What the cosine of an angle must reach for "ahead of the player" and "aims at the player".
extern s32 g_SubAheadCos;
extern s32 g_SubAimCos;
extern s32 g_SubEnemyTotal;
extern s32 g_SubEnemySunk;
extern s32 g_SubEnemySinking;
extern s32 g_SubTotalEnemyHp;
extern s32 g_SubEnemiesFire;
extern s32 g_SubSeaBlend; // the filled squares of the sea floor are half transparent
extern SubTimInfo g_SubTextTimInfo;
extern SubTimInfo g_SubGaugeTimInfo;
extern s32 g_SubTubeTime;
extern s32 g_SubAlertVolume;

extern SubCamPreset g_SubCamPresets[SUB_CAMERAS + 1];

SubCamInterp g_SubCamInterp;
extern SubShake g_SubShake;
extern SubModel g_SubModels[4];

extern SubPlayer g_SubPlayer;
extern s32 g_SubSpeeds[SUB_SPEEDS];
extern s32 g_SubMisses; // torpedoes of the player that lost their target or did not reach it
extern s32 g_SubTubeSide;
extern s32 g_SubTubeUp;
extern s32 g_SubTrailTime;
extern u32 g_SubTrailHeads[5][4];                  // the colours of the front, four for each state of a torpedo
extern u32 g_SubTrailShades[SUB_TRAIL_POINTS + 1]; // from the front to the end
POLY_G4 g_SubTrailPrims[2][(SUB_TORPEDOES + 1) * SUB_TRAIL_POINTS];
// How the tilt of the camera and the roll of the submarine follow the 33 steps of a turn.
extern s16 g_SubTiltX[33];
extern s16 g_SubTiltY[33];
extern s16 g_SubTiltZ[33];
extern s16 g_SubRoll[33];
extern s32 g_SubSonarOn;
extern s32 g_SubSonarRange;
extern s32 g_SubSonarWidth;
extern s32 g_SubSonarSpeed;
extern s32 g_SubSonarDist;
extern SubEnemy g_SubEnemies[SUB_ENEMIES];
SubTorpedo g_SubTorpedoes[SUB_TORPEDOES];
SubMapCell g_SubMapCells[SUB_MAP_CELLS + 1]; // the sea floor reads one ahead
SVECTOR g_SubMinePlaces[SUB_MINES]; // the last number is that of the square

// The file of the level.
extern u8 g_SubFloorDepths[SUB_MAP_CELLS]; // a high number is deep
extern s32 g_SubTimeLimit;
extern s32 g_SubSeaLevel;
extern s32 g_SubMinDepth;
extern s32 g_SubMineCount;
extern s32 g_SubSonarAuto; // it is always on
extern SubTorpedoSpec g_SubPlayerSpec;
extern SubTorpedoSpec g_SubEnemySpec;
extern SubPlayerStart g_SubPlayerStart;
extern SubEnemyStart g_SubEnemyStarts[SUB_ENEMIES];
extern SubWaypoint g_SubWaypoints[SUB_WAYPOINTS];

u8 g_SubStoryMusic[8192];
u8 g_SubAlertMusic[2048];

// Drawing. The markers get smaller with the distance.
#define SUB_MARKER_SIZES 8
DRAWENV g_SubDrawEnvs[2];
DISPENV g_SubDispEnvs[2];
MATRIX g_SubViewMatrix;
extern SVECTOR g_SubDrawPos;
extern SVECTOR g_SubDrawRot;
POLY_G3 g_SubModelPrims[2][SUB_ENEMIES * SUB_MODEL_POLYS];
POLY_F4 g_SubColumnPrims[2][0x2000];
OT_TYPE g_SubOt[2][SUB_OT_LENGTH];
OT_TYPE g_SubHudOt[SUB_LAYERS];
OT_TYPE g_SubAlertOt[SUB_ALERT_LAYERS];
#ifndef RETAIL_JP
extern s16 g_SubMarkerSizes[SUB_MARKER_SIZES];
#endif
LINE_F3 g_SubDepthPrims[2][SUB_ENEMIES * (SUB_SEA_DEPTH / SUB_DEPTH_TICK + 2)];
LINE_F3 g_SubPlayerDepthPrims[2][32];
LINE_F3 g_SubMarkerPrims[2][SUB_ENEMIES * 2];
POLY_G3 g_SubPlayerPrims[2][SUB_MODEL_POLYS];
extern SubModeSprite g_SubAlertSprites[4];
extern SubGauge g_SubDepthGauge;
extern SubGauge g_SubSpeedGauge;
extern SPRT g_SubPitchGauge[4];
extern SubReadout g_SubDepthReadout;
extern SubReadout g_SubSpeedReadout;
extern SPRT g_SubCompass[3];
extern SubHullBar g_SubHullBar;
extern SubDial g_SubRightDial;
extern SubDial g_SubLeftDial;
extern SPRT g_SubLeftLamp[2]; // the second of each blinks
extern SPRT g_SubRightSignal[2];
extern SPRT g_SubLeftSignal[2];
extern SPRT g_SubTubeLamps[SUB_TUBES * 2];

// The picture of the beam of the right dial.
typedef struct {
    /* 0x0 */ s32 frame;
    /* 0x4 */ s32 picture; // see g_SubRadarTexture
} SubRadar;

extern u16 g_SubRadarTexture[6]; // the places of the beam of the right dial
extern SubRadar g_SubRadar;
extern s32 g_SubWaveFrame; // of the beam of the left dial; the sonar starts it anew
extern s32 g_SubLampFrame;
extern s32 g_SubRightSignalFrame;
extern s32 g_SubLeftSignalFrame;
extern SPRT g_SubClock[6];
extern SPRT g_SubHelp;
extern DR_MODE g_SubTextMode;
extern SubTint g_SubRedTint;
extern SPRT g_SubTextComplete[SUB_COMPLETE_LAST + 1];
extern SPRT g_SubTextIncomplete[SUB_INCOMPLETE_LAST + 1];
extern SPRT g_SubTextTimeLimit[SUB_TIME_LIMIT_LAST + 1];
extern SPRT g_SubTextPause[SUB_PAUSE_LAST + 1];
extern SPRT g_SubTextQuit[SUB_QUIT_LAST + 1];
extern SPRT g_SubTextTarget[SUB_TARGET_LAST + 1]; // with the sunk and all enemies
extern SPRT g_SubTextScore[SUB_SCORE_LAST + 1];
extern SubPrimSpan g_SubHudPrims[SUB_LAYERS];
extern SubPrimSpan g_SubMessagePrims[SUB_MESSAGES];

// The number of the square at a place, or of the nearest one of the map.
static inline s32 SubCellAt(s32 x, s32 z) {
    x = (x + SUB_SEA_HALF) / SUB_CELL_SIZE;
    if (x < 0) {
        x = 0;
    }
    if (x > SUB_MAP_SIDE - 1) {
        x = SUB_MAP_SIDE - 1;
    }
    z = (SUB_SEA_HALF - z) / SUB_CELL_SIZE;
    if (z < 0) {
        z = 0;
    }
    if (z > SUB_MAP_SIDE - 1) {
        z = SUB_MAP_SIDE - 1;
    }
    return z * SUB_MAP_SIDE + x;
}

u16 SubMain(u8 mission);
void SubStartPlayer(SubPlayerStart* start);
void SubListMines(s32 count);
void SubControlPlayer(void);
void SubMovePlayer(void);
void SubProbePlayer(void);
void SubDrawPlayerDepth(void);
void SubDrawMines(void);
void SubUpdateTorpedoes(void);
void SubDrawTrails(void);
void SubDrawSeaFloor(void);
void SubUpdateHud(void);
void SubUpdateShake(void);
void SubLoadTextures(void);
void SubLoadLevel(u8 mission);
void SubInitDraw(void);
void SubReadPads(void);
void SubUpdateView(void);
void SubRotMatrix(SVECTOR* rot, MATRIX* mat);
void SubRotInView(SVECTOR* rot, MATRIX* mat);
void SubRotPlayer(SVECTOR* rot, SVECTOR* axes);
void SubRotTorpedo(SVECTOR* rot, SVECTOR* axes);
void SubStartEndCamera(void);
void SubStepCamera(void);
void SubTrimOt(void);
POLY_F4* SubDrawColumns(void);
void SubUpdateColumns(void);
void SubAimEnemies(void);
void SubUpdateEnemies(void);
void SubUpdateLock(void);
void SubDrawDepthLines(void);
void SubAimTorpedoes(void);
void SubFireTorpedo(void);
void SubSteerTorpedo(SubTorpedo* torpedo);
void SubLocateTorpedo(SubTorpedo* torpedo);
void SubDrawMarkers(void);
void SubInitEnemies(SubEnemyStart* start);
void SubInitHud(void);
void SubLoadMusic(u8 mission); // the mission is not used
void SubLoadTim(u8* buf, SubTimInfo* info);
void SubInitMapCells(void);
void SubPlaceMines(s16 count);
void SubInitTorpedoes(void);
void SubInitWaypoints(SubWaypoint* wp);
void SubDrawEnemies(void);
POLY_G3* SubDrawModel(POLY_G3* poly, SubModel* model);
void SubPushTrail(SubTorpedo* torpedo);
void SubStartCameraPreset(s32 idx);
void SubSetHudLayer(u32 idx, s32 enable);
void SubShowMessage(s32 idx);
void SubShowSecondMessage(s32 idx);
void SubSetSunkCount(void);
void SubMarkQuitChoice(int yes);
void SubUpdateAlertPrims(void);
void SubUpdateScoreHud(void);
void SubUpdateEnemySound(void);
void SubUpdateTorpedoSound(void);

#endif
