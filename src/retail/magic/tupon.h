#ifndef RETAIL_MAGIC_TUPON_H
#define RETAIL_MAGIC_TUPON_H

#include "effect.h"
#include "view.h"
#include "ground_wave.h"
#include "work_types.h"

// The summon Typoon with its attack Disintegrate. It turns the battlefield upside down: whatever comes loose drops away
// from the ground, towards this height.
#define SKY_HEIGHT -20000
#define SUMMON_DISTANCE 7000 // from the summon to the centre of its targets

// The column of spirals and rings of wind where the summon appears: it grows, then all its pieces spread out and fade
// together.
#define COLUMN_FRAMES 90
#define COLUMN_FADE_FRAMES 10
#define COLUMN_GROW_FRAMES 60

#define PARTICLE_COUNT 300

// Entry of the effect's own list of particles: TuponEffect without the last four bytes.
typedef struct {
    s16 startFrame; // of a piece of the ground: index of its model; EFFECT_DONE = free
    s16 frame;      // of a piece of the ground: how often it has hit the sky
    SVECTOR pos;
    SVECTOR velocity;
    u8 rotX; // in 1/256 of a turn
    u8 rotY;
    u8 rotZ;
    u8 pad17;
    s16 scale;
    u16 uvOffset; // place in the ground texture
} MagicParticle;

// The slot of the tasks that need more than the two common fields, but for the white fade.
typedef struct {
    s16 startFrame; // index of a model or a unit; for the spirals and the rings the frame of the spawner, so that they
                    // all end together
    s16 frame;      // for a falling target: how often it has hit the sky
    SVECTOR pos;
    SVECTOR velocity; // for a cloud its whole way, for a ring its rotation, for the flares the place of the second one
    u8 rotX;
    u8 rotY;
    u8 rotZ;
    u8 pad17;
    s16 scale;
    u16 uvOffset;
    s16 pad1C[2];
} HOST_SLOT TuponEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    s32 level;
    s32 pad08;
    s32 step;
    s32 pad10[4];
} HOST_SLOT TuponFadeEffect;

// Bends a progress of 0..0x1000 with `count` quarter sines: it starts fast and ends slowly.
static inline s32 TuponEaseOut(s32 t, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        t = rsin(t / 4);
    }
    return t;
}

// The same curve mirrored: it starts slowly and ends fast.
static inline s32 TuponEaseIn(s32 t, s32 count) {
    s32 i;

    t = 0x1000 - t;
    for (i = 0; i < count; i++) {
        t = rsin(t / 4);
    }
    t = 0x1000 - t;
    return t;
}

typedef void (*MagicParticleTask)(MagicParticle*);

MagicParticle g_MagicParticles[PARTICLE_COUNT];
MagicParticleTask g_MagicParticleTasks[PARTICLE_COUNT];
extern TuponFadeEffect* g_MagicFadeSlot;
extern TILE g_MagicFadeTiles[2];
extern s32 g_MagicFadeFlip;
extern ModelRenderDesc g_MagicFlareModel;
extern SVECTOR g_MagicOriginPos;
extern ModelRenderDesc g_MagicDebrisModel;
extern s32* g_MagicDebrisModels[];
extern ModelWork* g_MagicDebrisWork;
extern MATRIX g_MagicSkyDiscMat;
extern MATRIX* g_MagicSkyDiscWork;
extern ModelRenderDesc g_MagicSkyDiscModel;
extern CVECTOR g_MagicFarColors[];
extern ModelRenderDesc g_MagicSpiralModel;
extern ModelWork* g_MagicSpiralWork;
extern ModelRenderDesc g_MagicWhirlModel;
extern ScaleWork* g_MagicWhirlWork;
extern SpriteAnim* g_MagicCloudFrames[16];
extern SpriteRenderDesc g_MagicCloudSprite;
extern SVECTOR* g_MagicCloudPos;
extern SpriteRenderDesc g_MagicSmokeDescA;
extern SpriteRenderDesc g_MagicSmokeDescB;
extern SpriteAnim g_MagicSmokeAnim;

extern u32 g_MagicTextures[]; // later the buffer for the second file

MagicParticle* MagicAddParticle(MagicParticleTask task);
void MagicClearParticles(void);
void MagicUpdateParticles(void);
void MagicStartWhiteFade(s32 frames);
void MagicFadeOutWhite(s32 frames);
void MagicCycleFarColor(void);
void MagicSpawnTuponSpirals(void);
void MagicSpawnTuponWhirl(void);
void MagicDrawTwinFlare(void);
void MagicSpawnClouds(void);
void MagicUpdateTuponTube(void);
void MagicSpawnDebrisRocks(void);
void MagicDrawSkyDisc(void);
void MagicFlipWorld(void);
void MagicDrawHoles(void);
void MagicSpawnFallingGround(void);
void MagicDropTarget(s32 target, s32 caster);
void MagicShowSummon(void);
void MagicBlackenSky(void);
void MagicDrawDebrisModel(MATRIX* mat, s32 index, u16 uvOffset);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicBoneDesc;

// Scene state and timing
extern s32 g_MagicBoneOtFlip;
extern OT_TYPE g_MagicBoneOts[2][0x1000];
extern s32 g_MagicPassAnimPos;
extern u8 g_MagicPassAnim[];
extern s32 g_MagicSkyFlip;

// Positions and transforms
extern MATRIX* g_MagicBoneWork;
extern SVECTOR g_MagicPassAngles;
extern SVECTOR g_MagicPassStart;
extern SVECTOR g_MagicPassMiddle;
extern SVECTOR g_MagicPassEnd;
extern CVECTOR g_MagicSkyColor;

// Drawing buffers and scratchpad pointers
TILE g_MagicSkyTiles[2];

#endif
