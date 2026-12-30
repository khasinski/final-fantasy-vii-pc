#ifndef RETAIL_MAGIC_VAHAMUT2_H
#define RETAIL_MAGIC_VAHAMUT2_H

// Neo Bahamut (SUMMON_VAHAMUT2)

#include "effect.h"
#include "summon_camera.h"
#include "view.h"
#include "render_target.h"
#include "work_types.h"
#include "tri_pers3.h"

typedef struct {
    u8 x;
    u8 y;
    u8 z;
    u8 pad;
} Vahamut2Spin; // angles in steps of 16 or 1; also set as one word

// The slot of most parts of the effect
typedef struct {
    s16 startFrame; // EFFECT_DONE ends the part; also the shape, the fighter, or the frame of the parent at the birth
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // the rotation of the light shafts and the rings of the beam
    Vahamut2Spin spin;
    s16 scale;
    s16 fade; // how dark a rock is from the start
    s16 pad1C[2];
} HOST_SLOT Vahamut2Effect;

// The slot of a triangle of light with its point in the middle. Its length is fixed.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation;
    s16 pad14[2];
    s16 width;
    s16 turn;
    s16 pad1C[2];
} HOST_SLOT Vahamut2Ray;

// Where the faces of the broken ground are projected
typedef struct {
    SVECTOR corners[4];
    SVECTOR middle;
    s32 otz;
    s32 opz;
    s32 flag;
} Vahamut2FaceWork;

// How one face of the broken ground flies away
typedef struct {
    s16 delay;
    s16 startFrame; // set to 0, not read
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR rotation;
} Vahamut2GroundPiece;

// The turn and the size of a rock that the beam blows away
typedef struct {
    SVECTOR rotation;
    SVECTOR unused; // nothing reads or writes it
    s16 scale;
} Vahamut2Tumble;

typedef struct {
    MATRIX matrix;
    VECTOR scale;
    DVECTOR xy[3];
    s32 p;
    s32 flag;
} Vahamut2SkyWork;

#define GROUND_FACES 434

// The ground with the fighters rises, climbs to the sky, stands high above the land and breaks; then the fighters fall
// back.
#define RISE_FRAMES 45
#define CLIMB_FRAMES 100
#define SKY_FRAMES 320
#define BREAK_FRAMES 30
#define FALL_FRAMES 40
// The land and the sky: bright during the first two acts of SKY_FRAMES, darker and darker during the third, in which
// the dragon gathers its energy.
#define BRIGHT_FRAMES 218
#define DARKEN_FRAMES 42

#define FLIGHT_FRAMES (RISE_FRAMES + CLIMB_FRAMES + SKY_FRAMES)

// The fall is not upright: it begins this far to the side.
#define FALL_HEIGHT 20000
#define FALL_WAY 5000

// Loads the matrix of a turned model at a point of the world into the GTE.
#define PLACE_SCENE_MODEL(work, x, y, z, size)                                                                         \
    (work)->matrix.t[0] = x;                                                                                           \
    (work)->matrix.t[1] = y;                                                                                           \
    (work)->matrix.t[2] = z;                                                                                           \
    (work)->scale.vx = (work)->scale.vy = (work)->scale.vz = size;                                                     \
    ScaleMatrix(&(work)->matrix, &(work)->scale);                                                                      \
    CompMatrix(&g_MagicView, &(work)->matrix, &(work)->matrix);                                                        \
    SetRotMatrix(&(work)->matrix);                                                                                     \
    SetTransMatrix(&(work)->matrix)

// Projects the triangle of a ray flat on the screen, from the position of the slot. The caller adds it to a list.
#define PROJECT_RAY(work, ray, prim, innerColor, outerColor)                                                           \
    SetRotMatrix(&g_MagicView);                                                                                        \
    SetTransMatrix(&g_MagicView);                                                                                      \
    (work)->otz = RotTransPers(&(ray)->pos, (int*)&(work)->screen, (int*)&(work)->p, (int*)&(work)->flag);             \
    RotMatrixYXZ(&(ray)->rotation, &(work)->matrix);                                                                   \
    ReadGeomOffset(&(work)->offsetX, &(work)->offsetY);                                                                \
    (work)->matrix.t[0] = (work)->screen.vx - (work)->offsetX;                                                         \
    (work)->matrix.t[1] = (work)->screen.vy - (work)->offsetY;                                                         \
    (work)->matrix.t[2] = ReadGeomScreen();                                                                            \
    (work)->scale.vy = (work)->scale.vz = 0x1000;                                                                      \
    ScaleMatrix(&(work)->matrix, &(work)->scale);                                                                      \
    SetRotMatrix(&(work)->matrix);                                                                                     \
    SetTransMatrix(&(work)->matrix);                                                                                   \
    prim = MagicProjectTriG3();                                                                                        \
    PRIM_WORD((prim)->r0) = innerColor;                                                                                \
    PRIM_WORD((prim)->r1) = PRIM_WORD((prim)->r2) = outerColor

extern Vahamut2Effect g_BattleEffectSlots[];

extern s32 g_MagicGroundModel[];
extern s32* g_MagicRockModels[3];
extern SVECTOR g_MagicChargePos;
MATRIX g_MagicBeamMatrix;
MATRIX g_MagicPlace;
s32 g_MagicTargets;

extern ScaleWork* g_MagicSkyPlaneWork;
extern MATRIX g_MagicSkyPlaneMat;
extern ModelRenderDesc g_MagicSkyPlaneDesc;
extern MATRIX g_MagicOverlayMat;
extern ModelRenderDesc g_MagicOverlayModel;
extern SpriteAnim g_MagicBoltAnim;
extern SpriteAnim g_MagicDustAnim;

s32 MagicFallOffsetX(s32 y);
void* MagicAddGroundFaces(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* matrix);

// Parts that the sequence starts
void MagicStartFighter(s32 actor, s32 callbackArg);
void MagicSpawnBolts(void);
void MagicDrawGround(void);
void MagicSpawnDust(void);
void MagicSpawnRocks(void);
void MagicDrawSkyPlane(void);
void MagicDrawFlareOverlay(void);
void MagicDrawFlares(void);
void MagicSpawnShafts(void);
void MagicDrawTerrainPatch(void);
void MagicDrawSky(void);
void MagicSpawnEnergyOrbs(void);
void MagicDrawChargeBall(void);
void MagicSpawnRays(void);
void MagicDrawBeam(void);
void MagicSpawnDebris(void);
void MagicSpawnFallingRocks(void);
void MagicSpawnFallRays(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicTerrainPatchDesc;
extern ModelRenderDesc g_MagicShadowDesc;

// Positions and transforms
extern MATRIX g_MagicShadowMatrix;
MATRIX g_MagicTerrainMatrix;
extern CVECTOR g_MagicSkyColor;
extern CVECTOR g_MagicHorizonColor;
extern SVECTOR g_MagicHorizonPoint;
extern SVECTOR g_MagicSkyTopPoint;
extern SVECTOR g_MagicSkyBottomPoint;

// Drawing buffers and scratchpad pointers
extern ModelWork* g_MagicTerrainWork;
TILE g_MagicSkyTiles[2];
extern POLY_G4 g_MagicSkyUpper[2];
extern POLY_G4 g_MagicSkyLower[2];
extern Vahamut2SkyWork* g_MagicSkyWork;

// Scene state and timing
extern s32 g_MagicSkyPage;

#endif
