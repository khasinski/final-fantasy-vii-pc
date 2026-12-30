#ifndef RETAIL_SNOW_CAMERA_H
#define RETAIL_SNOW_CAMERA_H

#include "tile.h"
#include <inline_o.h>

#define SNOW_CAM_WORK ((SnowWork*)SNOW_SCRATCH)

// In g_SnowCamRig the angles of the camera and the point it turns around. In a preset the angles to reach, from the
// direction of the course, and where the camera sees that point.
typedef struct {
    SVECTOR rot;
    SVECTOR offset;
} SnowCamRig;

#ifdef SNOW_SECOND_COURSE
#define SNOW_FIXED_PITCH 0x20
#else
#define SNOW_FIXED_PITCH 0x40
#endif

// How the camera turns in a state of the rider. A state without an entry keeps the angle.
enum { SNOW_CAMERA_KEEP, SNOW_CAMERA_BEHIND_RIDER, SNOW_CAMERA_ALONG_COURSE };

SnowCamRig g_SnowCamRig;
extern SnowCamRig g_SnowCamPreset;
extern SnowCamRig g_SnowDefaultCamPreset;
extern u8 g_SnowCameraTurns[];

s16 g_SnowSegYaw; // heading of the current segment

void SnowCalcCameraTarget(SVECTOR* localPos, SnowTile* tile, SnowWork* work);
void SnowTurnCamera(SnowWork* work);
void SnowFollowCamera(SnowWork* work, s32 mode);
void SnowCalcCameraFixed(SnowWork* work);
#ifdef SNOW_SECOND_COURSE
void SnowCalcFinishCamera(SnowWork* work);
#else
void SnowPlaceGoalCamera(SnowWork* work);
void SnowUpdateCamLookAt(SnowWork* work);
#endif

// Left over: nothing sets the targets, and only SnowUpdateCameraAngles reads the angles.
s16 g_SnowCameraTargetPitch;
s16 g_SnowCameraPitch;
s16 g_SnowCameraTargetYaw;
s16 g_SnowCameraYaw;
MATRIX g_SnowTrackMatrix; // never read

s32 SnowCalcCourseHeading(SVECTOR* position, SnowTile* tile);

#endif
