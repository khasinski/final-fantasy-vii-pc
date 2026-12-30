#ifndef MAGIC_CBREATH_H
#define MAGIC_CBREATH_H

#include "effect.h"

#define MOTE_COUNT 200

typedef struct {
    s16 used;
    s16 radius;
    s16 angle;
    s16 frame;
} MagicMote;

MagicMote g_MagicMotes[MOTE_COUNT];

#endif
