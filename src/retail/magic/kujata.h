#ifndef RETAIL_MAGIC_KUJATA_H
#define RETAIL_MAGIC_KUJATA_H

#include "effect.h"
#include "summon_camera.h"
#include "view.h"
#include "ground_wave.h"

typedef struct {
    SVECTOR rot;
    MATRIX view;
    MATRIX rotMat;
} KujataGlintWork;

typedef struct {
    SVECTOR rot;
    VECTOR scale;
    MATRIX view;
    MATRIX rotMat;
} KujataCrystalWork;

// MagicUpdateAttack advances the timeline. Child slots keep their own frame counters and may outlive a phase.
// Lightning breaks up into shards, which first gather near the crystal, then turn into its faces.
#define KUJATA_STRIKE_FRAMES 10
#define KUJATA_SWAY_FRAMES 35
#define KUJATA_GATHER_FRAMES 15
#define KUJATA_ASSEMBLE_FRAMES 15
#define KUJATA_ICE_FRAMES 20
#define KUJATA_SHATTER_FRAMES 20
#define KUJATA_PILLAR_FRAMES 30

#define KUJATA_SUMMON_Z -5000 // where the summon appears: on the side of the caster, the targets are at 0
#define KUJATA_WAVE_RINGS 32
#define KUJATA_WAVE_SECTORS 16
#define KUJATA_WAVE_RING_WIDTH 384

// The ground as rings around the summon.
typedef struct {
    SVECTOR verts[KUJATA_WAVE_RINGS + 1][KUJATA_WAVE_SECTORS];
    MagicTileFT4 quads[KUJATA_WAVE_RINGS][KUJATA_WAVE_SECTORS];
} KujataWaveGrid;

typedef struct {
    SVECTOR center;
    VECTOR offset;
} KujataFloatWork;

typedef struct {
    s16 state;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot; // the flames keep their direction here
    s16 scale;   // of a flame: how high it jumps
    s16 speed;
    s16 pad18[4];
} HOST_SLOT KujataEffect;

// The change of the far colour of the stage keeps this in its slot.
typedef struct {
    s16 state;
    s16 frame;
    CVECTOR startColor;
    CVECTOR endColor;
    s16 t;
    s16 step;
    s16 pad10[8];
} HOST_SLOT KujataColorLerpEffect;

typedef struct {
    s16 active;
    s16 frame;
    SVECTOR pos;
} KujataSmoke;

typedef struct {
    MATRIX mat;
    s32 flag;
    SpriteRenderDesc sprite;
} KujataSmokeWork;

typedef struct {
    SVECTOR dir;
    VECTOR toCenter;
} KujataFlameWork;

// Every flame emits one puff per frame. The ring holds one full lifetime of all ten trails.
#define KUJATA_FLAMES 10
#define KUJATA_SMOKE_FRAMES 16
#define KUJATA_SMOKE_COUNT (KUJATA_FLAMES * KUJATA_SMOKE_FRAMES)

// The texture of the lightning on a shard: three corners.
typedef struct {
    u16 uv0;
    u16 uv1;
    u16 uv2;
} KujataShardUv;

// The corners of a sprite in the texture.
typedef struct {
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
} KujataQuadUv;

#define KUJATA_BOLTS 10
#define KUJATA_BOLT_SEGMENTS 14
#define KUJATA_NODES (KUJATA_BOLTS * (1 + KUJATA_BOLT_SEGMENTS)) // each bolt has its own root
#define KUJATA_SHARDS 280                                        // faces of the crystal

// The bolts of lightning are trees: a node swings around x, z.
typedef struct {
    u8 parent;  // 0: this is a root, or the node behind the first one
    u8 frame;   // of the texture; 0x10: nothing follows this node
    u8 sway;    // of a root: its place in g_MagicLightningSways
    u8 sparkle; // the node throws sparks; counts the frames
    s16 radius;
    s16 width;
    s16 angle;
    s16 angle2;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} KujataLightningNode;

// The random swing of a root. All are angles: the sine of a speed is added to its value, the sines of radius and width
// give those of the node.
typedef struct {
    s16 angleSpeed;
    s16 angleSpeed2;
    s16 radius;
    s16 radiusSpeed;
    s16 width;
    s16 widthSpeed;
} KujataLightningSway;

// In the scratchpad.
typedef struct {
    SVECTOR v[4];
    VectorTurnWork turn;
    s32 otz;
    s32 p;
    s32 flag;
} KujataQuadWork;

extern KujataEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSparkDesc;
SpriteAnim g_MagicSparkFrames;
extern ModelRenderDesc g_MagicFlashModel;
extern MATRIX g_MagicFlashMat;
extern ModelRenderDesc g_MagicIceBurstModel;
extern MATRIX g_MagicCrystalBase;
extern KujataGlintWork* g_MagicGlintWork;
extern ModelRenderDesc g_MagicCrystalModel;
extern s32 g_MagicCrystalData[]; // the model of the crystal
extern KujataCrystalWork* g_MagicGatherWork;
extern KujataCrystalWork* g_MagicCrystalWork;
extern FaceWork* g_MagicNormalWork;
extern SpriteRenderDesc g_MagicGatheringGlint;
extern SpriteRenderDesc g_MagicShardGlint;
extern ModelRenderDesc g_MagicFireFlashModel;
KujataWaveGrid* g_MagicWaveGrid;
extern s32 g_MagicWaveQuadPage;
extern CVECTOR g_MagicWaveColor;
extern ProjectWork* g_MagicWaveWork;
extern KujataFloatWork* g_MagicFloatWork;
extern CVECTOR g_MagicStageColors[3];
extern SVECTOR g_MagicBodyStart;
extern RotTransWork* g_MagicBodyStartWork;
extern ModelRenderDesc g_MagicSummonShadowModel;
extern MATRIX g_MagicSummonShadowMat;
extern MATRIX* g_MagicSummonShadowWork;
s32 g_MagicLightningAngle;
KujataLightningNode g_MagicLightningNodes[KUJATA_NODES];
extern s32 g_MagicLightningNodeCount;
KujataLightningSway g_MagicLightningSways[10];
extern s32 g_MagicLightningSwayCount;
extern KujataQuadUv g_MagicLightningUv[];
extern KujataQuadWork* g_MagicLightningQuad;
extern VectorTurnWork* g_MagicLightningTurn;
SVECTOR* g_MagicShardBurst;     // where the pieces fly when the crystal bursts, and glints come back from
SVECTOR* g_MagicShardPlaces;    // from where they come to the crystal
SVECTOR* g_MagicShardOrigins;   // where they are in the lightning
KujataShardUv* g_MagicShardUvs; // of the lightning
extern u16 g_MagicShardUvBase[][3];
DVECTOR g_MagicShardSpans[4]; // written, never read
extern ScaleWork* g_MagicIceRayWork;
extern ModelRenderDesc g_MagicIceRayModel;
extern ScaleWork* g_MagicRayWork;
extern ModelRenderDesc g_MagicRayModel;
s32 g_MagicDomeScale; // the rays stand on its rim
extern ModelRenderDesc g_MagicWhirlModel;
extern ScaleWork* g_MagicWhirlWork;
extern ModelRenderDesc g_MagicPillarModel;
extern ScaleWork* g_MagicPillarWork;
extern s32 g_MagicSmokeNext;
KujataSmoke g_MagicSmoke[KUJATA_SMOKE_COUNT];
extern KujataSmokeWork* g_MagicSmokeWork;
SpriteAnim* g_MagicSmokeFrames[KUJATA_SMOKE_FRAMES];
extern SpriteRenderDesc g_MagicFlame;
extern KujataFlameWork* g_MagicFlameWork;
extern ModelRenderDesc g_MagicDomeModel;
extern ModelRenderDesc g_MagicDomeRingModel;
extern MATRIX g_MagicDomeMatA;
extern MATRIX g_MagicDomeMatB;
extern MATRIX g_MagicDomeRingMat;
extern ScaleWork* g_MagicDomeWork;
extern u32 g_MagicTimData[]; // reused as scratch storage for shard/wave buffers after VRAM upload
s32 g_MagicTargetMask;
extern s16 g_MagicCamScriptA[];
extern s16 g_MagicCamScriptB[];

void MagicUpdateColorLerp(void);
void MagicStartColorLerp(CVECTOR* target, s32 frames);
void MagicUpdateRamp(void);
void MagicDrawSummonShadow(void);
void MagicSpawnLightning(void);
void MagicGatherCrystal(void);
void MagicDrawFlash(void);
void MagicSpawnFlashes(void);
void MagicCalcShardBurst(void);
void MagicDrawCrystal(void);
void MagicSpawnIceRays(void);
void MagicDrawIceBurst(void);
void MagicGatherGlints(void);
void MagicDrawWhirl(void);
void MagicSpawnPillars(void);
void MagicSpawnFireFlashes(void);
void MagicResetSmoke(void);
void MagicDrawSmoke(void);
void MagicSpawnFlames(void);
void MagicDrawDome(void);
void MagicDrawRay(void);
void MagicSpawnRays(void);
void MagicUpdateWave(void);
void MagicStartFloatOnWave(s16 unitSlot);
void MagicDrawIceRay(void);
void MagicMoveLightningNodes(void);
void MagicDrawLightningNodes(void);
void MagicGrowLightning(void);
void MagicStartGatheringShards(void);
void MagicUpdatePillar(void);
void MagicUpdateFlame(void);
KujataSmoke* MagicSpawnSmoke(SVECTOR* pos);
void MagicDrawFireFlash(void);
void MagicUpdateAttack(void);
void* MagicAddGatheringShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* from, SVECTOR* to,
                              KujataShardUv* uv, s16 t, s16 fade, MATRIX* view, MATRIX* local);
void* MagicAddBurstingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* velocity,
                             KujataShardUv* uv, s16 t, s16 fade, MATRIX* view, MATRIX* local);
void* MagicAddGlintingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* velocity, s16 t,
                             s16 fade, MATRIX* view, MATRIX* local);
void* MagicAddGatheringGlints(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* to, s16 t,
                              MATRIX* view, MATRIX* local, SpriteRenderDesc* sprite);

#endif
