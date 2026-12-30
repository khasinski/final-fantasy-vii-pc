//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "tmd.h"
#include "rider_model.h"
#include "yaw.h"
#include <inline_o.h>
#include <gtemac.h>

// Work area in the scratchpad. The offsets are the ones of SNOBO up to the length, and then of SNOBO2.
typedef struct {
    /* 0x000 */ SnowJoint bones[SNOW_BONE_COUNT];
    /* 0x17C */ SVECTOR ends[SNOW_BONE_COUNT];
    /* 0x214 */ SVECTOR parts[SNOW_PART_COUNT];
    /* 0x28C */ u8 pad28C[0x20];
    /* 0x2AC */ MATRIX mat;
    /* 0x2CC */ MATRIX model;
    /* 0x2EC */ MATRIX view;
    /* 0x30C */ SnowJoint turn;
    /* 0x320 */ SnowJoint axis;
    /* 0x334 */ VECTOR result;
    /* 0x344 */ SVECTOR length;
#ifdef SNOW_VARIABLE_POSE
    /* 0x394 */ SnowBone* skeleton;
    /* 0x398 */ SnowBodyPart* body; // up to a part without a model
    /* 0x39C */ s32 pad39C;
    /* 0x3A0 */ s16 boneCount;
#endif
} SnowModelWork;

#ifdef SNOW_VARIABLE_POSE
#define SNOW_SKELETON(work) ((work)->skeleton)
#define SNOW_BODY(work) ((work)->body)
#define SNOW_FOR_BONES(work, i) for (i = (work)->boneCount; --i != -1;)
#define SNOW_FOR_PARTS(part, i) while ((part)->model >= 0)
#else
// The models of the rider and the board, from the first one that is drawn.
SnowBodyPart g_SnowBodyParts[SNOW_PART_COUNT] = {
    {14, SNOW_DRAW_FT3, SNOW_BONE_HEAD, SNOW_BONE_CHEST},
    {13, SNOW_DRAW_G3, SNOW_BONE_FOOT_1, SNOW_BONE_SHIN_1},
    {12, SNOW_DRAW_G3, SNOW_BONE_HIPS, -1},
    {11, SNOW_DRAW_G3, SNOW_BONE_CHEST, SNOW_BONE_HIPS},
    {0, SNOW_DRAW_G3, SNOW_BONE_HEAD, SNOW_BONE_CHEST},
    {4, SNOW_DRAW_G3, SNOW_BONE_UPPER_ARM_1, SNOW_BONE_SHOULDER_1},
    {2, SNOW_DRAW_G3, SNOW_BONE_UPPER_ARM_2, SNOW_BONE_SHOULDER_2},
    {3, SNOW_DRAW_G3, SNOW_BONE_FOREARM_1, SNOW_BONE_UPPER_ARM_1},
    {1, SNOW_DRAW_G3, SNOW_BONE_FOREARM_2, SNOW_BONE_UPPER_ARM_2},
    {10, SNOW_DRAW_G3, SNOW_BONE_THIGH_1, SNOW_BONE_HIP_1},
    {7, SNOW_DRAW_G3, SNOW_BONE_THIGH_2, SNOW_BONE_HIP_2},
    {9, SNOW_DRAW_G3, SNOW_BONE_SHIN_1, SNOW_BONE_THIGH_1},
    {6, SNOW_DRAW_G3, SNOW_BONE_SHIN_2, SNOW_BONE_THIGH_2},
    {8, SNOW_DRAW_G3, SNOW_BONE_FOOT_1, SNOW_BONE_SHIN_1},
    {5, SNOW_DRAW_G3, SNOW_BONE_FOOT_2, SNOW_BONE_SHIN_2},
};

#define SNOW_SKELETON(work) g_SnowBones
#define SNOW_BODY(work) g_SnowBodyParts
#define SNOW_FOR_BONES(work, i) for (i = SNOW_BONE_COUNT; --i != -1;)
#define SNOW_FOR_PARTS(part, i) for (i = SNOW_PART_COUNT; --i != -1;)
#endif

static inline void SnowTurnZ(SnowModelWork* work, s16 angle) {
    s16* p = (s16*)g_SnowSinCos[angle & 0xFFF];
    s16 sinVal = p[SNOW_SIN];
    s16 cosVal = p[SNOW_COS];

    p = work->turn.m[0];
    p[2] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0x1000;
    p[0] = cosVal;
    p[1] = -sinVal;
    p[3] = sinVal;
    p[4] = cosVal;
}

static inline void SnowTurnX(SnowModelWork* work, s16 angle) {
    s16* p = (s16*)g_SnowSinCos[angle & 0xFFF];
    s16 sinVal = p[SNOW_SIN];
    s16 cosVal = p[SNOW_COS];

    p = work->axis.m[0];
    p[0] = 0x1000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[6] = 0;
    p[4] = cosVal;
    p[5] = -sinVal;
    p[7] = sinVal;
    p[8] = cosVal;
}

static inline void SnowTurnY(s16 angle, SnowJoint* joint) {
    u16* entry = g_SnowSinCos[angle & 0xFFF];
    s32 sinVal = entry[SNOW_SIN];
    s32 cosVal = entry[SNOW_COS];

    joint->m[0][1] = 0;
    joint->m[1][0] = 0;
    joint->m[1][1] = 0x1000;
    joint->m[1][2] = 0;
    joint->m[2][1] = 0;
    joint->m[0][2] = sinVal;
    joint->m[0][0] = cosVal;
    joint->m[2][0] = -sinVal;
    joint->m[2][2] = cosVal;
}

// Turns every bone into the current pose, still without the bones it hangs on.
static inline void SnowPoseBones(SnowModelWork* work) {
    SnowJoint* joint;
    SnowAngles* angles;
    SnowBone* bone;
    s32 i;

    joint = work->bones;
    angles = g_SnowPose.bones;
    bone = SNOW_SKELETON(work);
    SNOW_FOR_BONES(work, i) {
        SnowTurnZ(work, angles->z);
        SnowTurnX(work, angles->x);
        gte_MulMatrix0(&work->turn, &work->axis, &work->turn);
        SnowTurnY(angles->y, &work->axis);
        gte_MulMatrix0(&work->turn, &work->axis, &work->turn);
        gte_MulMatrix0(SNOW_BONE_REST(bone), &work->turn, &work->turn);
        gte_MulMatrix0(&work->turn, SNOW_BONE_AXES(bone), joint);
        joint++;
        angles++;
        bone++;
    }
}

// Turns the bones with the ones they hang on, and finds the way each one goes.
static inline void SnowTurnBones(SnowModelWork* work) {
    SnowBone* bone;
    SnowJoint* joint;
    SVECTOR* pos;
    s32 i;

    bone = SNOW_SKELETON(work);
    joint = work->bones;
    pos = work->ends;
    work->length.vx = work->length.vy = 0;
    work->mat.t[0] = work->mat.t[1] = work->mat.t[2] = 0;
    gte_SetTransMatrix(&work->mat);
    SNOW_FOR_BONES(work, i) {
        if (SNOW_BONE_PARENT(bone) >= 0) {
            gte_MulMatrix0(&work->bones[SNOW_BONE_PARENT(bone)], joint, joint);
        }
        if (!bone->last) {
            gte_MulMatrix0(joint, SNOW_BONE_BASE(bone), &work->mat);
            gte_SetRotMatrix(&work->mat);
            work->length.vz = SNOW_BONE_LENGTH(bone);
            gte_ldv0(&work->length);
            gte_rt();
            gte_stlvnl(&work->result);
            pos->vx = work->result.vx >> 3;
            pos->vy = work->result.vy >> 3;
            pos->vz = work->result.vz >> 3;
        }
        bone++;
        joint++;
        pos++;
    }
}

// Joins the bones to each other.
static inline void SnowJoinBones(SnowModelWork* work) {
    SnowBone* bone;
    SVECTOR* pos;
    s32 i;

    bone = SNOW_SKELETON(work);
    pos = work->ends;
    SNOW_FOR_BONES(work, i) {
        if (SNOW_BONE_BEGIN(bone) >= 0) {
            SVECTOR* begin = &work->ends[SNOW_BONE_BEGIN(bone)];

            pos->vx += begin->vx;
            pos->vy += begin->vy;
            pos->vz += begin->vz;
        }
        bone++;
        pos++;
    }
}

static inline void SnowPlaceParts(SnowModelWork* work, MATRIX* rider) {
    SVECTOR* pos;
    SnowBodyPart* part;
    s32 i;

    gte_SetRotMatrix(rider);
    gte_ldv0(&g_SnowOffset);
    gte_rtv0();
    gte_stlvnl(&work->result);
    work->result.vy -= 881;
    work->turn.m[0][0] = rider->m[0][0];
    work->turn.m[1][0] = rider->m[1][0];
    work->turn.m[2][0] = rider->m[2][0];
    work->turn.m[0][1] = -rider->m[0][1];
    work->turn.m[1][1] = -rider->m[1][1];
    work->turn.m[2][1] = -rider->m[2][1];
    work->turn.m[0][2] = -rider->m[0][2];
    work->turn.m[1][2] = -rider->m[1][2];
    work->turn.m[2][2] = -rider->m[2][2];
    gte_SetRotMatrix(&work->turn);
    work->mat.t[0] = (work->result.vx >> 4) + rider->t[0];
    work->mat.t[1] = (work->result.vy >> 4) + rider->t[1];
    work->mat.t[2] = (work->result.vz >> 4) + rider->t[2];
    gte_SetTransMatrix(&work->mat);
    pos = work->parts;
    part = SNOW_BODY(work);
    SNOW_FOR_PARTS(part, i) {
        if (part->end >= 0) {
            gte_ldv0(&work->ends[part->end]);
            gte_rt();
            gte_stlvnl(&work->result);
            pos->vx = work->result.vx;
            pos->vy = work->result.vy;
            pos->vz = work->result.vz;
        } else {
            pos->vx = work->mat.t[0];
            pos->vy = work->mat.t[1];
            pos->vz = work->mat.t[2];
        }
        part++;
        pos++;
    }
}

static inline void SnowQueueParts(SnowModelWork* work, MATRIX* rider, MATRIX* camera) {
    SVECTOR* pos;
    SnowBodyPart* part;
    s32 i;

    pos = work->parts;
#ifndef SNOW_VARIABLE_POSE
    part = SNOW_BODY(work);
#endif
    work->mat = *camera;
    gte_MulMatrix0(&work->mat, rider, &work->view);
#ifdef SNOW_VARIABLE_POSE
    part = SNOW_BODY(work);
#endif
    SNOW_FOR_PARTS(part, i) {
        SnowJoint* joint;
        SnowTmdQueueItem* item;

        gte_SetRotMatrix(&work->mat);
        gte_SetTransMatrix(&work->mat);
        gte_ldv0(pos);
        gte_rt();
        gte_stlvnl(work->model.t);
        joint = &work->bones[part->bone];
        work->model.m[0][0] = joint->m[0][0];
        work->model.m[0][1] = -joint->m[0][1];
        work->model.m[0][2] = -joint->m[0][2];
        work->model.m[1][0] = -joint->m[1][0];
        work->model.m[1][1] = joint->m[1][1];
        work->model.m[1][2] = joint->m[1][2];
        work->model.m[2][0] = -joint->m[2][0];
        work->model.m[2][1] = joint->m[2][1];
        work->model.m[2][2] = joint->m[2][2];
        gte_MulMatrix0(&work->view, &work->model, &work->model);
        pos++;
        item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
        item->mat = work->model;
        item->xformMode = SNOW_XFORM_FULL;
        item->objIdx = part->model;
        item->drawMode = part->drawMode;
        item->flags = 0;
        part++;
    }
}

// Draws the rider: bends the skeleton into the current pose and queues the parts of the body.
void SnowDrawRiderModel(MATRIX* rider, MATRIX* camera) {
    // Not used: the original reserves 48 bytes here. The types are a guess, and the room can also belong to one of the
    // inline functions above; other widths of their numbers do not give it.
    MATRIX unusedMatrix;
    VECTOR unusedVector;
    SnowModelWork* work = (SnowModelWork*)SNOW_SCRATCH;

#ifdef SNOW_VARIABLE_POSE
    work->boneCount = g_SnowBoneCounts[g_SnowRiderKind];
    work->skeleton = g_SnowSkeletons[g_SnowRiderKind];
    work->body = g_SnowBodies[g_SnowRiderKind];
#endif
    SnowPoseBones(work);
    SnowTurnBones(work);
    SnowJoinBones(work);
    SnowPlaceParts(work, rider);
    SnowQueueParts(work, rider, camera);
}
