#ifndef RETAIL_MAGIC_CLIMB_H
#define RETAIL_MAGIC_CLIMB_H

#include "effect.h"
#include "geometry.h"
#include "attack_target.h"

typedef struct {
    s16 startFrame; // of the update of the trail: the number of edges, of a strip: its own, never read
    s16 frame;      // of a strip: its age in edges
    SVECTOR pos;
    MagicBladeEdge* edges;
    s16 pad10;
    s16 depthBias;
    s16 pad14[6];
} HOST_SLOT MagicClimbEffect;

// Scratchpad work area
typedef struct {
    MagicBladeEdge last;
    MagicBladeEdge edge;
    SVECTOR extra;
    VECTOR hilt;
    VECTOR tip;
    MATRIX matrix;
    s32 flag;
} MagicTrailWork;

extern MagicClimbEffect g_BattleEffectSlots[];
s32 g_MagicTargets;
extern MagicTrailWork* g_MagicTrailWork;
extern VectorWork* g_MagicFlashWork;
SpriteAnim g_MagicFlashFrames;

void MagicDrawTrail(void);
void MagicUpdateTrail(void);
void MagicUpdateAttack(void);

#endif
