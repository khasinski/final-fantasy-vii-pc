#ifndef WORLD_MOVEMENT_H
#define WORLD_MOVEMENT_H

#include "world_private.h"

#define NUM_STORED_MODELS 8

s32 g_WorldInputDelay; // always 0
s32 g_WorldInputOn;
s32 g_WorldPlayerDirection;
s32 g_WorldInputReason;
s32 g_WorldMapLoadingOn;
s32 g_WorldPlayerReady;
s32 g_WorldPlayerStep;
s32 g_WorldPlayerStepDistance;
s32 g_WorldDiveSpeed;
s32 g_WorldRise; // 0 on the ground to 256 at the height of the flight
s32 g_WorldRiseSpeed;

s32 g_WorldPitch;
u32 g_WorldLastButtons;
s16 g_WorldDirection;
s16 g_WorldFlightSpeed;

u8 g_WorldStoredModels[NUM_STORED_MODELS]; // of the player before getting on
u8* g_WorldStoredModelsEnd;
s32 g_WorldBroncoFlies;
s32 g_WorldEnterState;
s32 g_WorldEnterDelay; // always 0
s32 g_WorldEnterHeld;  // frames for which the button is held

extern s32 g_WorldPaletteDistance;
extern s32 g_WorldCenterDistance;
extern WorldTriangle* g_WorldPlayerDrawnTriangle;
s32 g_WorldBridgeBlocked; // frames left
s32 g_WorldProbeSide;     // to which the player turns first when the way is not free
s32 g_WorldProbeFrames;   // since the side changed
VECTOR g_WorldPlayerPosition;

// world_buttons.c
void WorldSetInputOn(s32 on, s32 reason);
s32 WorldIsInputOn(void);
void WorldHandleButtons(void);

// world_enter.c
void WorldPlayerEnterInit(void);
void WorldMovePcEntityByDistance(s32 distance);
void WorldScriptPushToStoreStack(u8 model);
u8 WorldScriptGetTopFromStoreStack(void);
void WorldScriptSetFirstToStoreStack(u8 model);
s32 WorldScriptIsDataInStoreStack(void);
void WorldPlayerBoard(void);
void WorldPlayerGetOff(void);
void WorldPlayerStartLeaving(void);
void WorldPlayerEnter(s32 active);
s32 WorldGetEnterState(void);
void WorldSetBroncoFlies(s32 flies);

// world_move.c
s32 WorldBridgeIsBlocked(void);
void WorldBridgeSetBlocked(s32 frames);
void WorldMapLoadingInit(void);
void WorldAbortMapLoadingWrapper(void);
void WorldAbortMapLoading(void);
void WorldResumeMapLoading(void);
void WorldUpdateStreamingAndPlayer(s16 angle, s32 isDrawn);
void WorldTrackRequestRestart(void);
s32 WorldPlayerIsReady(void);
s32 IsChunkLoaded(s16 x, s16 z);

#endif
