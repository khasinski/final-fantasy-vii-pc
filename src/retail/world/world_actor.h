#ifndef WORLD_ACTOR_H
#define WORLD_ACTOR_H

#include "world_chunk.h"

#define NUM_ACTORS 16

WorldActor g_WorldActorPool[NUM_ACTORS];
WorldActor* g_WorldFreeActors;
WorldActor g_WorldPropellers; // of the Highwind
s32 g_WorldHeightFrames;
s32 g_WorldFloatDepth; // of a chocobo in the water, 0 or less

extern u8 g_WorldModelShapes[NUM_COLLIDING_MODELS][8]; // a bit for each part of the ground a model stands on

// world_actor.c
u8* WorldReserveMapBuffer(s16 slot);
void WorldPlayerStepForward(s32 distance);
void WorldSetProgress(s32 progress);
void WorldGetGroundNormal(VECTOR* normal);
void WorldInitAllEntityStructs(WorldSavedActor* saved);
WorldActor* WorldInsertInEntityStructList(void);
void WorldActorsResetKawai(void);
void WorldUnlinkEntityFromAll(WorldActor* actor);
s32 WorldHasMembers(void);
void WorldLinkPcToActiveEntity(void);
void WorldPlayerLeaveVehicle(void);
void WorldActorPutDownRider(void);
s32 WorldActorHasRider(void);
void WorldPlayerFree(void);
void WorldActiveActorFree(void);
void WorldPlayerRemoveRider(void);
void WorldActorRemoveRider(void);
void WorldActorsForgetChunk(s16 x, s16 z);
void WorldSetPcEntityAsActiveEntity(void);
void WorldSetActiveEntityAsPcEntity(void);
WorldStoredTriangle* WorldPlayerGetTriangles(void);
s32 WorldGetModelIdFromActiveEntity(void);
s32 WorldGetModelIdFromPcEntity(void);
WorldActor* WorldGetActiveEntity(s32 model);
s32 WorldIsPcEntityModelInMask(s32 mask);
s32 WorldIsModelIdInMask(s32 mask, u8 model);
s32 WorldIsPlayerOnChocobo(void);
s32 WorldActorIsChocobo(void);
s32 WorldModelIsChocobo(u8 model);
void WorldInitActiveEntityStruct(s32 model);
void WorldSetActiveEntityDirectionAndRot(s16 direction);
void WorldSetActiveEntityDirection(s16 angle);
void WorldActorSetAngle(s16 angle);
void WorldActiveActorTurnTo(s16 direction);
void WorldActorBlendTurn(s16 turn);
s16 WorldGetActiveEntityTotalRot(void);
s16 WorldGetPcEntityTotalRot(void);
void WorldAddToActiveEntityY(s32 y);
s32 WorldActorIsMoving(void);
s32 WorldIsPcEntityMoving(void);
void WorldPlayerSetFlying(s32 flies);
s32 WorldPlayerIsFlying(void);
s32 WorldGetPcEntityOriginalY(void);
s32 WorldSetActiveEntityWithModelId(s32 model);
void WorldSetCollidingActorAsActiveEntity(void);
s32 WorldIsActiveEntitySeparateFromPcEntity(void);
void WorldSetPcEntityModelId(s8 model);
void WorldSetPcEntityTerrainData(s16 walkmesh);
s32 WorldGetPcEntityTerrainId(void);
s32 WorldGetPcEntityWalkmeshRegion(void);
u32 WorldGetPcEntityWalkmeshFlag(void);
s32 WorldGetPcEntityWalkmeshKind(void);
s32 WorldGetModelYOffset(s32 walkmesh, s32 model);
void WorldSetActiveEntityPos(VECTOR* position);
void WorldSetPcEntityPos(VECTOR* position);
void WorldSetPcEntityPosAndAltPos(VECTOR* position);
void WorldPlayerSetPosition(VECTOR* position);
void WorldSetPcEntityY(s32 y);
void WorldPlayerSetY(s32 y);
void WorldGetPosFromActiveEntity(VECTOR* position);
void WorldGetPosFromPcEntity(VECTOR* position);
void WorldGetPos2FromActiveEntity(VECTOR* position);
void WorldGetPos2FromPcEntity(VECTOR* position);
void WorldActorStepBack(void);
void WorldPlayerStepBack(void);
void WorldPlayerHide(void);
void WorldSetActiveEntityAnimId(s8 animation);

// world_collision.c
WorldActor* WorldActorCollide(void);
void WorldPlayerShow(void);
void WorldActorsUpdateInChunk(WorldChunk* chunk);

#endif
