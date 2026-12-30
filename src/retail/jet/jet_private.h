#ifndef JET_PRIVATE_H
#define JET_PRIVATE_H

// The roller coaster shooter of the Gold Saucer. Based on the US JET research in Xeeynamo/ff7-decomp.

#include <game.h>
#include <inline_o.h>
#include <libetc.h>

#define RIDE_NODES 200
#define RIDE_MODELS 140
#define RIDE_MODEL_IDS 100
#define RIDE_TRIANGLES g_JetXbinAdr.triangles
#define RIDE_TEXTURED_TRIS g_JetXbinAdr.texturedTris
#define RIDE_MODEL_INFO g_JetXbinAdr.modelInfo
#define RIDE_PROJECTION 256
#define RIDE_OBJECT JetObject
#define RIDE_PATH_X(x, dx) ((x) + (dx))
#include "../ride.h"

// Nine write cursors, each reset to the start of its own buffer below.
struct RidePrimBuffer {
    /* 0x0000 */ POLY_F3* f3Cursor;
    /* 0x0004 */ POLY_F4* f4Cursor;
    /* 0x0008 */ POLY_G3* g3Cursor;
    /* 0x000C */ POLY_G4* g4Cursor;
    /* 0x0010 */ POLY_FT3* ft3Cursor;
    /* 0x0014 */ POLY_FT4* ft4Cursor;
    /* 0x0018 */ POLY_GT3* gt3Cursor;
    /* 0x001C */ POLY_GT4* gt4Cursor;
    /* 0x0020 */ LINE_F2* lineCursor;
    /* 0x0024 */ POLY_F3 f3[1];
    /* 0x0038 */ POLY_F4 f4[1];
    /* 0x0050 */ POLY_G3 g3[0x640];
    /* 0xAF50 */ POLY_G4 g4[0x1E];
    /* 0xB388 */ POLY_FT3 ft3[1];
    /* 0xB3A8 */ POLY_FT4 ft4[0x12C];
    /* 0xE288 */ POLY_GT3 gt3[1];
    /* 0xE2B0 */ POLY_GT4 gt4[1];
    /* 0xE2E4 */ LINE_F2 line[1];
}; // size: 0xE2F4

typedef struct {
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV disp;
    /* 0x0070 */ OT_TYPE ot[0x1000];
    /* 0x4070 */ OT_TYPE otOverflow[10]; // the farthest packets land here and are not drawn
    /* 0x4098 */ OT_TYPE hudOt[0xB4];    // drawn last: cart, displays and fades
    /* 0x4368 */ RidePrimBuffer prims;
} JetBuffer; // size: 0x1265C

#define JET_CAMERA_HEIGHT (-100) // from the track, as the parameter of JetTrackSample

// Speed after the picture has faded in, in 16.16 track points a frame.
#define JET_START_SPEED 0x4000

// Indices into g_JetSpriteTPage and g_JetSpriteClut.
enum JetSprite {
    JET_SPRITE_CURSOR = 0,
    JET_SPRITE_BEAM = 1,
    JET_SPRITE_TPAGE_RESET = 5,
    JET_SPRITE_SCORE = 7,
    JET_SPRITE_DIGITS = 8,
    JET_SPRITE_PAUSE = 9,
    JET_SPRITE_SCORE_FRAME = 10,
    JET_SPRITE_GAUGE_FRAME = 11,
};

// Indices into g_RideModelTable.
enum JetModelId {
    JET_MODEL_PLACEHOLDER = 29,
    JET_MODEL_BLUE_PLANE = 30,
    JET_MODEL_FLAME = 41,
    JET_MODEL_DEBRIS = 42,
    JET_MODEL_STARFIELD = 59,
    JET_MODEL_SHARD = 60,    // first of three variants
    JET_MODEL_SPARKLE = 63,  // first of three variants
    JET_MODEL_CONFETTI = 68, // first of three: red, blue, yellow
    JET_MODEL_BEAM_ORIGINS = 79,
    JET_MODEL_UFO = 91,
    JET_MODEL_UFO_HIT = 92,
};

// What happens when an object runs out of health.
enum JetObjectAwardMode {
    JET_AWARD_SPARKLE_BURST = 1,  // Spawns three sparkle impacts.
    JET_AWARD_SHARD_BURST = 2,    // Spawns three shard fragments.
    JET_AWARD_TILT = 3,           // Adds points and tilts the surviving target.
    JET_AWARD_NO_DEBRIS = 4,      // Removes the target without spawning debris.
    JET_AWARD_SPARKLE_SHOWER = 5, // Spawns 100 sparkles; also flashes the UFO.
};

// Per-type parameters, copied from the spawn record.
typedef union {
    s32 raw[0x14];
    struct {
        /* 0x00 */ s32 points;
        /* 0x04 */ s32 loopPath;
        /* 0x08 */ s32 endSegment; // freed once the ride passes this track segment
        /* 0x0C */ s32 reservedC[7];
        /* 0x28 */ enum JetObjectAwardMode awardMode;
        /* 0x2C */ s32 awardTilt;
        /* 0x30 */ s32 middleSegment; // of the track, between the spawn and endSegment in 34 spawns, else 0; never read
        /* 0x34 */ s32 health;
        /* 0x38 */ s32 reserved38[3];
        /* 0x44 */ s32 spawnSfx;
        /* 0x48 */ s32 deathSfx;
        /* 0x4C */ s32 reserved4C;
    } common;
    struct {
        /* 0x00 */ s32 reserved0[3];
        /* 0x0C */ s32 tiltRange;
        /* 0x10 */ s32 yawStep;
    } balloon;
    struct {
        /* 0x0 */ s32 reserved0[3];
        /* 0xC */ s32 fallSegment;
    } stalactite;
    struct {
        /* 0x0 */ s32 reserved0[3];
        /* 0xC */ s32 startSegment;
    } triggered;
    struct {
        /* 0x0 */ s32 reserved0[3];
        /* 0xC */ s32 rotStep[3];
    } rotator;
    struct {
        /* 0x00 */ s32 reserved0[3];
        /* 0x0C */ s32 startRot[2];
        /* 0x14 */ s32 flipSegment;
        /* 0x18 */ s32 flipStep;
        /* 0x1C */ s32 flipFrames;
    } flip;
    struct {
        /* 0x00 */ s32 reserved0[3];
        /* 0x0C */ s32 startRot[3];
        /* 0x18 */ s32 rotStep[3];
        /* 0x24 */ s32 reserved24[5];
        /* 0x38 */ s32 wasHit;
    } spinner;
    struct {
        /* 0x00 */ s32 reserved0[3];
        /* 0x0C */ s32 riseSpeed;
        /* 0x10 */ s32 riseDecel;
    } firework;
    struct {
        /* 0x0 */ s32 reserved0[3];
        /* 0xC */ s32 debrisCount;
    } burst; // explosion and eruption
    struct {
        /* 0x0 */ s32 minScore;
    } scoreCheck;
    struct {
        /* 0x0 */ s32 delay; // vsyncs
        /* 0x4 */ s32 accel;
        /* 0x8 */ s32 accelFrames;
    } stop;
    struct {
        /* 0x0 */ s32 step;
        /* 0x4 */ s32 frames;
        /* 0x8 */ s32 minSpeed; // step applies only above it
    } speedChange;
} JetObjectParams; // size: 0x50

// The behaviour state an object's type handler drives.
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 hit;
    /* 0x08 */ s32 modelId;
    /* 0x0C */ s32 life; // 0 frees the object
    /* 0x10 */ s32 needsInit;
    /* 0x14 */ s32 age;
    /* 0x18 */ s32 pathIndex;
    /* 0x1C */ s32 speed;
    /* 0x20 */ char pad20[8];
    /* 0x28 */ union {
        struct {
            /* 0x0 */ s32 pathPos; // 16.16: path point index and fraction
            /* 0x4 */ s32 pathEnd;
        } path;
        struct {
            /* 0x0 */ s32 targetTilt;
            /* 0x4 */ s32 tilt;
            /* 0x8 */ s32 pathPos;
            /* 0xC */ s32 pathEnd;
        } balloon;
        struct {
            /* 0x0 */ s32 reserved0;
            /* 0x4 */ s32 fallSpeed;
        } stalactite;
        struct {
            /* 0x0 */ s32 step;
            /* 0x4 */ s32 startX;
            /* 0x8 */ s32 startY;
            /* 0xC */ s32 startZ;
        } incoming;
        struct {
            /* 0x0 */ s32 frame;
        } flip;
        struct {
            /* 0x0 */ s32 x;
            /* 0x4 */ s32 y;
            /* 0x8 */ s32 z;
        } velocity;
        struct {
            /* 0x0 */ s32 velX;
            /* 0x4 */ s32 velZ;
            /* 0x8 */ s32 velY;
        } eruptionDebris;
        struct {
            /* 0x0 */ s32 accelerating;
            /* 0x4 */ s32 startVsync;
            /* 0x8 */ s32 accelFrame;
        } stop;
        struct {
            /* 0x0 */ s32 velY;
        } jump;
    } vars;
    /* 0x38 */ char pad38[0x18];
    /* 0x50 */ JetObjectParams params;
} JetObjectState; // size: 0xA0

#define JET_OBJECTS 100

#define JET_BOX_FACES 6

typedef struct {
    /* 0x00 */ VECTOR position;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ SVECTOR rotation;
    /* 0x20 */ char pad20[8];
    /* 0x28 */ JetObjectState state;
    /* 0xC8 */ s32 pathLen;
    /* 0xCC */ SVECTOR* path;
    /* 0xD0 */ s32 : 32;
    /* 0xD4 */ RideNode* node;
    /* 0xD8 */ s16 index; // -1 when free
    /* 0xDA */ s16 active;
    /* 0xDC */ SVECTOR boxPoints[8]; // the centres of the six faces; the last two are projected, but never set
    /* 0x11C */ u32 boxScreenXY[8];
} JetObject; // size: 0x13C

typedef struct {
    /* 0x00 */ u32 pad0[4];
    /* 0x10 */ MATRIX worldMatrix;
    /* 0x30 */ MATRIX viewMatrix;
    /* 0x50 */ u32 area50[2];
    /* 0x58 */ u32 area58[2];
    /* 0x60 */ u32 area60;
    /* 0x64 */ u32 area64;
} JetScratchpad;

#define JET_SCRATCHPAD ((JetScratchpad*)getScratchAddr(0))

// One scheduled object spawn, read from xbin stream 0xE.
typedef struct {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 : 16;
    /* 0x04 */ s16 modelId;
    /* 0x06 */ s16 : 16;
    /* 0x08 */ s32 pathIndex;
    /* 0x0C */ s32 speed;
    /* 0x10 */ JetObjectParams params;
} JetObjectSpawn; // size: 0x60

// From XBINADR.BIN: pointers to the xbin streams in the decompressed XBIN2.BIN.
typedef struct {
    /* 0x00 */ uintptr_t musicData;
    /* 0x04 */ RideModelInfo* modelInfo;
    /* 0x08 */ u16* trackAdds;
    /* 0x0C */ u16* trackRemoves;
    /* 0x10 */ u8* trackPaths;
    /* 0x14 */ s32* trackPathOffsets;
    /* 0x18 */ s32* trackPathLengths;
    /* 0x1C */ SVECTOR* trackRotations;
    /* 0x20 */ u16* triangleAdds;
    /* 0x24 */ u16* triangleRemoves;
    /* 0x28 */ RideTriangle* triangles;
    /* 0x2C */ u8* objectPaths;
    /* 0x30 */ s32* objectPathOffsets;
    /* 0x34 */ s32* objectPathLengths;
    /* 0x38 */ JetObjectSpawn* spawns;
    /* 0x3C */ u8* spawnCounts;
    /* 0x40 */ RideTexturedTriangle* texturedTris;
} JetXbinAdr;

extern VECTOR g_JetCameraPosCopy;
extern s16 g_JetBeam0OriginX;
extern s16 g_JetBeam0OriginY;
extern s16 g_JetBeam1OriginX;
extern s16 g_JetBeam1OriginY;
extern s32 g_JetSpeed;
extern u16 g_JetSpriteTPage[12];
extern u16 g_JetFadeClut;
extern s16 g_JetPopupTimer;
extern s16 g_JetPopupPoints;
extern s16 g_JetPopupModelId;
extern u16 g_JetFadeTPage;
extern JetBuffer g_JetBuffers[2];
extern s32 g_JetScore;
extern s32 g_JetTrackSegment;
extern u8 g_JetBeamScroll;
extern JetBuffer* g_JetBufferPtr;
extern JetXbinAdr g_JetXbinAdr;
extern u8 g_JetFiring;
extern s32 g_JetCameraPathPos;
extern s16 g_JetShotPower;
extern u8 g_JetShotRepeatCounter;
extern s16 g_JetCursorX;
extern s16 g_JetCursorY;
extern u8 g_JetPopupVisible;
extern u8 g_JetDrawEnabled;
extern u8 g_JetExit;
extern SVECTOR g_JetPopupRot;
extern u16 g_JetSpriteClut[12];

// jet.c
u16 MINI_Jet(void);
void JetDrawObjectAndCheckHit(JetBuffer* db, RideNode* node, s16 otIndex, s32 unused, JetObject* object);
void JetDrawCartAndProjectBeams(JetBuffer* db, RideNode* node, s16 otIndex, s32 unused, JetObject* object);
void JetTrackSample(u32 trackPosition, s32 heightOffset, VECTOR* position, SVECTOR* rotation);
void JetPlaySfx(s16 soundId);

// jet_buffer.c
void JetBuffersInit(void);

// jet_object.c
void JetObjectsInit(void);
void JetObjectsUpdate(JetBuffer* db);

// project.s
void JetProjectBox(SVECTOR* points, u32* screen);
void JetProject3Points(SVECTOR* points, u32* screen);
POLY_G3* JetDrawModelTris(RideModelDrawArgs* args);
POLY_G3* JetDrawModelTrisUI(RideModelDrawArgs* args);
POLY_G3* JetDrawTriangle(RideTriangle* triangle, POLY_G3* prim, OT_TYPE* ot, RideTriangle* sameTriangle);
POLY_FT4* JetDrawTrackQuad(SVECTOR* left, POLY_FT4* prim, OT_TYPE* ot, SVECTOR* right);

#endif
