// How the spikes of brizag and brizag2 stand and when each round of them comes, included in their data.
s16 g_MagicSpikePitches[SPIKES_PER_ROUND] = {0, 0x800, 0xC00, 0x400, 0x400, 0x400};
s16 g_MagicSpikeYaws[SPIKES_PER_ROUND] = {0, 0, 0, 0, 0x400, 0xC00};
s16 g_MagicRoundFrames[SPIKE_ROUNDS] = {1, 2, 3, 7, 9, 10};
s16 g_MagicRoundLengths[SPIKE_ROUNDS] = {4, 5, 6, 4, 5, 6};
s16 g_MagicRoundPitches[SPIKE_ROUNDS] = {0, 0x180, -0x180, 0, 0x200, 0x200};
s16 g_MagicRoundYaws[SPIKE_ROUNDS] = {0x100, -0x100, 0x200, 0, -0x200, 0x200};
