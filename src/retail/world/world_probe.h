// Places near the player where somebody could stand
#ifndef WORLD_PROBE_H
#define WORLD_PROBE_H

#include "world_chunk.h"

#define NUM_DIRECTIONS 8
#define NUM_PLACES 5 // the place itself and its four neighbours

enum { PROBE_WAITING = 1, PROBE_FREE, PROBE_BLOCKED, PROBE_SKIPPED };

typedef struct {
    /* 0x00 */ VECTOR position;
    /* 0x10 */ SVECTOR inChunk;
    /* 0x18 */ WorldChunk* chunk;
    /* 0x1C */ WorldTriangle* triangle;
    /* 0x20 */ s16 chunkX;
    /* 0x22 */ s16 chunkZ;
    /* 0x24 */ s16 state;
    /* 0x26 */ s16 turn; // from the way the player wants to go
    /* 0x28 */ s16 height;
    /* 0x2A */ s16 ground;
    /* 0x2C */ s32 unused;
} WorldProbe; // size: 0x30

#define IS_ALL_FREE(probe)                                                                                             \
    ((probe)[0].state == PROBE_FREE && (probe)[1].state == PROBE_FREE && (probe)[2].state == PROBE_FREE &&             \
     (probe)[3].state == PROBE_FREE && (probe)[4].state == PROBE_FREE)

WorldProbe* WorldProbeChunk(WorldChunk* chunk, WorldProbe (*probes)[NUM_PLACES], s16 chunkX, s16 chunkZ);

#endif
