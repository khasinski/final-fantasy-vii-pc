#ifndef RETAIL_MAGIC_SIVA_H
#define RETAIL_MAGIC_SIVA_H

#include "effect.h"
#include "view.h"
#include "work_types.h"

// Shiva: snow drifts in while the summon appears, she gathers cold in her hand and sends shards
// of ice to the targets. Blocks of ice grow there and break up.
#define ICE_COUNT 4
#define PARTICLE_COUNT 200
#define FORCE_COUNT 5 // that MagicAddForce looks through; the lists of the effect are shorter
#define PUFF_COUNT 500
#define ICE_SHARD_COUNT 60 // that fly at once: four a frame, for 15 frames each

typedef struct {
    s16 startFrame; // of a block of ice: which one it is
    s16 frame;
    // Of a block of ice: the rotation of its shards. The glow and the flashes do not read it, they stay at the hand.
    SVECTOR pos;
    // Of a flash: its rotation, of a block of ice: the spin of its shards, of an ice shard: against its way
    SVECTOR velocity;
    MATRIX* matrix;
    s16 size;
    s16 shard; // the first of a block of ice
    s32 pad1C;
} HOST_SLOT MagicSivaEffect;

// Something that pushes the particles about.
enum { FORCE_FREE, FORCE_FAN, FORCE_PULL, FORCE_WIND, FORCE_SWIRL, FORCE_END = -1 };

typedef struct {
    s16 kind;
    s16 unused; // only cleared
    SVECTOR pos;
    SVECTOR strength; // of a fan also the direction, of a swirl the axis
} MagicForce;

typedef struct {
    s16 forces; // the ones that act on it, as a mask
    s16 life;   // frames left, 0: free
    SVECTOR pos;
    SVECTOR velocity;
    void (*draw)(SVECTOR* pos, SVECTOR* lastPos, s32 life);
} MagicParticle;

// A sparkle that an ice shard leaves behind
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
} MagicPuff;

typedef struct {
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR rotation; // this and the spin are only set: the shards of a block all turn alike
    SVECTOR spin;
} MagicShard;

// A face of the blocks of ice, with a colour and a page of its own. It addresses vertices by byte offset into the pool.
typedef struct {
    s16 v0, v1, v2;
    u16 tpage;
    u32 color; // with the GPU code
    u32 uv0;   // with the clut
    u16 uv1;
    u16 uv2;
} IceTriangle;

// The faces with four corners follow the triangles.
typedef struct {
    s16 v0, v1, v2, v3;
    u32 color;
    u32 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 tpage;
} IceQuad;

typedef union {
    s16* list; // the number of faces, before them
    IceTriangle* triangle;
    IceQuad* quad;
} IceFacePtr;

// Of a block of ice: the start is laid out like ModelWork
typedef struct {
    s32 pad[2];
    VECTOR scale;
    MATRIX matrix;
    MATRIX parent;
} IceWork;

extern MagicSivaEffect g_BattleEffectSlots[];
MagicForce* g_MagicForces;
SVECTOR g_MagicHandPos;
extern s32* g_MagicIceModels[ICE_COUNT];
extern SVECTOR g_MagicIcePositions[ICE_COUNT];

void MagicApplyForces(MagicParticle* particle);
s32 MagicUpdateParticles(void);
void MagicClearParticles(void);
MagicParticle* MagicAddParticle(SVECTOR* pos, SVECTOR* velocity, s32 life);
void MagicClearPuffs(void);
MagicPuff* MagicAddPuff(void (*draw)(MagicPuff* puff));
void MagicUpdatePuffs(void);
void MagicSetForces(MagicForce* forces);
void* MagicAddIce(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);
void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim, MATRIX* matrix);
void MagicDrawVeil(void);
void MagicUpdateSnow(void);
void MagicUpdateGather(void);
void MagicUpdateRelease(void);
void MagicDrawIceShard(void);

// Positions and transforms
extern SVECTOR g_MagicSceneRotation;
MATRIX g_MagicScene; // where the scene plays: 5000 before the targets, on the side of the caster
MATRIX g_MagicIceMatrices[ICE_COUNT];
extern SVECTOR g_MagicBurstRotation;
MATRIX g_MagicBurstMatrices[60];
extern SVECTOR g_MagicSwirlAxis; // in the space of the finger
extern MATRIX* g_MagicFingerWork;
extern SVECTOR g_MagicHandOffset;
extern SVECTOR g_MagicSummonOffset;
extern SVECTOR* g_MagicSummonWork;
MATRIX g_MagicShardMatrices[616];
extern SVECTOR g_MagicSnowVelocity;
extern SVECTOR* g_MagicSnowWork; // this and the others below: in the scratchpad

// Camera scripts
extern s16 g_MagicCameraScript1[];
extern s16 g_MagicCameraScript2[];

// Scene state and timing
extern MagicForce g_MagicSnowForces[];
extern MagicForce g_MagicHandForces[];
extern MagicForce g_MagicReleaseForces[];
u8 g_MagicBurstFrames[91808]; // the frameCount of its animation
extern s32 g_MagicBurstCursor;
s32 g_MagicTargets;
MagicShard g_MagicShards[6591];
extern s32 g_MagicSparkleTimer;   // for all ice shards together
u8 g_MagicSparkleFrames[200]; // the frameCount of its animation

// Drawing buffers and scratchpad pointers
extern FaceWork* g_MagicFaceWork;
extern IceWork* g_MagicIceWork;
extern ScaleWork* g_MagicBurstWork;
extern VectorWork* g_MagicBurstsWork;
extern VectorWork* g_MagicHandWork;
extern ScaleWork* g_MagicFlashWork;
extern ModelWork* g_MagicIceShardWork; // the rotation is not used

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicIce;
SpriteRenderDesc g_MagicBurst;
extern SpriteRenderDesc g_MagicSnow;
ModelRenderDesc g_MagicVeil;
extern ModelRenderDesc g_MagicGlow;
extern ModelRenderDesc g_MagicFlash;
extern SpriteRenderDesc g_MagicSparkle;
extern ModelRenderDesc g_MagicIceShard;

#endif
