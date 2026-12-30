#ifndef MAGIC_SLDFANG_RIBBONS_H
#define MAGIC_SLDFANG_RIBBONS_H

#include "point_trail.h"
#include "attack_target.h"

#define TRAILS 6
#define TRAIL_HEIGHT -380 // the trails run level, whatever the height of the head
#define SHORT_TRAIL_LENGTH 16

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 padE;
    s16 radius;
    s16 reach; // how far behind its trail the ribbon lies; negative: in front of it
    s16 trail;
    s16 pad16[5];
} HOST_SLOT MagicRibbonEffect;

// How a set of three ribbons looks and turns.
typedef struct {
    CVECTOR far;
    CVECTOR color;
    s32 spin;  // in one frame
    s32 twist; // from one point of the trail to the next
} MagicRibbonLook;

extern MagicRibbonEffect g_BattleEffectSlots[];
MagicTrail g_MagicTrails[TRAILS];
SVECTOR g_MagicTrailPoints[TRAILS][TRAIL_LENGTH];
MagicRibbonLook g_MagicRibbonLooks[2];

void MagicDrawRibbon(void);
void MagicDrawShortRibbon(void);
void MagicAddHitSparks(void);
void MagicAddBigHitSparks(void);
void MagicClearTrails(void);

#endif
