#ifndef MAGIC_TBREATH_H
#define MAGIC_TBREATH_H

#include "effect.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR angles; // of a bolt
    s16 roll;       // of a shard
    s16 kind;       // which picture, model or animation
    s32 pad18[2];
} HOST_SLOT MagicBreathEffect;

#define BURST_FRAMES 28
#define BALL_FRAMES 30
#define BLAST_FRAMES 20
#define UPDATE_FRAMES 70

extern MagicBreathEffect g_BattleEffectSlots[];
extern MagicBreathEffect g_BattleDetachedSlots[];
extern s16 g_MagicSparkPictures[BURST_FRAMES];
extern s32 g_MagicBlastUpperRing[];

void MagicDrawSpark(void);
void MagicDrawBall(void);
void MagicDrawBolt(void);

// Models, sprites and animation frames
ModelRenderDesc g_MagicBurst;
extern s32 g_MagicBurstDomeModel[];
extern s32 g_MagicBurstRingModel[];
extern SpriteRenderDesc g_MagicBurstGlow;
extern SpriteRenderDesc g_MagicSpark;
extern SpriteAnim* g_MagicSparkAnims[2];
extern ModelRenderDesc g_MagicBall;
extern s32* g_MagicBallModels[8];
extern SpriteRenderDesc g_MagicBallGlow;

// Scene state and timing
s32 g_MagicBurstLevel;
extern s32 g_MagicBallShade[];
extern s16 g_MagicBoltDirections[12];
extern s16 g_MagicBallLevel;

// Positions and transforms
VECTOR g_MagicBurstScale;
VECTOR g_MagicBallScale;

#endif
