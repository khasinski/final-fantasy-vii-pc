#ifndef MAGIC_NANNTOKA_H
#define MAGIC_NANNTOKA_H

#include "effect.h"
#include <inline_c.h>

// Stars rush past in space, then the picture of space breaks into pieces that fly away, and the battle comes back.
#define RETURN_FRAME 225 // of the scene and of the stars: the battle comes back
#define PIECE_COLUMNS 40
#define PIECE_ROWS 21
#define PIECE_TURNS 15
#define STAR_COUNT 300 // in use
#define STAR_ROOM 400
#define STAR_HIDDEN_FRAMES 10
#define STAR_X 0
#define STAR_Y -1100
#define STAR_Z 20000

typedef struct {
    SVECTOR pos; // pad: which of the turns it follows
    SVECTOR speed;
    u32 textureLeft;  // u and v of the upper left corner
    u32 textureRight; // and of the upper right one, with the page
} MagicPiece;

// The two ends of a line of the picture
typedef struct {
    u32 left;  // u and v with the palette
    u32 right; // with the page
} MagicBandTexture;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 frame; // 0 while the entry is free; stops at STAR_HIDDEN_FRAMES
    s16 speedX;
    s16 speedY;
    s16 speedZ;
    s16 length; // of its trail, 4096 reaches back to where it came from
    CVECTOR color;
} MagicStar;

// What MagicUpdateScene does next
typedef enum { SCENE_WIPE, SCENE_LEAVE_BATTLE, SCENE_ROCKS, SCENE_QUESTION, SCENE_RETURN, SCENE_END } MagicSceneStep;

// Also of the tasks that keep only the frame: the stars, the break and the band
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad4[12];
    s16 step; // MagicSceneStep
    s16 pad1E;
} HOST_SLOT MagicSceneEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 padC[4];
    s16 angle;
    s16 turn;
    s16 pad18[2];
    s16 scale;
    s16 pad1E;
} MagicQuestionEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pitch;
    s16 pitchTurn;
    s16 yaw;
    s16 yawTurn;
    s16 scale;
    s16 model;
} HOST_SLOT MagicRockEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 roll;
    s16 rollTurn;
    s16 yaw;
    s16 yawTurn;
    s16 scale;
    s16 pad16[5];
} MagicStarfieldEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad4[8];
    s16 scale;
    s16 growth;
    s16 pad18[4];
} MagicWipeFanEffect;

// The slot of an effect, by what it does.
typedef union {
    MagicSceneEffect scene;
    MagicQuestionEffect question;
    MagicRockEffect rock;
    MagicStarfieldEffect starfield;
    MagicWipeFanEffect wipe;
} HOST_SLOT MagicPart;

// The renderer's variables, in the scratchpad.
typedef struct {
    s32 pad0[3];
    s32 flag;
    SVECTOR vertices[4];
    MATRIX matrix;
    MATRIX turns[PIECE_TURNS];
    s32 pad230[4];
    VECTOR distance;
} MagicSceneWork;

#define SCENE_WORK ((MagicSceneWork*)PSX_SCRATCHPAD(0x000))

extern MagicPart g_BattleEffectSlots[];
s32 g_MagicHitTargets;
s32 g_MagicBreakPending; // the first of the two starfields to end starts the break and clears it
MagicPiece g_MagicPieces[PIECE_ROWS][PIECE_COLUMNS];
SVECTOR g_MagicPieceAngles[PIECE_TURNS];
SVECTOR g_MagicPieceTurns[PIECE_TURNS];
MagicStar g_MagicStars[STAR_ROOM];
extern MagicBandTexture g_MagicBandTextures[];

void MagicInitPieces(void);
void MagicAddPieces(MagicSceneWork* work);
void MagicAddStars(MagicSceneWork* work, s32 frame);
void MagicUpdateStars(void);
void MagicClearStars(void);
void MagicDrawBreak(void);
void MagicCopyScreen(s32 otz);
void MagicUpdateScene(void);

#endif
