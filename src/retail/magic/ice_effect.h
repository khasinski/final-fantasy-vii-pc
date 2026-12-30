#ifndef RETAIL_MAGIC_ICE_EFFECT_H
#define RETAIL_MAGIC_ICE_EFFECT_H

#include <common.h>
#include <libgte.h>

// One layout for the tasks of brizag and brizag2, except the plumes and the arcs.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angles[2];
    s16 scale;    // of a task that starts others: the size of the whole, from which it scales them
    s16 growth;   // of the scale, each frame
    s16 offset;   // from a spike to its target; of the rock that falls: its height over pos, negative
    s16 speed;    // at which a spike comes closer or the rock falls
    s16 duration; // of a spike; of the spike spawner in brizag: not 0 when the ice bursts instead of rising
    s16 step;     // round of spikes; of the dust or the rising plumes: its first puff
    s16 pad1C[2];
} HOST_SLOT MagicIceEffect;

#define STAGE_FADE_FRAMES 10 // in which the stage gets dark, in brizag2 also light again

#endif
