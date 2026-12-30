#ifndef CONDOR_MUSIC_H
#define CONDOR_MUSIC_H

#include "align.h"

// The pieces of music in the file of sounds, which starts with their offsets.
enum CondorMusic {
    CONDOR_MUSIC_BATTLE = 0,
    CONDOR_MUSIC_VICTORY = 1,
    CONDOR_MUSIC_LAST_DEFEAT = 2, // in stage 6
    CONDOR_MUSIC_PLACING = 3,
    CONDOR_MUSIC_DEFEAT = 4
};

// Where each piece starts.
#define CONDOR_MUSIC_OFFSETS ((u32*)CONDOR_SOUNDS)

#endif
