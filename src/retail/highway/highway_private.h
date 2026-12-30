#ifndef HIGHWAY_PRIVATE_H
#define HIGHWAY_PRIVATE_H

// The motorcycle chase on the highway and G-Bike in the Gold Saucer.
// Based on the US HIGHWAY work in Xeeynamo/ff7-decomp.

#include <game.h>
#include <inline_o.h>
#include <libetc.h>

#define RIDE_HIGHWAY
#define RIDE_NODES 400
#define RIDE_MODELS 185
#define RIDE_MODEL_IDS 181
#define RIDE_TRIANGLES g_HighwayTrianglesAddr
#define RIDE_TEXTURED_TRIS g_HighwayTexturedTrisAddr
#define RIDE_MODEL_INFO g_HighwayModelInfoAddr
#define RIDE_PROJECTION 300
#define RIDE_OBJECT HighwayObject
#define RIDE_PATH_X(x, dx) (-(x) - (dx))
#include "../ride.h"
#include "../kawai_model.h"

typedef struct HighwayBuffer HighwayBuffer;

// Primitive write cursors and backing pools.
struct RidePrimBuffer {
    /* 0x00000 */ POLY_F3* f3Cursor;
    /* 0x00004 */ POLY_F4* f4Cursor;
    /* 0x00008 */ POLY_G3* g3Cursor;
    /* 0x0000C */ POLY_G4* g4Cursor;
    /* 0x00010 */ POLY_FT3* ft3Cursor;
    /* 0x00014 */ POLY_FT4* ft4Cursor;
    /* 0x00018 */ POLY_GT3* gt3Cursor;
    /* 0x0001C */ POLY_GT4* gt4Cursor;
    /* 0x00020 */ POLY_F3 f3[0];
    /* 0x00020 */ POLY_F4 f4[0];
    /* 0x00020 */ POLY_G3 g3[2500];
    /* 0x11190 */ POLY_G4 g4[2];
    /* 0x111D8 */ POLY_FT3 ft3[800];
    /* 0x175D8 */ POLY_FT4 ft4[800];
    /* 0x1F2D8 */ POLY_GT3 gt3[0];
    /* 0x1F2D8 */ POLY_GT4 gt4[0];
}; // size: 0x1F2D8

struct HighwayBuffer {
    /* 0x00000 */ DRAWENV draw;
    /* 0x0005C */ DISPENV disp;
    /* 0x00070 */ OT_TYPE hudOt[10];
    /* 0x00098 */ OT_TYPE ot[0x1000];
    /* 0x04098 */ OT_TYPE otOverflow[1000]; // far packets with an added bias land here and are not drawn
    /* 0x05038 */ OT_TYPE bgOt[0x14];
    /* 0x05088 */ RidePrimBuffer prims;
}; // size: 0x24360

// Index of g_HighwayGauges: the player and the four people on the truck
enum HighwayGaugeIndex {
    HIGHWAY_GAUGE_PLAYER,      // Cloud, at the bottom
    HIGHWAY_GAUGE_LOWER_LEFT,  // Barret
    HIGHWAY_GAUGE_UPPER_RIGHT, // Aerith
    HIGHWAY_GAUGE_UPPER_LEFT,  // Tifa
    HIGHWAY_GAUGE_LOWER_RIGHT, // Red XIII
    NUM_HIGHWAY_GAUGES
};

// Places in HighwayBuffer.hudOt; the fade lies over the displays.
enum HighwayHudOt { HIGHWAY_HUD_OT_FADE = 1, HIGHWAY_HUD_OT_DISPLAY = 3 };

typedef struct {
    /* 0x0 */ u16 maxHp;
    /* 0x2 */ u16 hp;
    /* 0x4 */ s16 damage;  // added up, but not read
    /* 0x6 */ s16 unused6; // only cleared
    /* 0x8 */ u8 flash;
    /* 0x9 */ u8 iconState; // the face: 1 with open eyes, now and then 2 with half closed ones for a frame
} HighwayGauge;             // size: 0xA

// Camera matrices and rotations.
typedef struct {
    /* 0x00 */ MATRIX view; // with the roll of the road
    /* 0x20 */ MATRIX translation;
    /* 0x40 */ MATRIX rotation;
    /* 0x60 */ MATRIX roll;
    /* 0x80 */ MATRIX levelView; // without the roll
    /* 0xA0 */ SVECTOR rollAngle;
    /* 0xA8 */ SVECTOR roadEdge[4]; // cross section of the road: left and right edge, top of the left and right wall
} HighwayCameraMatrices;            // size: 0xC8

// Index of g_HighwayRiders
enum HighwayRiderIndex {
    HIGHWAY_PLAYER,
    HIGHWAY_TRUCK,
    HIGHWAY_ENEMY0,
    HIGHWAY_ENEMY1,
    HIGHWAY_ENEMY2,
    HIGHWAY_BOSS,
    NUM_HIGHWAY_RIDERS
};

// Index of g_HighwayEffectModels
enum HighwayEffect {
    HIGHWAY_EFFECT_PLAYER,
    HIGHWAY_EFFECT_PLAYER_FLICKER,
    HIGHWAY_EFFECT_ENEMY,
    HIGHWAY_EFFECT_BOSS,
    NUM_HIGHWAY_EFFECTS
};

// HighwayRiderParams.status
enum HighwayRiderStatus {
    HIGHWAY_RIDER_RIDING = 0,
    HIGHWAY_RIDER_HIT = 1,      // staggers for a few frames
    HIGHWAY_RIDER_CRASHED = 2,  // falls behind, then is removed
    HIGHWAY_RIDER_INACTIVE = 5, // not on the road
    HIGHWAY_RIDER_SCRIPTED = 6, // steered by an event of the course
};

// HighwayRiderParams.type
enum HighwayRiderType {
    HIGHWAY_RIDER_PLAYER = 0,
    HIGHWAY_RIDER_TRUCK = 1,
    HIGHWAY_RIDER_ENEMY = 2,
    HIGHWAY_RIDER_BOSS = 10,
};

// HighwayRiderParams.aiMode; the enemy bikes all hunt the truck.
enum HighwayEnemyAiMode {
    HIGHWAY_AI_EVASIVE = 10, // turns away when the player swings the sword nearby
    HIGHWAY_AI_DIRECT = 11,
    HIGHWAY_AI_ERRATIC = 12, // goes for the player now and then
};

// Models with bones of H_KAWAI.BIN, index of g_HighwayKawaiModels and g_HighwayKawaiStates. The names follow from the
// riders that use them. The enemies have three models of each kind, one for each of HIGHWAY_ENEMY0 to HIGHWAY_ENEMY2;
// the bike shows how an enemy behaves (enum HighwayEnemyAiMode). The file has 18 models: there is no number 18.
enum HighwayKawaiModel {
    HIGHWAY_KAWAI_PLAYER = 0,
    HIGHWAY_KAWAI_PLAYER_BIKE = 1,
    HIGHWAY_KAWAI_STORY_TRUCK = 2,
    HIGHWAY_KAWAI_EVASIVE_BIKE = 3,
    HIGHWAY_KAWAI_ENEMY = 6, // rides all three kinds of bikes
    HIGHWAY_KAWAI_DIRECT_BIKE = 9,
    HIGHWAY_KAWAI_BOSS = 12,
    HIGHWAY_KAWAI_TRUCK_RED_XIII = 13, // Red XIII on the truck, only in the story (other riders are in STORY_TRUCK)
    HIGHWAY_KAWAI_ERRATIC_BIKE = 14,
    HIGHWAY_KAWAI_ARCADE_TRUCK = 17,
    HIGHWAY_KAWAI_NONE = 19, // the unused last entry of g_HighwayKawaiStates
};

// The part of the state that all riders share.
typedef struct {
    /* 0x00 */ s32 status;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 vehicleModel; // enum HighwayKawaiModel: bike, truck or boss
    /* 0x0C */ s32 riderModel;   // the people on it
    /* 0x10 */ s32 nodeCount;
    /* 0x14 */ s32 allocatedNodes;
    /* 0x18 */ s32 x;
    /* 0x1C */ s32 y;
    /* 0x20 */ s32 z;
    /* 0x24 */ char pad24[0x8];
    /* 0x2C */ s32 maxZ;
    /* 0x30 */ char pad30[0x8];
    /* 0x38 */ s32 minZ;
    /* 0x3C */ s32 pathOriginX;
    /* 0x40 */ s32 pathOriginZ;
    /* 0x44 */ s32 lastPathX;
    /* 0x48 */ s32 nodeOtBias[6];
    /* 0x60 */ s32 rearZ; // circles at both ends for the collisions
    /* 0x64 */ s32 frontZ;
    /* 0x68 */ s32 rearRadius;
    /* 0x6C */ s32 frontRadius;
    /* 0x70 */ char pad70[0x8];
    /* 0x78 */ s32 steerChance;  // of 4096 per frame; set for the enemies too, but not used
    /* 0x7C */ s32 acceleration; // for the player the change of tilt per frame; not used for the enemies
    /* 0x80 */ s32 reserved80[2];
    /* 0x88 */ s32 hp;
    /* 0x8C */ s32 maxHp; // not read
    /* 0x90 */ s32 aiMode;
    /* 0x94 */ char pad94[0xC];
    /* 0xA0 */ s32 enabled; // 1 for every rider, but not read
    /* 0xA4 */ s32 velX;
    /* 0xA8 */ s32 reservedA8;
    /* 0xAC */ s32 velZ;
    /* 0xB0 */ s32 overrideRiderAnimation; // for one frame, else animation 0 loops
    /* 0xB4 */ s32 riderAnimation;
    /* 0xB8 */ s32 riderFrame;
    /* 0xBC */ s32 overrideVehicleAnimation;
    /* 0xC0 */ s32 vehicleAnimation;
    /* 0xC4 */ s32 vehicleFrame;
    /* 0xC8 */ s32 leanRadius;
    /* 0xCC */ s32 onPath; // 1 follows the path, 2 stays at its end
    /* 0xD0 */ SVECTOR* path;
    /* 0xD4 */ s32 pathEnd;
    /* 0xD8 */ s32 pathPos;
} HighwayRiderParams; // size: 0xDC

typedef struct {
    /* 0x00 */ s32 reserved0[0x20];
    /* 0x80 */ s32 uprightStep; // how fast the bike returns from its tilt
    /* 0x84 */ s32 reserved84[0x1B];
    /* 0xF0 */ s32 effectTimer;    // frames left of the effect model at node 3
    /* 0xF4 */ s32 flickerVisible; // draw the flickering model at node 2 in this frame
    /* 0xF8 */ s32 flickerFrame;
    /* 0xFC */ s32 reservedFC[2];
    /* 0x104 */ s32 attackTimer; // counts to 0, from above for the left and from below for the right side
    /* 0x108 */ s32 finishTimer; // counts the last animation down
    /* 0x10C */ s32 lean;
    /* 0x110 */ s32 tilt;
} HighwayPlayerParams;

// Start values of finishTimer
#define HIGHWAY_PLAYER_FINISH_FRAMES 73
#define HIGHWAY_TRUCK_FINISH_FRAMES 49

typedef struct {
    /* 0x00 */ s32 reserved0[0x3D];
    /* 0xF4 */ s32 steerTimer;
    /* 0xF8 */ s32 direction;
    /* 0xFC */ s32 finishTimer; // counts the last animation down
    /* 0x100 */ s32 hitTimer;
} HighwayTruckParams;

typedef struct {
    /* 0x00 */ s32 reserved0[0x20];
    /* 0x80 */ s32 chaseChance;    // set like that of the boss, but not used
    /* 0x84 */ s32 maxSteerFrames; // the same
    /* 0x88 */ s32 reserved88[0x1A];
    /* 0xF0 */ s32 effectTimer; // frames left of the effect model at node 2; nothing sets it
    /* 0xF4 */ s32 reservedF4[2];
    /* 0xFC */ s32 direction;
    /* 0x100 */ s32 reserved100;
    /* 0x104 */ s32 hitTimer;
    /* 0x108 */ s32 crashTimer;
    /* 0x10C */ s32 reserved10C;
    /* 0x110 */ s32 crashSpeed; // how fast it falls behind
    /* 0x114 */ s32 retreating; // leaves the race
    /* 0x118 */ s32 crashVariant;
    /* 0x11C */ s32 aiTimer; // frames left to go for the player
} HighwayEnemyParams;

typedef struct {
    /* 0x00 */ s32 reserved0[0x20];
    /* 0x80 */ s32 chaseChance; // of 4096, to steer for the truck
    /* 0x84 */ s32 maxSteerFrames;
    /* 0x88 */ s32 reserved88[0x1C];
    /* 0xF8 */ s32 steerTimer;
    /* 0xFC */ s32 direction;
    /* 0x100 */ s32 reserved100[3];
    /* 0x10C */ s32 effectTimer; // frames left of the effect model at node 1
    /* 0x110 */ s32 reserved110[7];
    /* 0x12C */ s32 animationTick;
} HighwayBossParams;

typedef union {
    s32 raw[0x50];
    HighwayRiderParams common;
    HighwayPlayerParams player;
    HighwayTruckParams truck;
    HighwayEnemyParams enemy;
    HighwayBossParams boss;
} HighwayRiderState; // size: 0x140

typedef struct {
    /* 0x00 */ s32 unused0[3]; // only cleared: the state has the position
    /* 0x0C */ s32 : 32;
    /* 0x10 */ SVECTOR rotation;
    /* 0x18 */ RideNode* nodes[10];
    /* 0x40 */ HighwayRiderState state;
} HighwayRider; // size: 0x180

#define HIGHWAY_OBJECTS 100

// HighwayObject.type; the race spawns only the crash flash.
enum HighwayObjectType {
    HIGHWAY_OBJECT_TRAIL = 1, // drops back from a rider and rises
    HIGHWAY_OBJECT_CRASH_FLASH = 2,
    HIGHWAY_OBJECT_FLASH = 3,
    HIGHWAY_OBJECT_TUMBLE = 4, // thrown up, turns and falls
};

typedef struct {
    /* 0x00 */ VECTOR position;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ SVECTOR rotation;
    /* 0x20 */ char pad20[8];
    /* 0x28 */ s32 type;
    /* 0x2C */ s32 modelId;
    /* 0x30 */ char pad30[4];
    /* 0x34 */ s32 initialized;
    /* 0x38 */ s32 age;
    /* 0x3C */ char pad3C[0x14];
    /* 0x50 */ s32 forwardOffset;
    /* 0x54 */ s32 verticalOffset;
    /* 0x58 */ s32 frame;
    /* 0x5C */ s32 currentModel;
    /* 0x60 */ char pad60[0x18];
    /* 0x78 */ s32 riderIndex; // of HIGHWAY_OBJECT_TRAIL; nothing sets it
    /* 0x7C */ char pad7C[0x2C];
    /* 0xA8 */ s32 middleSegment; // only cleared; the objects of JET have it in the same place
    /* 0xAC */ char padAC[0x28];
    /* 0xD4 */ RideNode* node;
    /* 0xD8 */ s16 index; // -1 when free
    /* 0xDA */ s16 active;
} HighwayObject; // size: 0xDC

typedef struct {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
    /* 0x04 */ u16 barX;
    /* 0x06 */ u16 barY;
    /* 0x08 */ u8 iconU[4]; // [0] is the frame of the gauge, the others are the faces of iconState
    /* 0x0C */ u8 iconV[4]; // [3], the face with closed eyes, is never drawn
    /* 0x10 */ u8 w;
    /* 0x11 */ u8 h;
    /* 0x12 */ u8 iconSize;
    /* 0x13 */ u8 iconOffsetX;
} HighwayGaugeLayout; // size: 0x14

// Texture coordinates of a POLY_FT4, packed without the vertex positions.
typedef struct {
    /* 0x0 */ u8 u0;
    /* 0x1 */ u8 v0;
    /* 0x2 */ u16 clut;
    /* 0x4 */ u8 u1;
    /* 0x5 */ u8 v1;
    /* 0x6 */ u16 tpage;
    /* 0x8 */ u8 u2;
    /* 0x9 */ u8 v2;
    /* 0xA */ u16 : 16;
    /* 0xC */ u8 u3;
    /* 0xD */ u8 v3;
    /* 0xE */ u16 : 16;
} HighwayQuadUv; // size: 0x10

// Entries of HighwayRoadSegment.attributes
enum HighwayRoadAttribute {
    HIGHWAY_ROAD_TEXTURE = 0, // into g_HighwayRoadUv
    HIGHWAY_WALL_TEXTURE = 3, // into g_HighwayWallUv
    HIGHWAY_ROAD_HIDDEN = 9,
};

#define HIGHWAY_ROAD_TEXTURE_LAST 4 // the segments after this texture are hidden

#define HIGHWAY_ROAD_SEGMENTS 80
#define HIGHWAY_SCENE_SEGMENT 35 // g_HighwayTrackPos, where the riders are, counted from the oldest segment

// One track segment of the ring buffer g_HighwayRoad.
typedef struct {
    /* 0x000 */ VECTOR pos;
    /* 0x010 */ SVECTOR rot;
    /* 0x018 */ MATRIX m;
    /* 0x038 */ s32 reserved38;
    /* 0x03C */ s32 radius; // of the turn; not read, like the next one
    /* 0x040 */ s32 turn;   // enum HighwayTurn
    /* 0x044 */ s16 width;
    /* 0x046 */ s16 attributes[10];
    /* 0x05A */ s16 : 16;
    /* 0x05C */ SVECTOR vertices[4];
    /* 0x07C */ char pad7C[0x74];
    /* 0x0F0 */ RideNode* nodes[20];
    /* 0x140 */ u8 nodeCount;
    /* 0x141 */ char pad141[3];
} HighwayRoadSegment; // size: 0x144

typedef struct {
    /* 0x00 */ s32 sxy[4];
    /* 0x10 */ s32 sz[4];
} HighwayScratchpadProj; // size: 0x20

// Lives in the scratchpad.
typedef struct {
    /* 0x000 */ char pad0[0x30];
    /* 0x030 */ VECTOR localOffset;
    /* 0x040 */ VECTOR currentOffset;
    /* 0x050 */ VECTOR nextOffset;
    /* 0x060 */ VECTOR currentPoint;
    /* 0x070 */ VECTOR nextPoint;
    /* 0x080 */ char pad80[0x28];
    /* 0x0A8 */ char unusedA8[0x20]; // only its address is kept
    /* 0x0C8 */ MATRIX worldMatrix;
    /* 0x0E8 */ char padE8[0x20];
    /* 0x108 */ SVECTOR vertices[11];
    /* 0x160 */ s32 screenXY[11];
    /* 0x18C */ HighwayScratchpadProj previousEdge;
    /* 0x1AC */ char pad1AC[0x20];
    /* 0x1CC */ HighwayScratchpadProj currentEdge;
} HighwayScratchpad; // size: 0x1EC

#define HIGHWAY_SCRATCHPAD ((HighwayScratchpad*)getScratchAddr(0))

// HighwayPropScript.flags
enum HighwayPropFlag {
    HIGHWAY_PROP_FROM_ANCHOR = 1, // the height counts from the anchor instead of the road
    HIGHWAY_PROP_SET_ANCHOR = 2,  // an empty entry records the anchor
};

#define HIGHWAY_PROP_SCRIPTS 10 // run side by side, each with its own place in the g_HighwayProp arrays

typedef struct {
    /* 0x0 */ s16 pattern; // into g_HighwayPropPatterns
    /* 0x2 */ u16 repeat;
    /* 0x4 */ u16 offset;
    /* 0x6 */ u16 height;
    /* 0x8 */ u16 flags; // enum HighwayPropFlag
    /* 0xA */ u16 yaw;
} HighwayPropScript; // size: 0xC

// HighwayEvent.code
enum HighwayEventCode {
    HIGHWAY_EVENT_CAMERA_WAIT_FAR = 5,
    HIGHWAY_EVENT_CAMERA_FOLLOW = 6,
    HIGHWAY_EVENT_ENEMIES_RETREAT = 8,
    HIGHWAY_EVENT_BACKDROP0_ON = 10,
    HIGHWAY_EVENT_BACKDROP0_OFF = 11,
    HIGHWAY_EVENT_BACKDROP1_ON = 12,
    HIGHWAY_EVENT_BACKDROP1_OFF = 13,
    HIGHWAY_EVENT_BOSS_APPEARS = 14,
    HIGHWAY_EVENT_BACKDROP2_ON = 16,
    HIGHWAY_EVENT_BACKDROP2_OFF = 17,
    HIGHWAY_EVENT_CAMERA_FLIGHT = 18,
    HIGHWAY_EVENT_CAMERA_WAIT_NEAR = 19,
    HIGHWAY_EVENT_STORY_ENDING = 20,
    HIGHWAY_EVENT_ARCADE_FINISH = 21,
    HIGHWAY_EVENT_BANNER_READY = 22,
    HIGHWAY_EVENT_BANNER_GO = 23,
    HIGHWAY_EVENT_BANNER_OFF = 24,
    HIGHWAY_EVENT_BACKDROP3_ON = 25,
    HIGHWAY_EVENT_BACKDROP3_OFF = 26,
    HIGHWAY_EVENT_PLAYER_RIGHT = 28, // steers the player to a place 165 to 180 right of the middle
};

typedef struct {
    /* 0x0 */ s32 segment; // runs once the scene has passed it
    /* 0x4 */ s32 code;
} HighwayEvent; // size: 0x8

enum HighwayTurn { HIGHWAY_TURN_NONE, HIGHWAY_TURN_YAW_UP, HIGHWAY_TURN_YAW_DOWN };

typedef struct {
    /* 0x0 */ u8 turn; // enum HighwayTurn
    /* 0x1 */ u8 radius;
    /* 0x2 */ u16 length; // segments
    /* 0x4 */ s16 roll;
    /* 0x6 */ s16 pitch;
    /* 0x8 */ u16 width;
    /* 0xA */ s16 pattern;
} HighwayTrackCommand; // size: 0xC

typedef struct {
    /* 0x00 */ u8* propData;
    /* 0x04 */ HighwayPropScript* propScripts[HIGHWAY_PROP_SCRIPTS];
    /* 0x2C */ HighwayTrackCommand* trackCommands;
    /* 0x30 */ u8* roadPatterns;
    /* 0x34 */ HighwayEvent* events;
} HighwayCourse; // size: 0x38

// Index of g_HighwayCourses, the same number as g_HighwayArcadeMode
enum HighwayCourseIndex { HIGHWAY_COURSE_STORY, HIGHWAY_COURSE_ARCADE, NUM_HIGHWAY_COURSES };

typedef struct {
    /* 0x00 */ MATRIX m;
    /* 0x20 */ s32 lastFrame[20]; // per animation
    /* 0x70 */ char pad70[0x28];
    /* 0x98 */ s32 unused98; // only cleared, like the next one
    /* 0x9C */ s32 unused9C;
    /* 0xA0 */ s32 animation;
    /* 0xA4 */ s32 frame;
    /* 0xA8 */ s32 unusedA8;      // only cleared
    /* 0xAC */ s16 flash;         // extra light, set to HIGHWAY_FLASH_HIT
    /* 0xAE */ s16 applyFlash;    // light again in the next frame, whose packets are in the other buffer
    /* 0xB0 */ s16 lastAnimation; // not read
    /* 0xB2 */ s16 : 16;
} HighwayKawaiState; // size: 0xB4

#define HIGHWAY_FLASH_HIT 0xFF
#define HIGHWAY_FLASH_FADE 0x80 // per frame

enum HighwayFadeMode {
    HIGHWAY_FADE_NONE = 0,
    HIGHWAY_FADE_START_IN = 1,
    HIGHWAY_FADE_START_OUT = 2,
    HIGHWAY_FADE_IN = 3,
    HIGHWAY_FADE_OUT = 4,
};

// The words in the pictures
enum HighwayBanner {
    HIGHWAY_BANNER_NONE = 0,
    HIGHWAY_BANNER_READY = 1,
    HIGHWAY_BANNER_GOAL = 2,
    HIGHWAY_BANNER_GO = 3,
};

enum HighwayCameraMode {
    HIGHWAY_CAMERA_OFFSET = 0, // at fixed offsets from the track; not used by the race
    HIGHWAY_CAMERA_FOLLOW = 1, // behind the player
    HIGHWAY_CAMERA_PATH = 4,   // the same with the offsets of a recorded path
    HIGHWAY_CAMERA_FIXED = 5,  // waits at a place of the track
};

enum HighwayPadAction { HIGHWAY_PAD_NONE, HIGHWAY_PAD_ATTACK_LEFT, HIGHWAY_PAD_ATTACK_RIGHT };

// Sound slots of the game. They are not the AKAO slots of the same number.
enum HighwaySfxSlot {
    HIGHWAY_SFX_CRASH = 1,
    HIGHWAY_SFX_ACTION = 2, // sword, collisions and the bang of the effect models
    HIGHWAY_SFX_ENEMY_ENGINE = 3,
    HIGHWAY_SFX_PLAYER_ENGINE = 4,
};

// Models of g_RideModelTable. The effects of the riders count up to the given model, the others count up from it.
enum HighwayModelId {
    HIGHWAY_MODEL_PLACEHOLDER = 0x61,    // of nodes that are not drawn or get their model later
    HIGHWAY_MODEL_RIDER_SIZE = 0x81,     // only its radius is used, to see if a rider is on the screen
    HIGHWAY_MODEL_PLAYER_EFFECT = 0x8E,  // last of three
    HIGHWAY_MODEL_ENEMY_EFFECT = 0x94,   // last of three
    HIGHWAY_MODEL_PLAYER_FLICKER = 0x95, // first of three
    HIGHWAY_MODEL_TRUCK_BEAMS = 0x99,    // light in front of the truck
    HIGHWAY_MODEL_TRUCK_WINDOWS = 0x9A,  // half-transparent, on the cab
    HIGHWAY_MODEL_BIKE_BEAM = 0x9B,      // light in front of every bike
    HIGHWAY_MODEL_BACKDROP2 = 0xA3,
    HIGHWAY_MODEL_BACKDROP1 = 0xA5,
    HIGHWAY_MODEL_BACKDROP3 = 0xA7,
    HIGHWAY_MODEL_CRASH_FLASH = 0xAA, // first of three
    HIGHWAY_MODEL_BACKDROP0 = 0xAE,
    HIGHWAY_MODEL_BOSS_EFFECT = 0xB1, // last of three
    HIGHWAY_MODEL_FLASH = 0xB2,       // first of three
};

// Paths of the data file, for HighwayCameraSetPath and HighwayRiderSetPath
enum HighwayPathId {
    HIGHWAY_PATH_CAMERA_ENDING = 2,
    HIGHWAY_PATH_CAMERA_CRASH = 3, // first of two
    HIGHWAY_PATH_CAMERA_FLIGHT = 5,
    HIGHWAY_PATH_BOSS_ENDING = 6,
    HIGHWAY_PATH_PLAYER_ENDING = 7,
    HIGHWAY_PATH_TRUCK_ENDING = 8,
    HIGHWAY_PATH_CAMERA_FINISH = 9,
};

#define HIGHWAY_FOG_NEAR 6500
#define HIGHWAY_FOG_FAR 11500

// H_TEX.BIN is loaded here, and after the upload of its pictures H_XBIN.BIN.
#define HIGHWAY_FILE_ADDR PSX_RAM(0x80120000)
#define HIGHWAY_KAWAI_ADDR PSX_RAM(0x801A0000) // H_KAWAI.BIN: the models with bones
#define HIGHWAY_KAWAI_PACKET_ADDR g_HostPacketPool

// The files and the places in them
extern Yamada g_HighwayAssetFiles[3];
extern uintptr_t g_HighwayMusicAddr;
extern RideModelInfo* g_HighwayModelInfoAddr;
extern RideTriangle* g_HighwayTrianglesAddr;
extern RideTexturedTriangle* g_HighwayTexturedTrisAddr;
extern HighwayCourse g_HighwayCourses[NUM_HIGHWAY_COURSES];
extern u32* g_HighwayTimAddr[52];
extern s32* g_HighwayPathLengths;
extern s32* g_HighwayPathOffsets;
extern u8* g_HighwayPathData;

// Frame, drawing and memory
extern s32 g_HighwayLeftWallOtBias;
extern s32 g_HighwayRightWallOtBias;
HighwayBuffer g_HighwayBuffers[2];
HighwayBuffer* g_HighwayBufferPtr;
s32 g_HighwayFogNear;
MATRIX* g_HighwayWorldMatrix;
SVECTOR* g_HighwaySubdivVerts[11];
s32* g_HighwaySubdivSxy[11];
s32 g_HighwayFogFar;
HighwayScratchpad* g_HighwayScratchpad;
extern s32 g_HighwayOtOffset;

// Course of the game
u32 g_HighwayHighScore; // kept in Savemap bank 3 [0x6D..0x6E]
u8 g_HighwayFadeMode;
u8 g_HighwayFadeLevel;
s32 g_HighwayArcadeFinish;
s32 g_HighwayEventIndex;
s32 g_HighwayEndingTimer; // frames since the course ended; fades out and sets g_HighwayExit
HighwayEvent* g_HighwayEvents;
u8 g_HighwayExit;
u8 g_HighwayBanner; // in the middle of the picture, set by race events; only G-Bike draws it
s32 g_HighwayStoryEnding;
extern u8 g_HighwayArcadeMode; // Savemap bank 2 [0x73]: Gold Saucer G-Bike, shows score instead of HP bars
extern s32 g_HighwayInputDisabled;
u32 g_HighwayScore;

// Input
extern s32 g_HighwayPadKeys;
extern s32 g_HighwayPadDir; // RIDE_SET_PAD_DIR
extern s32 g_HighwayPadAction;

// Sound
s16 g_HighwayCrashSfxCooldown;
s16 g_HighwayActionSfxCooldown;
extern s32 g_HighwayEngineVolume;
extern s32 g_HighwayEnemyEngineVolume;

// Backdrops
RideNode* g_HighwayBackdropNode0;
RideNode* g_HighwayBackdropNode1;
RideNode* g_HighwayBackdropNode2;
RideNode* g_HighwayBackdropNode3;
u8 g_HighwayBackdropOn0;
u8 g_HighwayBackdropOn1;
u8 g_HighwayBackdropOn2;
u8 g_HighwayBackdropOn3;

// Camera
extern VECTOR g_HighwayCameraPos; // subtracted from every drawn node
extern SVECTOR g_HighwayCameraBaseRotation;
extern VECTOR g_HighwayCameraBaseOffset;
MATRIX g_HighwayCameraSpaceMatrix; // the identity, to project points that are already in camera space
u8 g_HighwayCameraRolled;
HighwayCameraMatrices* g_HighwayCameraMatrices;
HighwayCameraMatrices g_HighwayCameraStorage;
extern VECTOR g_HighwayCameraEye;    // 3D camera eye position; also listener for engine volume/pan
extern VECTOR g_HighwayCameraTarget; // on the player; the view rotates around it
extern VECTOR g_HighwayCameraTargetOffset;
extern VECTOR g_HighwayCameraEyeOffset;
extern s32 g_HighwayNearestEnemy;
extern s32 g_HighwayNearestEnemyDist;
extern SVECTOR* g_HighwayCameraPath;
extern s32 g_HighwayCameraPathEnd;
extern s32 g_HighwayCameraPathStep;
extern SVECTOR g_HighwayCameraFixedOffset;
extern u32 g_HighwayCameraPathPos;
extern VECTOR g_HighwayCameraOffset;
extern s32 g_HighwayCameraLift;
extern s32 g_HighwayNearestRiderDist;
extern s32 g_HighwayCameraYaw;
extern u8 g_HighwayCameraMode;
s32 g_HighwayCameraFixedPos;

// Paths
extern SVECTOR* g_HighwayPath;
extern s32 g_HighwayPathLen;

// Gauges and score
HighwayGauge g_HighwayGauges[NUM_HIGHWAY_GAUGES];
u16 g_HighwaySpriteTPage[3];
u16 g_HighwayGaugeClut;
HighwayGaugeLayout g_HighwayGaugeLayout[NUM_HIGHWAY_GAUGES];
u16 g_HighwayGaugeTPage;
u16 g_HighwaySpriteClut[3];

// Road
s32 g_HighwaySegmentsCrossed;
u16 g_HighwayRoadTPage[11];
s32 g_HighwaySpeed;
u16 g_HighwayWallTPage[8];
s32 g_HighwayTrackRadius;
HighwayQuadUv g_HighwayWallUv[10];
HighwayRoadSegment g_HighwayRoad[HIGHWAY_ROAD_SEGMENTS];
HighwayTrackCommand* g_HighwayTrackCommand;
HighwayQuadUv g_HighwayWallUvUpper[8];
s32 g_HighwayTrackRollAcc;
HighwayQuadUv g_HighwayWallUvLower[8];
// One after the newest segment; modulo HIGHWAY_ROAD_SEGMENTS it is the oldest one in g_HighwayRoad.
s32 g_HighwayTrackSegment;
s32 g_HighwayTrackRollStep;
u8 g_HighwayRoadEnded;
s32 g_HighwayTrackRollFrom;
s16 g_HighwayTrackCmdLeft;
HighwayQuadUv g_HighwayRoadUv[11];
u8 g_HighwayTrackNextCommand;
VECTOR g_HighwayTrackGenPos;
s32 g_HighwaySegmentFrac; // progress into the current segment in 256ths
s16 g_HighwayTrackPattern;
HighwayQuadUv g_HighwayRoadUvHalves[40];
HighwayQuadUv g_HighwayRoadUvEighths[161];
s32 g_HighwayTrackRollTo;
s32 g_HighwayTrackGenYaw;
s32 g_HighwayTrackPitchAcc;
u8* g_HighwayRoadPatternPtr;
s32 g_HighwayTrackPitchStep;
u8 g_HighwayRoadPatternPos;
u8 g_HighwayRoadPatternLen;
s32 g_HighwayTrackPitchFrom;
u8 g_HighwayTrackTurn;
s32 g_HighwayDistance;
s32 g_HighwayRoadHead;
u16 g_HighwayRoadClut[11];
u8* g_HighwayRoadPatterns;
s32 g_HighwayTrackTurnStep;
u16 g_HighwayWallClut[8];
s32 g_HighwayTrackPitchTo;
u16 g_HighwayTrackWidth;
s32 g_HighwayTrackPos; // of the scene, in 256ths of a segment

// Props beside the road
extern u8 g_HighwayPropPatternCount;
extern u8* g_HighwayPropData;
VECTOR g_HighwayPropAnchors[HIGHWAY_PROP_SCRIPTS];
extern s16 g_HighwayPropRepeat[HIGHWAY_PROP_SCRIPTS];
extern u8* g_HighwayPropPatterns[256];
extern u16 g_HighwayPropYaw[HIGHWAY_PROP_SCRIPTS];
extern u8 g_HighwayPropPatternLen[HIGHWAY_PROP_SCRIPTS];
extern u8 g_HighwayPropNeedNext[HIGHWAY_PROP_SCRIPTS];
extern HighwayPropScript* g_HighwayPropScripts[HIGHWAY_PROP_SCRIPTS];
extern s16 g_HighwayPropRecord[HIGHWAY_PROP_SCRIPTS];
extern u16 g_HighwayPropOffset[HIGHWAY_PROP_SCRIPTS];
extern u16 g_HighwayPropFlags[HIGHWAY_PROP_SCRIPTS];
extern u8 g_HighwayPropPatternPos[HIGHWAY_PROP_SCRIPTS];
extern u16 g_HighwayPropPattern[HIGHWAY_PROP_SCRIPTS];
extern u16 g_HighwayPropHeight[HIGHWAY_PROP_SCRIPTS];

// Riders
extern HighwayRider g_HighwayRiders[NUM_HIGHWAY_RIDERS];
extern s32 g_HighwayEffectModels[NUM_HIGHWAY_EFFECTS];
u8 g_HighwayEnemiesDisabled;
extern s32 g_HighwayRidersTrackPos;
extern u8 g_HighwayEnemyCount;
extern u8 g_HighwayEnemySpawnDelay;

// Objects
s16 g_RideObjectFreeList[HIGHWAY_OBJECTS];
HighwayObject g_HighwayObjectTemplate;
HighwayObject g_HighwayObjects[HIGHWAY_OBJECTS];
s16 g_RideNextFreeObject;
s16 g_RideObjectCount;

// Models with bones
HighwayKawaiState g_HighwayKawaiStates[20];
FieldModel* g_HighwayKawaiModels;
u8 g_HighwayKawaiLight[100];
FieldModelAnimation* g_HighwayKawaiAnim;
u8* g_HighwayKawaiPktCursor;
FieldModelFile* g_HighwayKawai;

// Set by the game, but no code reads them.
extern s32 g_HighwayLastVSync;
s32 g_HighwayActive;
s32 g_HighwayModelInitCounter1;
DR_MODE g_HighwayTextureMode300;
s32 g_HighwayInitialSpeed;
s32 g_HighwayFarLimit0;
void* g_HighwayScratchBase;
u8 g_HighwayRaceResetFlag;
s32 g_HighwayEngineReset;
s32 g_HighwayEngineVolumeCopy;
s32 g_HighwaySegmentReset;
s32 g_HighwayFarLimit1;
void* g_HighwayUnusedScratch;
u16 g_HighwayTexturePage208;
u16 g_HighwayTrackCommandIndex;
u16 g_HighwayClut1E5;
extern HighwayPropScript* g_HighwayPropCurrent;
u16 g_HighwayTexturePage240;
u8* g_HighwayRoadPatternCopy;
u8 g_HighwayRoadPatternPosCopy;
u8 g_HighwayRoadPatternLenCopy;
s32 g_HighwayTrackTurnAcc;
u16 g_HighwayClut1E2;
extern HighwayBuffer* g_HighwayRidersBuffer;
extern s32* g_HighwayPathOffsetsCopy;
extern s32 g_HighwayPadReset;
extern s32* g_HighwayPathLengthsCopy;
s32 g_HighwayModelInitCounter0;
s32 g_HighwayModelInitCounter2;

// highway.c
void MINI_Highway(void);
void HighwayDrawRoad(HighwayBuffer* db);
void HighwayDrawNode(HighwayBuffer* db, RideNode* node, s32 otIndex, s32 unused);
void HighwayDrawTexturedBackdrop(HighwayBuffer* db, RideNode* node, s16 height);
void HighwayDrawShadedBackdrop(HighwayBuffer* db, RideNode* node, s16 height);
MATRIX* HighwayNodeViewMatrix(HighwayBuffer* db, RideNode* node, MATRIX* m);
void HighwayDrawScore(HighwayBuffer* db);
void HighwayInit(void);

// highway_buffer.c
void HighwayBuffersInit(void);
void HighwayBufferReset(void);

// highway_camera.c
void HighwayCameraInit(void);
void HighwayCameraUpdate(s32 trackPos);
void HighwayCameraSetPath(s32 pathIndex, u8 mode, s32 step);
void HighwayPathLoad(u8 pathIndex);

// highway_draw.c
void HighwayDrawNumber(HighwayBuffer* db, s32 value, s32 x, s32 y, s16 zeroPad);
void HighwayDrawNumberSmall(HighwayBuffer* db, s32 value, s32 x, s32 y, s16 zeroPad);
void HighwayDrawSprite(HighwayBuffer* db, s16 sprite, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 textureWidth,
                       u8 textureHeight, u8 semiTrans);

// highway_hud.c
u8 HighwayDrawFade(HighwayBuffer* db, u8 mode);
void HighwayGaugeDamage(u8 index, s16 damage);
void HighwayDrawGauges(HighwayBuffer* db);

// highway_input.c
void HighwayInputReset(void);
void HighwayInputUpdate(void);

// highway_kawai.c
void HighwayKawaiModelsInit(void);
void HighwayKawaiModelsUpdate(void);

// highway_object.c
void HighwayObjectsInit(void);
s16 HighwayObjectAlloc(HighwayObject* spawn, s16 parentIndex);
s16 RideObjectIndexAlloc(void);
void RideObjectIndexFree(s16 index);
void HighwayObjectsUpdate(HighwayBuffer* db);
HighwayObject* HighwayObjectSpawn(s16 x, s16 y, s16 z, s16 type, s16 modelId);

// highway_props.c
void HighwayPropsInit(void);
void HighwayPropScriptStep(u8 index, u8* modelId, s16* offset, s16* height, u16* flags, u16* yaw);
void HighwayPropPatternGet(u8 pattern, u8 index, u8* modelId, u8* second, u8* third);

// highway_race.c
void HighwayScratchpadInit(void);
void HighwayBackdropsInit(void);
void HighwayBackdropsDraw(HighwayBuffer* db);
void HighwayRaceInit(void);
void HighwayLoadAssets(void);
void HighwayAudioInit(void);
void HighwayPlaySfx(s32 soundId, s32 slot, s32 cooldown);
void HighwaySetSlotPitch(s32 pitch, s32 slot);
void HighwaySetSlotVolume(s32 volume, u8 slot);
void HighwaySetSlotPan(s32 pan, u8 slot);
void HighwayTrackAdvance(void);
void HighwayEventsUpdate(void);

// highway_rider.c
void HighwayRidersInit(void);
void HighwayRidersUpdate(s32 trackPos, HighwayBuffer* db);
void HighwayRidersSetup(void);
void HighwayEnemyInit(s32 index);
void HighwayRidersClamp(void);
void HighwayRiderClamp(s32 index);
void HighwayEnemiesSpawn(void);
void HighwayEnemySpawn(s32 index);
void HighwayRidersMove(void);
void HighwayRiderMove(s32 index);
void HighwayEnemyMove(s32 index);
void HighwayRidersAction(void);
void HighwayRiderAction(s32 index);
void HighwayRidersDraw(void);
void HighwayRiderDraw(s32 index);
void HighwayRidersDrawEffects(void);
void HighwayRiderDrawEffects(s32 index);
void HighwayRiderEndpoints(s16 index, SVECTOR* rear, SVECTOR* front, s16* outDiff);
void HighwayRidersCollide(void);
void HighwayRiderCollision(s16 a, s16 b, s32 angle);
void HighwayRiderDamage(s32 index, s32 damage);
void HighwayTruckHit(s32 index, s32 angle);
void HighwayRiderSetPath(s32 index, u8 pathIndex);
void HighwayEnemyAi(s32 index);

// highway_track.c
void HighwayTexturesInit(void);
void HighwayRoadUvInit(void);
void HighwayQuadUvSplitV(HighwayQuadUv* src, HighwayQuadUv* top, HighwayQuadUv* bottom);
void HighwayQuadUvSplit8(HighwayQuadUv* src, s32 index);
void HighwayQuadUvSplitH(HighwayQuadUv* src, s32 index);
void HighwayTrackReset(void);
void HighwayTrackGenerateSegment(void);
void HighwayTrackFreeSegment(void);
void HighwayTrackSamplePos(s32 pos, s32 offset, VECTOR* out);
void HighwayTrackSample(s32 pos, s32 offset, VECTOR* out, SVECTOR* rot);
void HighwayTrackSampleNoRoll(s32 pos, s32 offset, VECTOR* out, SVECTOR* rot);
void HighwayTrackSpawnProps(void);

// project.s
POLY_G3* HighwayDrawModelTris(RideModelDrawArgs* args);
POLY_G3* HighwayDrawBackdropTris(RideModelDrawArgs* args);
POLY_FT3* HighwayDrawBackdropFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot);
POLY_FT3* HighwayDrawDepthFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot);

s32 csqrt(s32 a);

#endif
