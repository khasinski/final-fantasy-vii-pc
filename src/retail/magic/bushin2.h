#ifndef RETAIL_MAGIC_BUSHIN2_H
#define RETAIL_MAGIC_BUSHIN2_H

#include "effect.h"
#include "view.h"

// One layout for the tasks of the attack.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR vel;  // or a rotation, or a step of the walk
    s16 duration; // or an angle, or how slowly a ring grows
    s16 pad16;
    s16 scale;
    s16 fade; // or how far a ring has grown, see MagicDrawBushinRingA
    s16 target;
    s16 pad1E;
} HOST_SLOT Bushin2Effect;

extern Bushin2Effect g_BattleEffectSlots[];

#define TARGET_DISTANCE 1500 // of the caster, from the edge of the target
#define DROP_COUNT 200

// The "drops" of drop_pool.c are streaks of light here. They have slots of their own.
typedef struct {
    s16 startFrame; // 1 while in use, EFFECT_DONE at its end
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle;
    s16 pad16;
    s16 length;
    s16 pad1A[3];
} MagicDrop;

extern ModelRenderDesc g_MagicRingModelA;
extern ModelRenderDesc g_MagicRingModelB;
extern ModelRenderDesc g_MagicBeamModel;
extern VECTOR g_MagicBeamScale;
extern SVECTOR g_MagicRayRotA;
extern VECTOR g_MagicRayScaleA;
extern ModelRenderDesc g_MagicRayModelA;
extern SVECTOR g_MagicRayRotB;
extern VECTOR g_MagicRayScaleB;
extern ModelRenderDesc g_MagicRayModelB;
extern ModelRenderDesc g_MagicHitModel;
extern SpriteRenderDesc g_MagicDustDesc;
s32 g_MagicDustFrameCount;
extern SVECTOR g_MagicPillarRot;
VECTOR g_MagicPillarScale;
extern s32 g_MagicPillarLevel;
extern SVECTOR g_MagicWaveRotA;
extern VECTOR g_MagicWaveScaleA;
extern ModelRenderDesc g_MagicWaveModelA;
extern SVECTOR g_MagicWaveRotB;
extern VECTOR g_MagicWaveScaleB;
extern ModelRenderDesc g_MagicWaveModelB;
MagicDrop g_MagicDrops[DROP_COUNT];
s16 g_MagicDropIndex;
extern s16 g_MagicDone;
s16 g_MagicCaster;

#define ROUND_COUNT 15
#define LAST_ROUND (ROUND_COUNT - 1)
#define TABLE_SIZE 16
#define ROLL_UPRIGHT (-1) // no roll: the ring stands and faces the caster

// For each round
extern s16 g_MagicRoundFrames[TABLE_SIZE];
s16 g_MagicHitFrames[TABLE_SIZE];
extern s16 g_MagicRingScales[TABLE_SIZE];
extern s16 g_MagicRingRolls[TABLE_SIZE];
extern s16 g_MagicHitScales[TABLE_SIZE];
extern s16 g_MagicHitDurations[TABLE_SIZE];
extern s16 g_MagicBeamCounts[TABLE_SIZE]; // half of them, but all for the last round
extern s16 g_MagicWaveScales[TABLE_SIZE];
extern MagicRgb16 g_MagicStageColors[ROUND_COUNT];

void MagicDrawVortex(s16 level);
void MagicSpawnBushinDust(SVECTOR* pos, s16 speed, s16 velY, s16 count);
void MagicDrawBushinRingA(void);
void MagicDrawBushinRingB(void);
void MagicDrawBushinBeam(void);
void MagicDrawBushinRayA(void);
void MagicDrawBushinRayB(void);
void MagicDrawDrop(void);
void MagicDrawTunnel(void);
void MagicDrawOrb(void);
void MagicDrawBushinHit(void);
void MagicSpawnHitSprites(void);
void MagicDrawBushinPillar(void);
void MagicDrawBushinWaveA(void);
void MagicDrawBushinWaveB(void);
void MagicDrawBurst(void);
void MagicDrawFlash(void);
void MagicUpdateBushin(void);
void MagicUpdateDrops(void);
void MagicInitDrops(void);
s16 MagicAddDrop(void);

#endif
