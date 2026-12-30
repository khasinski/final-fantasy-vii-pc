#ifndef WORLD_STATE_H
#define WORLD_STATE_H

#include "world_private.h"

s32 g_WorldChocoboKind;
s32 g_WorldSkippedBattleFrames;

DR_MODE g_WorldWaitDrawModes[2];
extern SPRT g_WorldWaitSprites[2];
s32 g_WorldWaitState;
s32 g_WorldWaitTime;
s32 g_WorldTiltOn;
s32 g_WorldTiltMoving;
s32 g_WorldTiltWasOn;
s32 g_WorldTiltAverage;
s32 g_WorldTiltDelay;
s32 g_WorldTiltFrames;

// world_main.c
void WorldSubmarineFloatToPlanet(void);
void WorldSubmarineSubmergeUnderwater(void);
void WorldRestartFromField(s32 entranceCode);
void WorldEnterField(s32 entranceCode);
void WorldStartBattle(s32 scene);
s32 WorldGetCamViewAndMode(void);
void WorldSetCamViewAndMode(s32 view);
u8* WorldGetAreaName(s16 area);
void WorldWaitForBlocks(s32 state);
void WorldSetCameraTurnSpeed(s32 speed);
void WorldSetCameraTiltSpeed(s32 speed);
void WorldSetCameraZoomSpeed(s32 speed);
void WorldSetCameraTransitionDistance(s32 distance);
void WorldSetCameraTransitionPitch(s32 pitch);
void WorldSetChocoboKind(s32 kind);
s32 WorldGetChocoboKind(void);

// world_state.c
void WorldUpdateParty(void);
void WorldStopDrawing(void);
void WorldUpdateState(void);

#endif
