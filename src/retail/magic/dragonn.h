#ifndef RETAIL_MAGIC_DRAGONN_H
#define RETAIL_MAGIC_DRAGONN_H

#include "effect.h"

#define RING_COUNT 8
#define CLOSING_RINGS 4 // the others open

// In dragonn_data.c
extern SpriteRenderDesc g_MagicCircle;
extern s32* g_MagicClosingRings[CLOSING_RINGS];
extern s32* g_MagicOpeningRings[RING_COUNT - CLOSING_RINGS];
extern s16 g_MagicRingFrames[RING_COUNT];

#endif
