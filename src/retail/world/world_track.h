#ifndef WORLD_TRACK_H
#define WORLD_TRACK_H

#include "world_chunk.h"

typedef struct {
    WorldChunk* chunk;
    WorldTriangle* triangle;
    u8 tried;      // edges, a bit for each
} WorldTrackPoint; // size: 0xC

s32 g_WorldTrackRestart;

WorldTrackPoint g_WorldTrack[40];
WorldTrackPoint* g_WorldTrackCurrent;
WorldChunk* g_WorldTrackChunks[20]; // where the track has been
WorldChunk** g_WorldTrackChunksEnd;
s32 g_WorldTrackRequested;
WorldTrackPoint* g_WorldTrackEnd;
s32 g_WorldTrackState;
s32 g_WorldTrackAroundCrater;
WorldTrackPoint* g_WorldTrackPositions[3];
s32 g_WorldTrackMoves[3];
VECTOR g_WorldTrackTargets[3];
s32 g_WorldTrackDirections[3];
s32 g_WorldTrackDistances[3];
s32 g_WorldTrackEvent;
s32 g_WorldTrackBorder; // the track waits for a chunk behind this border
s16 g_WorldTrackNextX;
s16 g_WorldTrackNextZ;
SVECTOR g_WorldTrackNextPosition;
extern WorldTriangle* g_WorldTrackLastTriangle; // cleared when it is drawn

void WorldTrackInit(void);
void WorldTrackEnterChunk(WorldChunk* chunk);
void WorldTrackFind(WorldChunk* chunk, WorldTriangle* triangle);
void WorldTrackStart(s32 event);
void WorldTrackRun(void);
void WorldTrackSetEvent(s32 event);
s32 WorldTrackGetState(void);
s32 WorldTrackIsMoving(void);

#endif
