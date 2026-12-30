//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include "../snobo/script_commands.h"
#include "../snobo/poses.h"
#include "../snobo/rider_model.h"

#ifdef SNOW_VARIABLE_POSE
extern SnowCommand g_SnowTifaScripts[SNOW_SCRIPT_STATES][SNOW_SCRIPT_LENGTH];
extern SnowCommand g_SnowCidScripts[SNOW_SCRIPT_STATES][SNOW_SCRIPT_LENGTH];

SnowScriptData g_SnowRiderScripts[SNOW_RIDER_COUNT] = {
    {
        3 * SNOW_CLOUD_BONES, SNOW_POSE_WORDS_CLOUD, g_SnowCloudPoses[0], g_SnowCloudOffsets, g_SnowScripts[0],
        {g_SnowCloudPoses[SNOW_CLOUD_POSE_97], g_SnowCloudOffsets[SNOW_CLOUD_POSE_97]},   // upright
        {g_SnowCloudPoses[SNOW_CLOUD_POSE_22], g_SnowCloudOffsets[SNOW_CLOUD_POSE_22]},   // rise
        {g_SnowCloudPoses[SNOW_CLOUD_POSE_30], g_SnowCloudOffsets[SNOW_CLOUD_POSE_30]},   // lean left
        {g_SnowCloudPoses[SNOW_CLOUD_POSE_23], g_SnowCloudOffsets[SNOW_CLOUD_POSE_23]},   // lean right
        {g_SnowCloudPoses[SNOW_CLOUD_POSE_187], g_SnowCloudOffsets[SNOW_CLOUD_POSE_187]}, // crouch
    },
    {
        3 * SNOW_TIFA_BONES, SNOW_POSE_WORDS_TIFA, g_SnowTifaPoses[0], g_SnowTifaOffsets, g_SnowTifaScripts[0],
        {g_SnowTifaPoses[96], g_SnowTifaOffsets[96]}, // upright
        {g_SnowTifaPoses[95], g_SnowTifaOffsets[95]}, // rise
        {g_SnowTifaPoses[94], g_SnowTifaOffsets[94]}, // lean left
        {g_SnowTifaPoses[93], g_SnowTifaOffsets[93]}, // lean right
        {g_SnowTifaPoses[92], g_SnowTifaOffsets[92]}, // crouch
    },
    {
        3 * SNOW_CID_BONES, SNOW_POSE_WORDS_CID, g_SnowCidPoses[0], g_SnowCidOffsets, g_SnowCidScripts[0],
        {g_SnowCidPoses[98], g_SnowCidOffsets[98]}, // upright
        {g_SnowCidPoses[97], g_SnowCidOffsets[97]}, // rise
        {g_SnowCidPoses[80], g_SnowCidOffsets[80]}, // lean left
        {g_SnowCidPoses[81], g_SnowCidOffsets[81]}, // lean right
        {g_SnowCidPoses[79], g_SnowCidOffsets[79]}, // crouch
    },
};
#endif

#include "../snobo/script_tables.c"
