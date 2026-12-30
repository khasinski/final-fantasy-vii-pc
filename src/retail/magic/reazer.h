#ifndef RETAIL_MAGIC_REAZER_H
#define RETAIL_MAGIC_REAZER_H

// Twelve bolts of light that fly like the missiles of Matra Magic, but all at one target.
#define MISSILE_COUNT 12
#define MISSILE_TRAIL 24
#define MISSILE_UNUSED 8
#define TUBE_SHORT // MagicTubeWork has no pad70
#include "matra.h"

s32 g_MagicTarget;

void MagicUpdateBolt(void);

#endif
