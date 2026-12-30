#ifndef RETAIL_MAGIC_HADES_H
#define RETAIL_MAGIC_HADES_H

#include "effect.h"
#include "attack_target.h"

#define HADES_SCRATCHPAD PSX_SCRATCHPAD(0x000)
#define HADES_RIBBON_POINTS 64
#define HADES_RIBBON_COUNT 32 // the trails: first of the waves, later of the ribbons and the ring of light
#define HADES_PUFF_POOLS 5
#define HADES_PUFF_COUNT 300
#define HADES_SMOKE_COUNT 200
#define HADES_SMOKE_COLORS 16
#define HIT_COLOR_COUNT 4
#define HADES_BREW_PALETTES 15
#define FIRE_COUNT 4
#define FIRE_CYCLE 8 // pictures of a fire
#define PILLAR_COUNT 4
#define WAVE_COUNT 2
#define FLOW_POINT_COUNT 20
#define BLAST_PARTICLE_COUNT 300

typedef struct {
    u8 u;
    u8 v;
} HadesUv;

// The renderers' variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otShift;
    void* prim;
    s32 tpage;
    s32 opz;
    s32 pad18;
    s32 otz;
    s32 prevOtz;
    s32 flag;
    SVECTOR v[4]; // of the face, or the offsets of the two edges of a ribbon and its point
    SVECTOR edge[4];
    s32 sxy[3];
    u8 pad74[0x14];
    s32 prevSxy[3];
    u8 pad94[0x14];
    s32 farColor;
    s32 color;
    s32 shaded;
    s32 prevShaded;
    s32 farColor2;
    s32 color2;
    s32 shaded2;
    s32 prevShaded2;
    SVECTOR rot;
    MATRIX mat;
    u8 padF0[0x20];
    VECTOR ray0;
    VECTOR ray1;
    HadesUv uv[4];
} HadesDrawCtx;

#define SCRATCHPAD ((HadesDrawCtx*)HADES_SCRATCHPAD)

// Colours of the wave, of its lower and of its upper edge.
typedef struct {
    s32 color;
    s32 farColor;
    s32 color2;
    s32 farColor2;
} HadesWaveColors;

// The latest points of something that moves, oldest at the tail.
typedef struct {
    s32 head;
    s32 tail;
    s32 count;
    s32 capacity;
    s32 lastHead; // set, but nothing reads it
    SVECTOR* entries[HADES_RIBBON_POINTS];
} HadesRingBuf;

typedef struct {
    s16 active;
    s16 frame;
    s16 x;
    s16 y;
    s16 z;
    s16 shrink;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 gravity;
    s16 color;
    s16 scale;
} HadesSmokeParticle;

// A spark that the nearest two points of the flow field carry along.
typedef struct {
    s16 frame; // 0: free
    s16 lifetime;
    s16 x;
    s16 y;
    s16 z;
    s16 pad0A;
    s16 red; // the colour swings between red and blue; both are read as one word
    s16 blue;
    s16 colorStep;
    s16 toBlue;
    s16 inertia;
    s16 scale;
} HadesFlowParticle;

typedef struct {
    s16 active;
    s16 frame;
    s16 x;
    s16 y;
    s16 z;
    s16 growth;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 gravity;
    s16 red; // as in HadesFlowParticle
    s16 blue;
    s16 colorStep;
    s16 toBlue;
    s16 pad1C;
    s16 scale;
} HadesBlastParticle;

typedef struct {
    s16 active;
    s16 frame;
    s16 x;
    s16 y;
    s16 z;
    s16 pad0A;
    s16 vx;
    s16 pad0E;
    s16 vz;
    s16 pad12[2];
    s16 scale;
} HadesPuffParticle;

// All particles; the memory held the texture until it was uploaded.
typedef struct {
    union {
        HadesPuffParticle puffs[HADES_PUFF_POOLS][HADES_PUFF_COUNT]; // one pool for each source of dust
        HadesFlowParticle flow[HADES_PUFF_POOLS * HADES_PUFF_COUNT];
    } u;
    HadesSmokeParticle smoke[HADES_SMOKE_COUNT];
    HadesBlastParticle blast[BLAST_PARTICLE_COUNT];
} HadesParticles;

// A point that carries the sparks along
typedef struct {
    SVECTOR pos;
    SVECTOR velocity;
} HadesFlowPoint;

// Sequence driver slot; stores the targets' centre alongside the frame counter.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR center;
    s16 pad0C[10];
} HadesSequenceEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[4];
    s16 radius; // of the dust, see SET_DISC_RADIUS
    s16 angle;
    s16 spin;
    s16 radiusStep;
    s16 reach; // how far the disc is there, from its centre
    s16 reachStep;
    s16 height;
    s16 heightStep;
    s16 pad1C[2];
} HadesDiscEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 angle;
    s16 pad10;
    s16 spin;
    s16 scale; // or the radius of the target
    s16 scaleStep;
    s16 color;
    s16 colorFrames; // from one colour to the next
    s16 unused1C;    // set, but nothing reads it
    s16 pad1E;
} HadesHitEffect;

// Of the two functions that are left over in hades_models.c
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 x;
    s16 y;
    s16 z;
    s16 pad0A[7];
    s16 floor; // as in HadesPillarEffect
    s16 speed;
    s16 pad1C[2];
} HadesModelEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 rise; // negative: up
    s16 pad10[4];
    s16 floor; // what is lower than this is still hidden
    s16 floorStep;
    s16 index;
    s16 frames;
} HadesPillarEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[4];
    s16 tilt;
    s16 pad0E[2];
    s16 phase;
    s16 pad14[6];
} HadesChandelierEffect;

// Clouds of dust that start around a point
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 speed;
    s16 pad10;
    s16 speedStep;
    s16 pad14[2];
    s16 spawnCount; // clouds that start in this frame
    s16 pad1A;
    s16 pool;
    s16 pad1E;
} HadesPuffsEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 angle;
    s16 pad10[2];
    s16 width;
    s16 widthStep;
    s16 distance;
    s16 rise;
    s16 index;
    s16 lifetime; // the spawner counts the ribbons per frame here
} HadesRibbonEffect;

// The smoke, which uses only the frame, and a burst
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[5];
    s16 angle;
    s16 pad10[2];
    s16 height;
    s16 heightStep;
    s16 pad18[4];
} HadesSmokeEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[8];
    s16 sideA;
    s16 sideB;
    s16 firstPicture; // of the cycle
    s16 pulse;
    s16 index;
    s16 pad1E;
} HadesFireEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[5];
    s16 angle;
    s16 pad10[6];
    s16 index;
    s16 pad1E;
} HadesWaveEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C;
    s16 angle; // about the middle
    s16 pad10;
    s16 angleStep; // change in one frame
    s16 radius;
    s16 pad16;
    s16 rise;
    s16 pad1A;
    s16 index;
    s16 pad1E;
} HadesTrailEffect;

// The slot of an effect, by what it does
typedef union {
    EffectSlot base;
    HadesSequenceEffect sequence;
    HadesDiscEffect disc;
    HadesHitEffect hit;
    HadesModelEffect model;
    HadesPillarEffect pillar;
    HadesChandelierEffect chandelier;
    HadesPuffsEffect puffs;
    HadesRibbonEffect ribbon;
    HadesSmokeEffect smoke;
    HadesFireEffect fire;
    HadesWaveEffect wave;
    HadesTrailEffect trail;
} HOST_SLOT HadesEffect;

extern HadesEffect g_BattleEffectSlots[];
SVECTOR g_MagicCircleVerts[64]; // pad: the depth on the screen
s32 g_MagicCircleSxy[64];
s32 g_MagicPrevCircleSxy[64];
HadesRingBuf g_MagicRingBufs[HADES_RIBBON_COUNT];
SVECTOR g_MagicRingPoints[HADES_RIBBON_COUNT][HADES_RIBBON_POINTS];
s32 g_MagicTargets;
s32 g_MagicRibbonCount;
extern MATRIX g_MagicDiscMat;   // of the top of the disc, where the fires stand
extern SVECTOR g_MagicStageRot; // vy: 0x800 unless the targets have a smaller z than the caster
extern MATRIX g_MagicStageMat;
MATRIX g_MagicWorldMat;
MATRIX g_MagicDiscWorldMat;
MATRIX g_MagicChandelierMat;
MATRIX g_MagicCauldronMat; // of the cauldron of Hades, where the smoke and the blast come from
MATRIX g_MagicCauldronWorldMat;
extern s32 g_MagicDiscModel[];
extern s32 g_MagicPillarModel[];
extern s32 g_MagicFireStarts[FIRE_COUNT];
extern s32 g_MagicFireAngles[FIRE_COUNT];
extern s32 g_MagicFireFrames[FIRE_COUNT];
extern s32 g_MagicChandelierFireX[FIRE_COUNT];
extern s32 g_MagicChandelierFireZ[FIRE_COUNT];
extern s32 g_MagicPillarWidths[PILLAR_COUNT];
extern s32 g_MagicPillarHeights[PILLAR_COUNT];
extern s32 g_MagicPillarAngles[PILLAR_COUNT];
extern s32 g_MagicPillarRiseFrames[PILLAR_COUNT];
extern s32 g_MagicPillarX[PILLAR_COUNT];
extern s32 g_MagicPillarZ[PILLAR_COUNT];
extern s32 g_MagicPillarStarts[PILLAR_COUNT];
extern s32 g_MagicPillarDepths[PILLAR_COUNT];
extern HadesFlowPoint g_MagicFlowPoints[FLOW_POINT_COUNT];
extern s32 g_MagicWaveFrames[WAVE_COUNT];
HadesParticles* g_MagicParticles;
u16 g_MagicPalettes[HADES_BREW_PALETTES][16]; // of the brew in the cauldron, moved on by one in each
s32 g_MagicDiscRadius;
s32 g_MagicFinished; // negative once the model of Hades is gone

// The places of a point and of the next one in a trail: they go round at the end of the buffer.
#define TRAIL_STEP(trail, read, next)                                                                                  \
    if ((read) >= (trail)->capacity) {                                                                                 \
        (read) = 0;                                                                                                    \
    }                                                                                                                  \
    (next) = (read) + 1;                                                                                               \
    if ((next) >= (trail)->capacity) {                                                                                 \
        (next) = 0;                                                                                                    \
    }

// Projects the two edges of a ribbon at one of its points.
#define PROJECT_RIBBON_POINT(ctx, point)                                                                               \
    (ctx)->v[2] = *(point);                                                                                            \
    (ctx)->edge[0].vx = (ctx)->v[2].vx + (ctx)->v[0].vx;                                                               \
    (ctx)->edge[0].vy = (ctx)->v[2].vy + (ctx)->v[0].vy;                                                               \
    (ctx)->edge[0].vz = (ctx)->v[2].vz + (ctx)->v[0].vz;                                                               \
    (ctx)->edge[1].vx = (ctx)->v[2].vx + (ctx)->v[1].vx;                                                               \
    (ctx)->edge[1].vy = (ctx)->v[2].vy + (ctx)->v[1].vy;                                                               \
    (ctx)->edge[1].vz = (ctx)->v[2].vz + (ctx)->v[1].vz;                                                               \
    MagicProjectTri(ctx, &(ctx)->edge[0], &(ctx)->edge[1], &(ctx)->edge[0])

void MagicAddWaveSegment(HadesDrawCtx* ctx, s32 step, s32 count);
void MagicAddTubeSegment(HadesDrawCtx* ctx, s32 step, s32 count, s32 sides);
void MagicAddCrestSegment(HadesDrawCtx* ctx, s32 step, s32 count);
void MagicAddRibbonSegment(HadesDrawCtx* ctx, s32 step, s32 count);
void MagicProjectTri(HadesDrawCtx* ctx, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2);
void MagicPushTrailPoint(HadesRingBuf* trail, SVECTOR* point);
void MagicProjectRingVerts(HadesDrawCtx* ctx, s32 count);
void MagicBuildCircleVerts(HadesDrawCtx* ctx, SVECTOR* center, s32 count, s32 radius);
void* MagicDrawDiscModel(HadesDrawCtx* ctx, s32 reach);
void* MagicDrawPillarModel(HadesDrawCtx* ctx, s32 floor);
void MagicUpdateFire(void);
void MagicUpdateChandelierFire(void);
void MagicUpdatePuffs(void);
void MagicUpdatePillarPuffs(void);

// The code copies these colours as words, see COLOR_WORD in hades_data.c.
extern s32 g_MagicSmokeColors[HADES_SMOKE_COLORS];
extern s32 g_MagicHitColors[HIT_COLOR_COUNT];
extern HadesWaveColors g_MagicWaveColors;
extern s32 g_MagicRibbonColor;
extern s32 g_MagicRibbonFarColor;
extern SpriteAnim g_MagicFlowFrames;

void MagicFadeStageOut(void);
void MagicFadeStageIn(void);
void MagicSpawnFires(void);
void MagicSpawnWaves(void);
void MagicSpawnDisc(void);
void MagicSpawnPillars(void);
void MagicSpawnChandelier(void);
void MagicSpawnRibbons(void);
void MagicSpawnLightRing(void);
void MagicSpawnModel(void);
void MagicSpawnBursts(void);
void MagicStartBlast(void);
void MagicStartStageSparks(void);
void MagicStartHits(void);
void MagicQueueImpacts(void);

#endif
