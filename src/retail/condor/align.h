#ifndef CONDOR_ALIGN_H
#define CONDOR_ALIGN_H

#include "condor.h"

// The files give offsets that are not always at a word.
static inline u32 CondorAlign(u32 offset) {
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    return offset;
}

#endif
