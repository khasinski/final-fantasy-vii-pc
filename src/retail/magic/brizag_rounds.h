// The rounds of spikes of brizag and brizag2
#ifndef MAGIC_BRIZAG_ROUNDS_H
#define MAGIC_BRIZAG_ROUNDS_H

#include "effect.h"

#define SPIKE_ROUNDS 6
#define SPIKES_PER_ROUND 6

extern s16 g_MagicSpikePitches[SPIKES_PER_ROUND];
extern s16 g_MagicSpikeYaws[SPIKES_PER_ROUND];
extern s16 g_MagicRoundFrames[SPIKE_ROUNDS];
extern s16 g_MagicRoundLengths[SPIKE_ROUNDS];
extern s16 g_MagicRoundPitches[SPIKE_ROUNDS];
extern s16 g_MagicRoundYaws[SPIKE_ROUNDS];

#endif
