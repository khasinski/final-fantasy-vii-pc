#ifndef WORLD_TERRAIN_H
#define WORLD_TERRAIN_H

#include "world_private.h"

#define NUM_BRIDGES 3

extern s32 g_WorldChocoboTerrains[5]; // for each kind
s16 g_WorldViewPitch;

s32 g_WorldBridgeTime;
s32 g_WorldBridgePushX; // moves the player along with the bridge
s32 g_WorldBridgePushZ;
extern WorldBridge g_WorldBridges[NUM_BRIDGES];
s16 g_WorldSnowFlag; // the next to leave
s16 g_WorldSnowTurn; // of the camera in each frame of a gust
s16 g_WorldSnowTimer;
s16 g_WorldSnowGustTime; // at the end of the timer
s16 g_WorldSnowPeriod;   // only written
s16 g_WorldSnowDirection;

// world_terrain_draw.s
void WorldTransformVertices(SVECTOR* vertices, s32 distance);
void WorldProjectVertices(void);
void WorldDrawTriangles(WorldTriangle* triangles, WorldTriangle* end, SVECTOR* normals, POLY_GT3* prims);
s32 WorldTriangleContains(WorldTriangle* triangle, SVECTOR* position, s32* height);

// world_terrain.c
s32 WorldGetCameraView(void);
s32 WorldGetRealCamRot(void);
void WorldSetDesiredCamRot(s32 angle);
void WorldSetCamRot(s32 angle);
void WorldSetControlMode(s32 mode);
s32 WorldGetControlMode(void);
s32 WorldGetCameraRoll(void);
void WorldSetCameraRoll(s32 roll);
s32 WorldGetMapId(void);
void WorldCalcViewMatrix(s16 angle);
void WorldSetTranslationVectorInViewSpace(SVECTOR* point);
void WorldApplyViewMatrix(void);
s16 WorldGetViewPitch(void);
void WorldSetCamView(s32 view);

// world_bridge.c
void WorldSnowReset(s16 flag);
s32 WorldSnowUpdate(s32 isMoving, s32 leavesFlags);
s16 WorldSnowGetNextFlag(void);
void WorldBridgesRestore(u32 state);
s32 WorldBridgesSave(void);
void WorldBridgeSwing(s16 chunkX, s16 chunkZ);
void WorldBridgePush(s32* x, s32* z);
void WorldBridgesUpdate(void);

#endif
