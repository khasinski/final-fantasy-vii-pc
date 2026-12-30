//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include "script.h"
#include "poses.h"

#ifdef SNOW_VARIABLE_POSE
void SnowBeginPose(s32 frames, s32 curve) {
#else
void SnowBeginPose(s32 step, s32 frames, s32 curve) {
#endif
    s32* dst;
    s32* src;
    s32 i;

#ifndef SNOW_VARIABLE_POSE
    if (step) {
        g_SnowPoseId += step;
        if (g_SnowPoseId < 0) {
            g_SnowPoseId = LEN(g_SnowPoses) - 1;
        }
        if (g_SnowPoseId >= LEN(g_SnowPoses)) {
            g_SnowPoseId = 0;
        }
    }
#endif
    SnowCopyPose(g_SnowPoseFrom.words, g_SnowPose.words);
    dst = g_SnowPoseTo.words;
#ifdef SNOW_VARIABLE_POSE
    src = &g_SnowScriptData->poses[g_SnowPoseId * g_SnowScriptData->poseWords];
    i = g_SnowScriptData->poseWords - 1;
#else
    src = g_SnowPoses[g_SnowPoseId];
    i = LEN(g_SnowPoses[0]) - 1;
#endif
    for (; i != -1; --i) {
        *dst++ = *src++;
    }
    g_SnowOffsetFrom = g_SnowOffset;
#ifdef SNOW_VARIABLE_POSE
    {
        s16* offset = g_SnowScriptData->offsets[g_SnowPoseId];
        g_SnowOffsetTo.vx = offset[0];
        g_SnowOffsetTo.vy = offset[1];
        g_SnowOffsetTo.vz = offset[2];
    }
#else
    g_SnowOffsetTo.vx = g_SnowOffsets[g_SnowPoseId][0];
    g_SnowOffsetTo.vy = g_SnowOffsets[g_SnowPoseId][1];
    g_SnowOffsetTo.vz = g_SnowOffsets[g_SnowPoseId][2];
#endif
    g_SnowPoseFrames = frames;
    g_SnowPoseFramesLeft = frames;
    g_SnowPoseCurve = g_SnowCurves[curve];
}

// Only the later SNOBO2 builds read the pose length from the script data.
void SnowCopyPose(s32* dst, const s32* src) {
    s32 i;
#ifdef SNOW_VARIABLE_POSE
    s32 words = g_SnowScriptData->poseWords;
#else
    s32 words = SNOW_POSE_WORDS;
#endif

    for (i = words; --i != -1;) {
        *dst++ = *src++;
    }
}
