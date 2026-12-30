//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "assets.h"
#include "poses.h"

// The poses of the riders, which the scripts put together to movements.

#ifdef SNOW_VARIABLE_POSE
s32 g_SnowCloudPoses[SNOW_POSE_COUNT][SNOW_POSE_WORDS_CLOUD]; // from the disc

s32 g_SnowTifaPoses[SNOW_TIFA_POSE_COUNT][SNOW_POSE_WORDS_TIFA]; // from the disc

s32 g_SnowCidPoses[SNOW_CID_POSE_COUNT][SNOW_POSE_WORDS_CID]; // from the disc

s16 g_SnowCloudOffsets[SNOW_POSE_COUNT][3]; // from the disc

s16 g_SnowTifaOffsets[SNOW_TIFA_POSE_COUNT][3]; // from the disc

s16 g_SnowCidOffsets[SNOW_CID_POSE_COUNT][3]; // from the disc
#else
s32 g_SnowPoses[SNOW_POSE_COUNT][SNOW_POSE_WORDS_CLOUD]; // from the disc

s16 g_SnowOffsets[SNOW_POSE_COUNT][3]; // from the disc
#endif

// The state of the pose, see SnowUpdatePose.
s16 g_SnowPoseFramesLeft = 0;
s16 g_SnowPoseId = 0;
