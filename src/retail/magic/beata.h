#ifndef MAGIC_BEATA_H
#define MAGIC_BEATA_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 size;
    s16 sparkCount; // the sparks already set off
    s16 pad14[6];
} HOST_SLOT MagicBetaEffect;

// The current near a point, which carries the sparks along
typedef struct {
    SVECTOR pos;
    SVECTOR speed;
} MagicFlow;

extern MagicBetaEffect g_BattleEffectSlots[];
s32 g_MagicTargets;
SVECTOR g_MagicCenter;

#define FLOW_COUNT 16
extern MagicFlow g_MagicFlows[FLOW_COUNT];

void MagicDrawFunnel(void);
void MagicDrawCap(void);
void MagicUpdateSparks(void);
void MagicInitSparks(void);

#endif
