#ifndef CHOCOBO_RETAIL_H
#define CHOCOBO_RETAIL_H

#include <main/sysmenu.h>
#include <menu/menu.h>
#define KAWAI_STATE_DEFINED
#include "../kawai_model.h"
#undef g_KawaiBufferIndex
#undef g_KawaiOt
#define g_KawaiBufferIndex (&g_ChocoboDrawState.index)
#define g_KawaiOt ((OT_TYPE*)g_ChocoboDrawState.cur)

// Shared by the original Japanese build and the later retail releases.
// Race, camera and betting logic based on the US routines in Xeeynamo/ff7-decomp.
#define NUM_CHOCOBO 6

// The translations for Germany, France and Spain differ from the English versions in more than the texts.
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define CHOCOBO_TRANSLATED
#endif

// The bytes of Savemap.memory_bank_3 that pass between the field scripts and the race. The race data of the
// player's bird begin at the top speed.
enum ChocoboFieldVars {
    CHOCOBO_VAR_NAME = BANK3_CHOCOBO_NAME, // Six letters
    CHOCOBO_VAR_RIDER = 6,
    CHOCOBO_VAR_COURSE = 7,
    CHOCOBO_VAR_NO_BETTING = 8, // The player races; the race has no bet menu and no result screen.
    CHOCOBO_VAR_PLAYER_RACING = 9,
    CHOCOBO_VAR_TOP_SPEED = 10,
    CHOCOBO_VAR_RUN_SPEED = 12,
    CHOCOBO_VAR_ACCELERATION = 14,
    CHOCOBO_VAR_COOPERATION = 15,
    CHOCOBO_VAR_INTELLIGENCE = 16,
    CHOCOBO_VAR_COLOR = 17, // enum ChocoboColor
    CHOCOBO_VAR_PERSONALITY = 18,
    CHOCOBO_VAR_SPECIAL_RIVAL = 22, // Teioh and Joe take part.
    CHOCOBO_VAR_CLASS = 23,
    CHOCOBO_VAR_PLACE = 25, // Result: 0 is the first place.
    CHOCOBO_VAR_STAMINA = 26,
    CHOCOBO_VAR_PRIZE = 28 // Result: the number of the prize that was won.
};

enum ChocoboColor { CHOCOBO_YELLOW, CHOCOBO_GREEN, CHOCOBO_BLUE, CHOCOBO_BLACK, CHOCOBO_GOLD, NUM_CHOCOBO_COLORS };

enum ChocoboRaceClass { CHOCOBO_CLASS_C, CHOCOBO_CLASS_B, CHOCOBO_CLASS_A, CHOCOBO_CLASS_S, NUM_CHOCOBO_CLASSES };

enum ChocoboRaceStyle {
    RACE_STYLE_FOLLOW, // Runs at runSpeed to five quarters of it. Its chase of the leader never starts.
    RACE_STYLE_LAST,   // Dashes when it is the last one.
    RACE_STYLE_LEAD,   // Uses two thirds of its stamina from the start.
    RACE_STYLE_SPURT,  // Like RACE_STYLE_FOLLOW, but returns to its own lane faster in the final spurt.
    NUM_RACE_STYLES
};

enum ChocoboPersonality {
    PERSONALITY_NORMAL,
    PERSONALITY_LAZY, // Runs slower behind the first two.
    PERSONALITY_WILD  // Dashes when it disobeys the player, and looks like it after the finish.
};

// What a part of a Japanese name does to its racer, see ChocoboApplyNameEffect.
enum ChocoboNameEffect {
    NAME_EFFECT_NONE,
    NAME_EFFECT_LATE_SPURT,
    NAME_EFFECT_STAMINA,
    NAME_EFFECT_EARLY_SPURT,
    NAME_EFFECT_WILD,
    NAME_EFFECT_NO_SPURT,
    NAME_EFFECT_CLEVER,
    NAME_EFFECT_UNUSED,
    NAME_EFFECT_TIRED,
    NAME_EFFECT_WATER,
    NAME_EFFECT_ROUGH,
    NAME_EFFECT_FAST_START,
    NAME_EFFECT_STEADY,
    NAME_EFFECT_WORST_LINE,
};

// The model file holds the six birds, the riders, and the props of the course.
enum ChocoboModel {
    MODEL_PLAYER = 6, // Cloud, Cid and Tifa
    MODEL_JOE = 9,
    MODEL_JOCKEY = 10, // Six of them
    MODEL_PROPS = 16
};

// The rotation that makes a model of the race stand upright, in 256ths of a circle.
#define MODEL_UPRIGHT_X 0xC0
#define MODEL_UPRIGHT_Z 0x80

// The animations of the birds and the riders.
enum ChocoboAnimation {
    CHOCOBO_ANIM_RUN,
    CHOCOBO_ANIM_DASH,
    CHOCOBO_ANIM_WIN,
    CHOCOBO_ANIM_STAND,
    CHOCOBO_ANIM_LOSE,
    CHOCOBO_ANIM_TIRED,
    NUM_CHOCOBO_ANIMS
};

typedef struct {
    /* 0x00 */ s16 segment;
    /* 0x02 */ s16 nextSegment;
    /* 0x04 */ s16 speed;
    /* 0x06 */ s16 raceStyle;     // enum ChocoboRaceStyle
    /* 0x08 */ SVECTOR smoothPos; // Only the height is used.
    /* 0x10 */ SVECTOR pos;
    /* 0x18 */ VECTOR fraction; // Of the position, in 4096ths.
    /* 0x28 */ SVECTOR next;    // Where the racer enters nextSegment.
    /* 0x30 */ SVECTOR heading; // Turns towards targetHeading.
    /* 0x38 */ SVECTOR targetHeading;
    /* 0x40 */ SVECTOR startPos;
    /* 0x48 */ s16 dashTime;    // In segments. A dash uses topSpeed and costs stamina.
    /* 0x4A */ s16 smoothLane;  // No code reads it.
    /* 0x4C */ s16 personality; // enum ChocoboPersonality
    /* 0x4E */ s16 targetSpeed; // paceSpeed follows it as fast as the acceleration allows.
    /* 0x50 */ s16 laneBias;    // Added to a change of the lane that laneStep cuts. No code sets it.
    /* 0x52 */ s16 racingLine;  // 0 is the line of the cleverest birds, 3 the worst one.
    /* 0x54 */ s16 paceSpeed;   // Speed without the effects of the course.
    /* 0x56 */ s16 runSpeed;
    /* 0x58 */ s16 topSpeed;
    /* 0x5A */ s16 speedChange; // Percent that targetSpeed gains at each segment, counted down to 0.
    /* 0x5C */ s16 unusedSkill; // An eighth of the intelligence.
    /* 0x5E */ s16 acceleration;
    /* 0x60 */ s16 autoControl; // The bird runs by itself. Select switches it for the player.
    /* 0x62 */ s16 cooperation; // Chance in 64ths that the bird obeys.
    /* 0x64 */ s16 intelligence;
    /* 0x66 */ s16 laneStep; // Largest change of the lane at one segment.
    /* 0x68 */ s32 stamina;
    /* 0x6C */ s32 maxStamina;
    /* 0x70 */ s16 finishPlace;   // 1 to 6, or 0 before the finish.
    /* 0x72 */ s16 animationTime; // In 256ths of a frame.
    /* 0x74 */ s16 riderTime;     // No code reads it.
    /* 0x76 */ s16 animationStep;
    /* 0x78 */ s16 lastAnimation;
    /* 0x7A */ u8 pad7A[2];
    /* 0x7C */ s16 laneWeight; // Place between the right side p1 (0) and the left side p0 (LANE_SCALE) of the course.
    /* 0x7E */ s16 finished;
    /* 0x80 */ s16 animation;    // enum ChocoboAnimation
    /* 0x82 */ s16 rank;         // 0 is the leader.
    /* 0x84 */ s16 stuckTime;    // Frames since the last new segment. After 16 the bird is put back on the course.
    /* 0x86 */ s16 slowSurfaces; // The ChocoboSurface bits that slow the bird down.
    /* 0x88 */ u8 name[8];
    /* 0x90 */ s16 riderModel;
    /* 0x92 */ s16 mountModel;
    /* 0x94 */ s16 cryDelay;     // Frames until the first bird, that of a racing player, can cry again at a push.
    /* 0x96 */ s16 spurtLane;    // The lane at the start, taken again in the final spurt.
    /* 0x98 */ s16 spurtSegment; // The final spurt starts here.
    /* 0x9A */ s16 canSpurt;
    /* 0x9C */ s16 unusedEffect; // Set by a name effect.
    /* 0x9E */ s16 unusedFlag;   // Only cleared.
    /* 0xA0 */ s16 fastStart;    // A long and very fast dash after the start.
    /* 0xA2 */ s16 steadySpeed;  // Always runs at runSpeed when it does not dash.
} Chocobo;

// SURFACE_CULL_BACK does not change the ground: the back sides of the primitives are not drawn.
// Green and blue birds each ignore one of the other two, black and gold ones both.
enum ChocoboSurface { SURFACE_WATER = 1, SURFACE_ROUGH = 2, SURFACE_CULL_BACK = 0x80 };

enum ChocoboSegmentFlags { SEGMENT_BACKDROP = 1, SEGMENT_TINT = 2 };

typedef struct {
    /* 0x00 */ SVECTOR p0; // Left side. pad: number of a sound of the course, counted from 1, or 0
    /* 0x08 */ SVECTOR p1; // Right side. pad: prop whose animation starts, see ChocoboStartProp, or 0
    /* 0x10 */ s8 event;   // Camera event that the first racer starts, counted from 1, or 0.
    /* 0x11 */ u8 prop;    // Number of the prop that stands here, counted from 1, or 0.
    /* 0x12 */ u8 visibleCount;
    /* 0x13 */ s8 surface; // enum ChocoboSurface
    /* 0x14 */ u8 r;       // Colour of the background and of the tint.
    /* 0x15 */ u8 g;
    /* 0x16 */ u8 b;
    /* 0x17 */ u8 flags; // enum ChocoboSegmentFlags
} ChocoboTrackSegment;

enum ChocoboCameraType {
    CAMERA_CHASE = -1,
    CAMERA_CHASE_2, // The same as CAMERA_CHASE.
    CAMERA_FIXED,   // The eye stands still and looks at the racer, or at a fixed target.
    CAMERA_RIDE,    // The eye moves along the course from the segment of the event.
    CAMERA_ORBIT,   // The eye circles around the racer.
    CAMERA_FINISH = 10
};

// Speed of a riding camera in relation to its racer. A fixed camera only follows the racer when it is not 0.
enum ChocoboCameraSpeed { CAMERA_SPEED_0, CAMERA_SPEED_HALF, CAMERA_SPEED_SAME, CAMERA_SPEED_DOUBLE };

// Placed cameras of the course; they are only used in races without the player.
typedef struct {
    /* 0x00 */ s8 type;      // enum ChocoboCameraType
    /* 0x01 */ s8 speedMode; // enum ChocoboCameraSpeed
    /* 0x02 */ s16 height;
    /* 0x04 */ SVECTOR eye;    // pad: first visible segment; start of a ride. For CAMERA_ORBIT see its case.
    /* 0x0C */ SVECTOR target; // pad: last visible segment
} ChocoboTrackEvent;

// The camera that follows the racers. The race only uses the second one.
typedef struct {
    /* 0x0 */ s16 eyeHeight;
    /* 0x2 */ s16 targetHeight;
    /* 0x4 */ s16 distanceShift;
} ChocoboChaseCamera;

enum ChocoboPropFlags { PROP_SEMI_TRANS = 1, PROP_LOOP = 2 };

// A model that stands beside the course.
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 flags; // enum ChocoboPropFlags
    /* 0x8 */ s16 step;  // Frames of the animation in each frame of the race.
    /* 0xA */ s16 frame;
    /* 0xC */ u8 rotX;
    /* 0xD */ u8 rotY;
    /* 0xE */ u8 rotZ;
    /* 0xF */ u8 model;
} ChocoboTrackProp;

// The place of the pad of a SVECTOR carries part of the colours.
typedef struct {
    s16 vx, vy, vz;
    u16 color;
} ChocoboCourseVertex;

typedef struct {
    ChocoboCourseVertex vertex[3];
    u32 color;
} ChocoboCourseTri;

typedef struct {
    ChocoboCourseVertex vertex[4];
    u32 color3;
    u32 color0;
} ChocoboCourseQuad;

typedef struct {
    s16 x, y, z;
    u16 clut, tpage;
    s16 width, height;
    u16 uv1, uv3, uv0, uv2;
} ChocoboCourseSprite;

// The sky and the distant view.
typedef struct {
    /* 0x00 */ SVECTOR v[3];
    /* 0x18 */ u32 rgb[3];
} ChocoboBackdropTri;

// Sound command that starts when the camera passes a segment in a race with the player.
typedef struct {
    /* 0x0 */ u16 opcode;
    /* 0x2 */ u16 params[6];
    /* 0xE */ u8 padE[2];
} ChocoboTrackSound;

// The lanes that the racers aim at in a segment, and the 1024ths of their speed that they gain there.
typedef struct {
    /* 0x0 */ u8 lane[4];
    /* 0x4 */ s8 speed[4];
} ChocoboRacingLines;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 spurtSegment;
    /* 0x08 */ u32 segments; // ChocoboTrackSegment
    /* 0x0C */ s32 quadCount;
    /* 0x10 */ u32 quads; // ChocoboCourseQuad
    /* 0x14 */ s32 triangleCount;
    /* 0x18 */ u32 triangles; // ChocoboCourseTri
    /* 0x1C */ u32 commandOffsets; // s16. Of the first command of each segment.
    /* 0x20 */ u32 commands; // u32. The primitives of the course, see ChocoboDrawTrackSegmentRange.
    /* 0x24 */ s16 backdropCount;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ u32 backdrop; // ChocoboBackdropTri
    /* 0x2C */ s32 spriteCount;
    /* 0x30 */ u32 sprites; // ChocoboCourseSprite
    /* 0x34 */ u32 racingLines; // ChocoboRacingLines
    /* 0x38 */ u32 events; // ChocoboTrackEvent
    /* 0x3C */ u32 propCount;
    /* 0x40 */ u32 props; // ChocoboTrackProp
    /* 0x44 */ u32 sounds; // ChocoboTrackSound
} ChocoboTrack; // the file, with addresses of the PS1
#define TRACK_PART(type, part) ((type*)HostPtr(g_ChocoboTrack->part))

// Ranges of the random speeds of the rivals in each class.
typedef struct {
    s16 dash, dashRange;
    s16 run, runRange;
} ChocoboClassSpeed;

// Bias that a light adds to the colours of a model.
typedef struct {
    s8 r, g, b, pad;
} ChocoboLight;

// Index of g_ChocoboPrizeNames. CHOCOBO_VAR_PRIZE gets the number of the won prize.
enum ChocoboPrizeId {
    PRIZE_SPRINT_SHOES,
    PRIZE_COUNTER,
    PRIZE_MAGIC_COUNTER,
    PRIZE_PRECIOUS_WATCH,
    PRIZE_CATS_BELL,
    PRIZE_ENEMY_AWAY,
    PRIZE_SNEAK_ATTACK,
    PRIZE_CHOCOBRACELET,
    PRIZE_ETHER,
    PRIZE_ELIXIR,
    PRIZE_HERO_DRINK,
    PRIZE_BOLT_PLUME,
    PRIZE_FIRE_FANG,
    PRIZE_ANTARCTIC_WIND,
    PRIZE_SWIFT_BOLT,
    PRIZE_FIRE_VEIL,
    PRIZE_ICE_CRYSTAL,
    PRIZE_MEGALIXIR,
    PRIZE_TURBO_ETHER,
    PRIZE_POTION,
    PRIZE_PHOENIX_DOWN,
    PRIZE_HYPER,
    PRIZE_TRANQUILIZER,
    PRIZE_HI_POTION,
    NUM_CHOCOBO_PRIZES
};

typedef struct {
    /* 0x0 */ u8 id;        // enum ChocoboPrizeId
    /* 0x1 */ u8 bonusOnly; // Needs g_ChocoboBonusFlag.
    /* 0x2 */ u8 unused;    // 2 to 30. No code reads it.
    /* 0x3 */ u8 exclusive; // A race offers at most one of these, as the rarest prize.
} ChocoboPrize;

// The pool of a class starts with the number of its prizes.
typedef union {
    ChocoboPrize prize;
    s32 count;
} ChocoboPoolEntry;

// The class C pool changed in translation.
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define CHOCOBO_C_PRIZES 9
#else
#define CHOCOBO_C_PRIZES 10
#endif
#define CHOCOBO_B_PRIZES 15
#define CHOCOBO_A_PRIZES 20
#define CHOCOBO_S_PRIZES 22

#if defined(RETAIL_JP_INT) || defined(RETAIL_JP)
#define CHOCOBO_PRIZE_STRIDE 16
#define CHOCOBO_PRIZE_NAME_LEN 9
#elif defined(RETAIL_PAL_FR)
#define CHOCOBO_PRIZE_STRIDE 18
#define CHOCOBO_PRIZE_NAME_LEN 18
#elif defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define CHOCOBO_PRIZE_STRIDE 17
#define CHOCOBO_PRIZE_NAME_LEN 17
#else
#define CHOCOBO_PRIZE_STRIDE 16
#define CHOCOBO_PRIZE_NAME_LEN 16
#endif

// Letters in the name of a racer.
#define CHOCOBO_NAME_LEN 6

#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
// Six kana without a terminator. The game joins the start of one name and the end of another one;
// each half also gives the racer an effect.
typedef struct {
    /* 0x0 */ u8 name[CHOCOBO_NAME_LEN];
    /* 0x6 */ u8 effects[2]; // enum ChocoboNameEffect
} ChocoboName;
#endif

typedef struct {
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
    ChocoboName names[33];
#elif defined(RETAIL_PAL_FR)
    u8 names[39][10];
#elif defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
    u8 names[41][8];
#else
    u8 names[44][8];
#endif
    u16 acos[8192];
} ChocoboRacerData;

#define CHOCOBO_BET_COLUMNS 5
#define CHOCOBO_BET_ROWS 3
#define CHOCOBO_BET_PANELS 10 // In each class
#define CHOCOBO_RESULT_PANELS 9
#define CHOCOBO_BET_PRIZES 3 // Different prizes of a race
#define CHOCOBO_MAX_BETS 3

// A ticket of the bet board turns around its vertical axis: one side closes, then the other one opens.
enum ChocoboTicketPhase {
    TICKET_HIDDEN,
    TICKET_FRONT,
    TICKET_BACK,
    TICKET_CLOSE_FRONT,
    TICKET_OPEN_FRONT,
    TICKET_CLOSE_BACK,
    TICKET_OPEN_BACK
};

enum ChocoboTicketRequest {
    TICKET_REQUEST_NONE,
    TICKET_REQUEST_SELECT,
    TICKET_REQUEST_CLEAR,
    TICKET_REQUEST_DONE = 0xFF
};

typedef struct {
    /* 0x0 */ s16 phase; // enum ChocoboTicketPhase
    /* 0x2 */ u8 width;  // Half of what is visible, 0 to TICKET_OPEN_WIDTH
    /* 0x3 */ u8 prizeVisible;
    /* 0x4 */ u8 back;    // The unselected side is up.
    /* 0x5 */ u8 request; // enum ChocoboTicketRequest
    /* 0x6 */ u8 prizeId;
    /* 0x7 */ u8 prizeGroup;
} ChocoboTicket;

// The two racers of a ticket and its place on the board.
typedef struct {
    s16 first;
    s16 second;
    s16 column;
    s16 row;
} ChocoboBetPair;

// Drawing
#define CHOCOBO_SCREEN_DISTANCE 270 // For SetGeomScreen

// The first word of a textured primitive that is drawn in its own colours: a neutral grey and the primitive code.
#define GREY_PRIM(code) (((code) << 24) | 0x808080)

// The primitive codes of the packets that the race and the bet screens fill themselves.
enum ChocoboPrimCode {
    PRIM_FT3 = 0x24,
    PRIM_F4_SEMI = 0x2A,
    PRIM_FT4 = 0x2C,
    PRIM_FT4_SEMI = 0x2E,
    PRIM_SPRT = 0x64,
    PRIM_SPRT_SEMI = 0x66,
    PRIM_SPRT_16 = 0x7C
};

// Initializer of a SPRT in its own colours. It has no texture page: a textured polygon before it sets that.
#define CHOCOBO_SPRITE(code, x, y, u, v, clut, w, h) {PACKET_TAG(4), 0x80, 0x80, 0x80, code, x, y, u, v, clut, w, h}

// One pool holds the primitives of the course and the HUD, or of the bet screen, whatever their kind.
typedef union {
    POLY_FT4 ft4;
    POLY_FT3 ft3;
    POLY_G4 g4;
    POLY_G3 g3;
    POLY_F4 f4;
    SPRT sprt;
    SPRT_16 sprt16;
} ChocoboPrim;

#define CHOCOBO_PRIMS 2500
#define CHOCOBO_BACKDROP_PRIMS 250

typedef struct {
    /* 0x00000 */ OT_TYPE ot[0x1000];
    /* 0x04000 */ OT_TYPE menuOt[4];
    /* 0x04010 */ ChocoboPrim prims[CHOCOBO_PRIMS];
    /* 0x1C6B0 */ POLY_F4 racerMarkers[NUM_CHOCOBO];
    /* 0x1C740 */ POLY_FT4 courseMap;
    /* 0x1C768 */ u8 unused1[sizeof(POLY_F4)]; // No code uses it: only its size is known.
    /* 0x1C780 */ POLY_F4 gaugeFill;
    /* 0x1C798 */ u8 unused2[sizeof(POLY_FT4)]; // The same.
    /* 0x1C7C0 */ POLY_FT4 gaugeFrame;
    /* 0x1C7E8 */ OT_TYPE backdropOt[4]; // Drawn before ot.
    /* 0x1C7F8 */ POLY_G3 backdropPrims[CHOCOBO_BACKDROP_PRIMS];
    /* 0x1E350 */ POLY_F4 tint; // Transparent colour over the whole screen.
    /* 0x1E368 */ POLY_FT4 ticketCards[CHOCOBO_BET_COLUMNS][CHOCOBO_BET_ROWS];
    /* 0x1E5C0 */ POLY_FT4 ticketPairs[CHOCOBO_BET_COLUMNS][CHOCOBO_BET_ROWS];
    /* 0x1E818 */ POLY_FT4 ticketPrizes[CHOCOBO_BET_COLUMNS][CHOCOBO_BET_ROWS];
    /* 0x1EA70 */ DRAWENV draw;
    /* 0x1EACC */ DISPENV disp;
} ChocoboGpuBuffer;

typedef struct {
    /* 0x0 */ u8 index;
    /* 0x1 */ u8 otBits;
    /* 0x2 */ u8 pad2[2];
    /* 0x04 */ ChocoboGpuBuffer* cur;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ DRAWENV draw[2];
    /* 0xC4 */ DISPENV disp[2];
} ChocoboDrawState;

// Sixteen BGR555 entries per racer, transferred as 32-bit words.
#define CHOCOBO_CLUT_WORDS 8

// The end and the step of g_ChocoboFadeAlpha.
#define CHOCOBO_FADE_BLACK 0x100
#define CHOCOBO_FADE_STEP 0x10

// Fixed places in RAM. The textures are loaded to the place of the course before it.
#define CHOCOBO_TRACK_ADDRESS PSX_RAM(0x80110000)
#define CHOCOBO_MODEL_ADDRESS PSX_RAM(0x80190000)

// The packets of the models follow the model file of the course.
#define COURSE_A_MODELS_SIZE 0x1E800
#define COURSE_B_MODELS_SIZE 0x1E000

// The race borrows the packet memory of the menu for its four AKAO tracks.
#define CHOCOBO_MUSIC(offset) ((u8*)g_MenuPolyBuffers[1] + (offset))
#define CHOCOBO_MUSIC_RACE CHOCOBO_MUSIC(0x2000)
#define CHOCOBO_MUSIC_BET CHOCOBO_MUSIC(0x3000)
#define CHOCOBO_MUSIC_WON CHOCOBO_MUSIC(0x4000) // Also after a race that the player only watched.
#define CHOCOBO_MUSIC_LOST CHOCOBO_MUSIC(0x4800)

// race_tables.c
extern u8* g_ChocoboLightParams;
extern FieldModelData* g_ChocoboModelData;
extern ChocoboLight g_ChocoboMountLight[NUM_CHOCOBO];
extern ChocoboLight g_ChocoboPlayerLight[NUM_CHOCOBO_COLORS];
extern ChocoboLight g_ChocoboPlayerLightAlt[NUM_CHOCOBO_COLORS];
extern POLY_FT4 g_ChocoboCourseMapTemplate;
extern POLY_FT4 g_ChocoboGaugeFrameTemplate;
extern ChocoboClassSpeed g_ChocoboClassSpeeds[NUM_CHOCOBO_CLASSES];

// camera_goal.c
extern SVECTOR g_ChocoboEyeGoal;
extern SVECTOR g_ChocoboTargetGoal;
extern s32 g_ChocoboEventPending;
extern ChocoboChaseCamera g_ChocoboChaseCameras[3];

// racer_palettes.c
extern u32 g_ChocoboDefaultCluts[NUM_CHOCOBO * CHOCOBO_CLUT_WORDS];
extern u32 g_ChocoboSpecialCluts[4][CHOCOBO_CLUT_WORDS];

// hud_tables.c
extern CVECTOR g_ChocoboMarkerColors[NUM_CHOCOBO];
extern CVECTOR g_ChocoboPlayerMarkerColors[NUM_CHOCOBO_COLORS];
extern s32 g_ChocoboMoodFrames[NUM_CHOCOBO_ANIMS];
extern s32 g_ChocoboFinishFrames[NUM_CHOCOBO];
extern SPRT g_ChocoboTopTwoSprites[2];
extern POLY_FT4 g_ChocoboAutoModeSign;
extern POLY_FT4 g_ChocoboManualModeSign;
extern s32 g_ChocoboPlaceY[NUM_CHOCOBO];

// bet_tables.c
extern s32 g_ChocoboBetCost[NUM_CHOCOBO_CLASSES][CHOCOBO_MAX_BETS + 1];
extern RECT g_ChocoboBetScreen;
extern s32 g_ChocoboPreviewPitch;
extern s32 g_ChocoboPreviewYaw;
extern s32 g_ChocoboPreviewRoll;
extern POLY_F4 g_ChocoboFadePoly;
extern s32 g_ChocoboResultRows[NUM_CHOCOBO];
extern ChocoboBetPair g_ChocoboBetPairs[CHOCOBO_BET_COLUMNS * CHOCOBO_BET_ROWS];
extern SPRT g_ChocoboBetBackground;
extern SPRT g_ChocoboBetBackgroundRight;
extern POLY_FT3 g_ChocoboTexturePage;
extern s32 g_ChocoboPreviewFrame;
extern POLY_FT4 g_ChocoboBetPanels[NUM_CHOCOBO_CLASSES * CHOCOBO_BET_PANELS];
extern POLY_FT4 g_ChocoboResultPanels[NUM_CHOCOBO_CLASSES * CHOCOBO_RESULT_PANELS];

// prizes.c
extern u8 g_ChocoboTeiohName[8];
extern ChocoboPoolEntry g_ChocoboPrizeTableS[1 + CHOCOBO_S_PRIZES];
extern ChocoboPoolEntry g_ChocoboPrizeTableA[1 + CHOCOBO_A_PRIZES];
extern ChocoboPoolEntry g_ChocoboPrizeTableB[1 + CHOCOBO_B_PRIZES];
extern ChocoboPoolEntry g_ChocoboPrizeTableC[1 + CHOCOBO_C_PRIZES];

// names.c
extern u8 g_ChocoboPrizeNames[NUM_CHOCOBO_PRIZES][CHOCOBO_PRIZE_STRIDE];
extern ChocoboRacerData g_ChocoboRacerData;

// gpu_buffer.c
extern ChocoboDrawState g_ChocoboDrawState;

// The variables from here on have no initial values. ChocoboInit clears the memory between these two marks, which does
// not hold all of them.

// The frame
ChocoboGpuBuffer g_ChocoboBuffers[2];
ChocoboGpuBuffer* g_ChocoboCurBuf;
s32 g_ChocoboPrimCount;
s32 g_ChocoboFrame;
u32 g_ChocoboButtons; // The first pad in the low half, the second in the high half.
u32 g_ChocoboPreviousButtons;
s32 g_ChocoboFadeAlpha; // Subtracted from the colours of the screen, up to CHOCOBO_FADE_BLACK.
s32 g_ChocoboFadeSpeed;
// Display lines since the last frame, before and after the wait for the GPU, and at the start of the next frame.
s16 g_ChocoboDrawStart;
s16 g_ChocoboDrawEnd;
s16 g_ChocoboDrawNext; // No code reads it.

// The race
s32 g_ChocoboRaceClass;    // enum ChocoboRaceClass
s32 g_ChocoboPlayerRacing; // -1, or 0 when the player only bets.
s32 g_ChocoboRaceTime;     // In frames.
s32 g_ChocoboRaceStarted;  // Set on frame 60.
s32 g_ChocoboFinalSpurt;   // Set when a racer spurts. No code reads it.
s32 g_ChocoboFinishTime;   // Grows by the number of racers that stand still after the finish.
s32 g_ChocoboCanSkip;      // Set when the second racer has finished.
ChocoboTrack* g_ChocoboTrack;
ChocoboTrackSegment* g_ChocoboSegments; // Of g_ChocoboTrack
s32 g_ChocoboSegCount;
Chocobo g_ChocoboRacers[NUM_CHOCOBO + 1]; // The last one only carries the camera.
s32 g_ChocoboLastRacerId;
s32 g_ChocoboAnimationDivisor; // The animation of a runner advances by its speed divided by this.
s32 g_ChocoboRacerVisible[NUM_CHOCOBO];
s32 g_ChocoboRacerDepth[NUM_CHOCOBO];
// The birds in the running order
SPRT g_ChocoboFaceSprites[NUM_CHOCOBO];
SPRT g_ChocoboNumberSprites[NUM_CHOCOBO];
// Cleared before the race. No code reads them.
s32 g_ChocoboBetState;
s16 g_ChocoboState0;
s16 g_ChocoboState1;
s16 g_ChocoboState2;

// The models
u8* g_ChocoboNextPacket;
ChocoboLight g_ChocoboLightColors[NUM_CHOCOBO]; // The light of each bird. No code reads it.
FieldModel* g_ChocoboDrawQueue[32];
s32 g_ChocoboDrawCount; // Models in g_ChocoboDrawQueue.

// The camera
MATRIX g_ChocoboWorldMatrix;
s32 g_ChocoboFocusRacer;  // The camera follows this racer; the bet menu shows it.
s32 g_ChocoboAnchorRacer; // The camera anchor was last placed at this racer.
s32 g_ChocoboFinishCameraRacer;
s32 g_ChocoboFirstVisibleSegment;
s32 g_ChocoboLastVisibleSegment;
s32 g_ChocoboChaseCamera; // Index of the chase camera; always 1.
// The first Japanese version has no smooth camera: it does not use SnapCamera, Eye and Target.
s32 g_ChocoboSnapCamera;   // The eye and the target jump to their goals.
s32 g_ChocoboCameraGround; // Height at the anchor, measured from the segment of the focus racer, smoothed.
SVECTOR g_ChocoboEye;
SVECTOR g_ChocoboTarget;
ChocoboTrackEvent g_ChocoboEvent;
// Notes about the events. No code reads them.
s32 g_ChocoboEventIndex;
s32 g_ChocoboEventRacer;
s16 g_ChocoboQueuedEvent;
s16 g_ChocoboQueuedRacer;

// The bets
s32 g_ChocoboBonusFlag;              // Opens the prizes with bonusOnly.
ChocoboPoolEntry* g_ChocoboPrizePtr; // The first prize in the pool of the class
s32 g_ChocoboPrizeIds[CHOCOBO_BET_PRIZES];
ChocoboTicket g_ChocoboTickets[CHOCOBO_BET_COLUMNS][CHOCOBO_BET_ROWS];
s32 g_ChocoboBetBlink;
s32 g_ChocoboBetCursorVisible;
s32 g_ChocoboBetColumn;
s32 g_ChocoboBetRow;
s32 g_ChocoboPreviewX;
s32 g_ChocoboPreviewY;
s32 g_ChocoboPreviewZ;
u32* g_ChocoboGilPtr;

// bet.c
void ChocoboBetMenu(void);
void ChocoboDrawBetNumber(u32 number, s32 x, s32 y);
void ChocoboDrawBetPreview(s32 racerId);
void ChocoboDealPrizes(void);
void ChocoboDrawBetTickets(s32 betting);
void ChocoboBetResult(void);
void ChocoboDrawPrizes(void);
void ChocoboDrawText(const u8* str, s32 len, s32 x, s32 y);
void ChocoboDrawFade(void);

// camera.c
void ChocoboUpdateCameraAnchor(s32 followSpeed);
void ChocoboQueueEvent(s16 id, s16 racer);
void ChocoboUpdateCameraAndEvents(void);
void ChocoboUpdateCamera(void);
void ChocoboStartProp(s16 prop);
s16 ChocoboCalcAngle(s16 x, s16 y);
s16 ChocoboCalcAngleToPoint(SVECTOR* from, SVECTOR* to);

// field_vars.c
void ChocoboEditFieldVariables(void);

// hud.c
void ChocoboDrawHud(void);

// init.c
void ChocoboRaceInit(void);
void ChocoboInitSound(void);
void ChocoboInit(void);

// load.c
void ChocoboLoadTrackData(s32 course, s32 raceClass);
void ChocoboLoadMusic(void);

// main.c
void ChocoboDrawTrackProps(void);
void ChocoboDrawTrackPropRange(s32 start, s32 end);
void ChocoboResetRacerRotations(void);

// models.c
void ChocoboInitModels(FieldModelData* data, s32 course);

// palettes.c
void ChocoboLoadRacerPalettes(void);

// racer.c
void ChocoboApplyNameEffect(s32 id, s32 effect);
void ChocoboSetupRacers(void);
void ChocoboUpdateRacers(void);
void ChocoboUpdateRacer(s16 id);
void ChocoboMoveRacer(s16 id);
void ChocoboFollowRacer(s32 id);
void ChocoboFollowRacerFrom(s32 id, s32 speed, s32 seg);

// semi_trans.c
s32 KawaiSetModelTransparency(FieldModel* model, u8* params);

// track.c
void ChocoboDrawBackdrop(void);
void ChocoboDrawTrackSegments(void);
void ChocoboDrawTrackSegmentRange(s32 start, s32 end);

// The light command stores each signed colour bias as a little-endian pair. The braces are part of the match:
// their notes make GCC keep the constants of the loop in registers.
#define SET_LIGHT_CHANNEL(channel, value)                       \
    {                                                           \
        g_ChocoboLightParams[(channel) * 2] = (value);          \
        g_ChocoboLightParams[(channel) * 2 + 1] = (value) >> 8; \
    }
#define SET_MODEL_LIGHT(red, green, blue)                       \
    SET_LIGHT_CHANNEL(0, red)                                   \
    SET_LIGHT_CHANNEL(1, green)                                 \
    SET_LIGHT_CHANNEL(2, blue)                                  \
    g_ChocoboLightParams[6] = KAWAI_COLOR_ALL

// The laneWeight of the side p0.
#define LANE_SCALE 256

// A coordinate of racer c on its lane at an edge of the course. laneWeight is the share of the side p0 and otherLane
// that of p1; together they are LANE_SCALE.
#define LANE(segment, axis, otherLane)                                                                                 \
    ((g_ChocoboSegments[segment].p0.axis * c->laneWeight + g_ChocoboSegments[segment].p1.axis * (otherLane)) /         \
     LANE_SCALE)

// Sets a point to the place of racer c on its lane at the edge of a segment.
#define SET_LANE_POINT(point, segment, otherLane)                                                                      \
    {                                                                                                                  \
        (point).vx = LANE(segment, vx, otherLane);                                                                     \
        (point).vy = LANE(segment, vy, otherLane);                                                                     \
        (point).vz = LANE(segment, vz, otherLane);                                                                     \
    }

// The steps from here to GET_SEGMENT_NORMAL are the same for the racers and for the anchor of the camera. The original
// has no calls for them.

// The point where the racer enters the next segment and the point one segment further, both on its lane.
static inline void FindWayPoints(Chocobo* c, VECTOR* ahead) {
    s32 n;
    s32 otherLane;

    otherLane = LANE_SCALE - c->laneWeight;
    n = c->nextSegment;
    SET_LANE_POINT(c->next, n, otherLane);
    n = (c->nextSegment + 1) % g_ChocoboSegCount;
    SET_LANE_POINT(*ahead, n, otherLane);
}

// The unit vector on the ground from racer c to a point.
#define SET_DIRECTION(dir, point, c)                                                                                   \
    {                                                                                                                  \
        dir.vx = (point).vx - c->pos.vx;                                                                               \
        dir.vy = 0;                                                                                                    \
        dir.vz = (point).vz - c->pos.vz;                                                                               \
        VectorNormal(&dir, &dir);                                                                                      \
    }

// edge.vy becomes negative when racer c has not yet reached the edge of the segment.
#define TEST_SEGMENT_EDGE(edge, rel, seg, c)                                                                           \
    {                                                                                                                  \
        edge.vx = seg->p1.vx - seg->p0.vx;                                                                             \
        edge.vy = 0;                                                                                                   \
        edge.vz = seg->p1.vz - seg->p0.vz;                                                                             \
        rel.vx = c->pos.vx - seg->p0.vx;                                                                               \
        rel.vy = 0;                                                                                                    \
        rel.vz = c->pos.vz - seg->p0.vz;                                                                               \
        OuterProduct12(&edge, &rel, &edge);                                                                            \
    }

// Turns racer c by the given part of the way to targetHeading.
#define TURN_RACER(c, part)                                                                                            \
    {                                                                                                                  \
        if (c->heading.vy - c->targetHeading.vy > 3000) {                                                              \
            c->heading.vy -= 0x1000;                                                                                   \
        }                                                                                                              \
        if (c->heading.vy - c->targetHeading.vy < -3000) {                                                             \
            c->heading.vy += 0x1000;                                                                                   \
        }                                                                                                              \
        c->heading.vy = (c->heading.vy * ((part) - 1) + c->targetHeading.vy) / (part);                                 \
    }

#define MOVE_RACER(c, speed)                                                                                           \
    {                                                                                                                  \
        c->fraction.vx += rsin(c->heading.vy) * (speed) / 64;                                                          \
        c->fraction.vz += -rcos(c->heading.vy) * (speed) / 64;                                                         \
        c->pos.vx += c->fraction.vx / 4096;                                                                            \
        c->pos.vz += c->fraction.vz / 4096;                                                                            \
        c->fraction.vx &= 0x80000FFF;                                                                                  \
        c->fraction.vz &= 0x80000FFF;                                                                                  \
    }

// The normal of the plane of the segment under racer c.
#define GET_SEGMENT_NORMAL(normal, edge, rel, c)                                                                       \
    {                                                                                                                  \
        edge.vx = g_ChocoboSegments[c->nextSegment].p1.vx - g_ChocoboSegments[c->nextSegment].p0.vx;                   \
        edge.vy = g_ChocoboSegments[c->nextSegment].p1.vy - g_ChocoboSegments[c->nextSegment].p0.vy;                   \
        edge.vz = g_ChocoboSegments[c->nextSegment].p1.vz - g_ChocoboSegments[c->nextSegment].p0.vz;                   \
        rel.vx = g_ChocoboSegments[c->nextSegment].p0.vx - g_ChocoboSegments[c->segment].p0.vx;                        \
        rel.vy = g_ChocoboSegments[c->nextSegment].p0.vy - g_ChocoboSegments[c->segment].p0.vy;                        \
        rel.vz = g_ChocoboSegments[c->nextSegment].p0.vz - g_ChocoboSegments[c->segment].p0.vz;                        \
        OuterProduct12(&rel, &edge, &normal);                                                                          \
    }

#define CHOCOBO_PLANE_HEIGHT(c, n, normal)                                                                             \
    (((g_ChocoboSegments[n].p0.vx - (c)->pos.vx) * (normal).vx +                                                       \
      (g_ChocoboSegments[n].p0.vz - (c)->pos.vz) * (normal).vz + (normal).vy * g_ChocoboSegments[n].p0.vy) /           \
     (normal).vy)

// The next free primitive of the frame, and the step that adds it to a layer of the ordering table.
#define PRIM g_ChocoboCurBuf->prims[g_ChocoboPrimCount]
#define ADD_PRIM(layer)                                                                                                \
    addPrim(&g_ChocoboCurBuf->ot[layer], &PRIM);                                                                       \
    g_ChocoboPrimCount++

#endif
