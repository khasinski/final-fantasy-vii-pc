#ifndef RETAIL_SNOW_RIDER_MODEL_H
#define RETAIL_SNOW_RIDER_MODEL_H

#include "snow.h"

#ifdef SNOW_VARIABLE_POSE
#define SNOW_BONE_COUNT 21 // room for the largest skeleton
#define SNOW_PART_COUNT 17
#else
#define SNOW_BONE_COUNT 19
#define SNOW_PART_COUNT 15
#endif

// The rotation of a bone, with a free halfword behind it where MATRIX has padding.
typedef struct {
    /* 0x00 */ s16 m[3][3];
    /* 0x12 */ s16 extra;
} SnowJoint;

#ifdef SNOW_VARIABLE_POSE
typedef struct {
    /* 0x00 */ SnowJoint* base; // from the bone to its length
    /* 0x04 */ SnowJoint* rest;
    /* 0x08 */ SnowJoint* axes;
    /* 0x0C */ s16 begin;  // bone it begins at, or -1
    /* 0x0E */ s16 parent; // bone it turns with, or -1
    /* 0x10 */ s16 length;
    /* 0x12 */ s16 last; // no bone begins at its end, which is not worked out
} SnowBone;

#define SNOW_BONE_BASE(bone) ((bone)->base)
#define SNOW_BONE_REST(bone) ((bone)->rest)
#define SNOW_BONE_AXES(bone) ((bone)->axes)
#define SNOW_BONE_BEGIN(bone) ((bone)->begin)
#define SNOW_BONE_PARENT(bone) ((bone)->parent)
#define SNOW_BONE_LENGTH(bone) ((bone)->length)
#else
typedef struct {
    /* 0x00 */ SnowJoint base; // from the bone to its length, extra is the bone it begins at, or -1
    /* 0x14 */ SnowJoint rest; // extra is the bone it turns with, or -1
    /* 0x28 */ SnowJoint axes; // extra is the length
    /* 0x3C */ s16 last;       // no bone begins at its end, which is not worked out
    /* 0x3E */ s16 pad3E;
} SnowBone;

#define SNOW_BONE_BASE(bone) (&(bone)->base)
#define SNOW_BONE_REST(bone) (&(bone)->rest)
#define SNOW_BONE_AXES(bone) (&(bone)->axes)
#define SNOW_BONE_BEGIN(bone) ((bone)->base.extra)
#define SNOW_BONE_PARENT(bone) ((bone)->rest.extra)
#define SNOW_BONE_LENGTH(bone) ((bone)->axes.extra)
#endif

// The bones of a skeleton, named after the links between them and the parts of the body they carry. The data does not
// tell which side is the left one.
enum {
    SNOW_BONE_HIPS,
    SNOW_BONE_CHEST,
    SNOW_BONE_HEAD,
    SNOW_BONE_COLLAR_1,
    SNOW_BONE_SHOULDER_1,
    SNOW_BONE_UPPER_ARM_1,
    SNOW_BONE_FOREARM_1,
    SNOW_BONE_COLLAR_2,
    SNOW_BONE_SHOULDER_2,
    SNOW_BONE_UPPER_ARM_2,
    SNOW_BONE_FOREARM_2,
    SNOW_BONE_HIP_1,
    SNOW_BONE_THIGH_1,
    SNOW_BONE_SHIN_1,
    SNOW_BONE_FOOT_1, // carries the board
    SNOW_BONE_HIP_2,
    SNOW_BONE_THIGH_2,
    SNOW_BONE_SHIN_2,
    SNOW_BONE_FOOT_2,
    SNOW_BONE_HAIR, // from here only Tifa
    SNOW_BONE_HAIR_END
};

typedef struct {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 drawMode;
    /* 0x04 */ s16 bone;
    /* 0x06 */ s16 end; // bone at whose end the part is, or -1 for the middle of the body
} SnowBodyPart;

#ifdef SNOW_VARIABLE_POSE
#define SNOW_CLOUD_BONES 19
#define SNOW_TIFA_BONES 21
#define SNOW_CID_BONES 19
#define SNOW_BONE_JOINTS 3 // base, rest and axes of a SnowBone

extern SnowBone g_SnowCloudBones[SNOW_CLOUD_BONES];
extern SnowBone g_SnowTifaBones[SNOW_TIFA_BONES];
extern SnowBone g_SnowCidBones[SNOW_CID_BONES];
extern s16 g_SnowBoneCounts[SNOW_RIDER_COUNT];
extern SnowBone* g_SnowSkeletons[SNOW_RIDER_COUNT];
extern SnowBodyPart* g_SnowBodies[SNOW_RIDER_COUNT];
#else
extern SnowBone g_SnowBones[SNOW_BONE_COUNT];
#endif

void SnowDrawRiderModel(MATRIX* matrix, MATRIX* camera);

#endif
