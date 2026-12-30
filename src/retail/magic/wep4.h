#ifndef RETAIL_MAGIC_WEP4_H
#define RETAIL_MAGIC_WEP4_H

#include "effect.h"
#include "attack_target.h"

#define ROCK_KINDS 3
#define SPRAY_COUNT 4 // three are used
#define SPRAY_SIZE 100
#define PILLAR_FRAMES 26
#define WHITE_PILLAR_FRAMES 30

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a rock, vx and vz: angles, pad: change of vy. Of a geyser, vx: angle, vy: its change.
                      // Of a thrown target, pad: its height
    s16 size;         // of a thrown target: turn about X
    s16 speed;        // of a rock: turn about X. Of a thrown target: turn about Z. Of a green pillar: along X
    s16 kind;         // of a rock: the model, of a pillar: when it narrows, of a geyser: height, of a target: fall
    s16 change;       // of a rock: turn about Z, else how fast the size, the height or the fall changes
    s16 index;        // of a spray, a thrown target: which one, of a rock: last frame, of a geyser: frames to wait
    s16 fadeFrame;    // of a rock
} HOST_SLOT MagicEruptionEffect;

extern MagicEruptionEffect g_BattleEffectSlots[];
SVECTOR g_MagicTargetPos;
SVECTOR g_MagicCasterPos;
s32 g_MagicTargets[NUM_BATTLE_ACTOR]; // a list, not a mask
s32 g_MagicTargetCount;
extern s32* g_MagicRockModels[ROCK_KINDS];
extern s32 g_MagicRockSizes[ROCK_KINDS];  // of the models
extern s32 g_MagicRockScales[ROCK_KINDS]; // as they should look

void MagicThrowTarget(void);
void MagicDrawRock(void);
void MagicDrawGeyser(void);
void MagicDrawGreenPillar(void);
void MagicDrawBluePillar(void);
void MagicDrawWhitePillar(void);
void MagicSprayLeft(void);
void MagicSprayRight(void);
void MagicSprayGround(void);

#endif
