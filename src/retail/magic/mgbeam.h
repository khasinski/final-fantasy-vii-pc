#ifndef MAGIC_MGBEAM_H
#define MAGIC_MGBEAM_H

#include "effect.h"
#include "launch.h"

// Streams of bolts (mgbeam) or shots (harrier) from the caster to the target.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place
    s16 size;         // of a puff, never read: a puff has a fixed size
    s16 depth;        // moves a puff towards the camera
    s16 pad18;
    s16 kind; // of a burst
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicBeamEffect;

#define FLIGHT_FRAMES 8

extern MagicBeamEffect g_BattleEffectSlots[];
MATRIX g_MagicHeading; // from the caster to the target

void MagicDrawMuzzle(void);
void MagicDrawPuff(void);
void MagicDrawBolt(void);
void MagicUpdatePath(void);

#endif
