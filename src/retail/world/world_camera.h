#ifndef WORLD_CAMERA_H
#define WORLD_CAMERA_H

#include "world_private.h"

s32 g_WorldBoarding; // 1: a vehicle takes off, -1: it lands, 0: neither
s32 g_WorldCameraAngle;
s32 g_WorldCameraTransitionPitch;
s32 g_WorldCameraRoll;
s32 g_WorldCameraRotation; // only written
s32 g_WorldCameraTargetAngle;
s32 g_WorldCameraTilt;
s32 g_WorldCameraView;
s32 g_WorldCanRise;
s32 g_WorldControlMode;
s32 g_WorldFlightCeiling;
s32 g_WorldCameraTargetHeight; // height of what the camera looks at, follows the player
extern s32 g_WorldTiltInput;
s32 g_WorldCameraDistance;
extern s32 g_WorldCameraDistances[];
s32 g_WorldCameraPitch;
extern s32 g_WorldCameraPitches[];
s32 g_WorldCameraPreviousView;
s32 g_WorldCameraTiltSpeed;
s32 g_WorldCameraTransitionDistance;
s32 g_WorldCameraTurnSpeed;
s32 g_WorldCameraZoomSpeed;
s32 g_WorldFogDistance;

s32 g_WorldBoardingAngle; // of the camera, from half a turn to the left to half a turn to the right

void WorldSetPlayerDirection(s16 direction);
s32 WorldInputHasNoDelay(void);
void WorldUpdateCameraAndFog(void);
s32 WorldGetFogDistance(void);
s16 WorldUpdateCameraTransition(void);
void WorldSetBoarding(s32 boarding);
s32 WorldGetBoarding(void);
void WorldSetModelTransformMatrix(FieldModel* model, SVECTOR* rotation, MATRIX* m, s32 isPlayer);

#endif
