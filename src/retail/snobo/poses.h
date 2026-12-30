#ifndef RETAIL_SNOW_POSES_H
#define RETAIL_SNOW_POSES_H

#include "snow.h"
#include "cloud_poses.h"

// A pose is a row of words with two s16 each, the angles of the bones. The offset belonging to it moves the body.
#define SNOW_POSE_WORDS_CLOUD 29
#define SNOW_POSE_WORDS_TIFA 32
#define SNOW_POSE_WORDS_CID 29

#ifdef SNOW_VARIABLE_POSE
#define SNOW_TIFA_POSE_COUNT 97
#define SNOW_CID_POSE_COUNT 99

extern s32 g_SnowCloudPoses[SNOW_POSE_COUNT][SNOW_POSE_WORDS_CLOUD];
extern s16 g_SnowCloudOffsets[SNOW_POSE_COUNT][3];
extern s32 g_SnowTifaPoses[SNOW_TIFA_POSE_COUNT][SNOW_POSE_WORDS_TIFA];
extern s16 g_SnowTifaOffsets[SNOW_TIFA_POSE_COUNT][3];
extern s32 g_SnowCidPoses[SNOW_CID_POSE_COUNT][SNOW_POSE_WORDS_CID];
extern s16 g_SnowCidOffsets[SNOW_CID_POSE_COUNT][3];
#else
extern s32 g_SnowPoses[SNOW_POSE_COUNT][SNOW_POSE_WORDS_CLOUD];
extern s16 g_SnowOffsets[SNOW_POSE_COUNT][3];
#endif

#endif
