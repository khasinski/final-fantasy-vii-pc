#ifndef RETAIL_MAGIC_SPARK_BEAM_H
#define RETAIL_MAGIC_SPARK_BEAM_H

#include "effect.h"

#define SPARK_COUNT 200
#define SPARK_SPAWN_FRAMES 25 // four new sparks in every frame before it, from the second on
#define SPARK_FRAMES 25
#define SPARK_FADE_FRAMES 8
#define FLIGHT_FRAMES 20 // to the target

// A beam to the target and the sparks or grains that whirl around it.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is; of the beam: its rotation
    s16 angle;        // of the sparks: the way they fly; of the mist: its drift
    s16 look;         // of a puff: its animation; of the mist: its brightness; of the large bubble of awa: its phase
    s16 length;       // of the mist: its scale
    s16 growth;       // how much wider it has become, in 1/256
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicBeamEffect;

// Its place follows from these and the slot of the task that moves the sparks, not of the beam.
typedef struct {
    s16 active;
    s16 radius; // at the target; it widens on the way
    s16 angle;
    s16 frame;
} MagicSpark;

extern MagicBeamEffect g_BattleEffectSlots[];
MagicSpark g_MagicSparks[SPARK_COUNT];

MagicSpark* MagicAddSpark(void);
void MagicDrawSparks(MagicBeamEffect* effect);
void MagicUpdateSparks(void);
void MagicDrawBeam(void);

#endif
