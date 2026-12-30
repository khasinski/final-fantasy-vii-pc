#ifndef RETAIL_MAGIC_TORNADO_H
#define RETAIL_MAGIC_TORNADO_H

#include "effect.h"

#define TRAIL_POINTS 8
#define TRAIL_COUNT 100

// A spark or a ribbon that circles the center of the tornado, with its last positions.
typedef struct {
    s16 startFrame; // EFFECT_DONE while the entry is free
    s16 frame;
    s16 radius;
    s16 height;
    s16 angle;
    s16 head; // where the next position goes
    SVECTOR points[TRAIL_POINTS];
} MagicOrbitLight;

typedef struct {
    s16 startFrame; // of the tasks that draw: 1 would end them after the last spark or ribbon, but nothing sets it
    s16 frame;
    s16 target;
    s16 caster; // not read
    SVECTOR pos;
    u8 pad10[16];
} HOST_SLOT MagicTornadoEffect;

extern MagicTornadoEffect g_BattleEffectSlots[];
MagicOrbitLight g_MagicSparks[TRAIL_COUNT];
MagicOrbitLight g_MagicRibbons[TRAIL_COUNT];
SVECTOR g_MagicCenter;
s32 g_MagicLevel; // 4096 is full brightness
extern BattleSpriteDesc g_MagicSparkSprite;
extern s32 g_MagicRibbonFrame; // counted, but not read
extern ModelRenderDesc g_MagicFunnel;
extern s32 g_MagicFunnelTopModel[];
extern s32 g_MagicFunnelBottomModel[];
SVECTOR g_MagicFunnelRotation;
MagicTornadoEffect* g_MagicSparkTask;
MagicTornadoEffect* g_MagicRibbonTask;
MagicTornadoEffect* g_MagicFunnelTask;

MagicOrbitLight* MagicAddSpark(void);
MagicOrbitLight* MagicAddRibbon(void);

#endif
