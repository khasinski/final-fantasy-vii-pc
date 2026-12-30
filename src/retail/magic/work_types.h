#ifndef RETAIL_MAGIC_WORK_TYPES_H
#define RETAIL_MAGIC_WORK_TYPES_H

#include <common.h>
#include <libgte.h>

// Work areas in the scratchpad of tasks that place a model themselves: a matrix and what it is made of.
typedef struct {
    SVECTOR rotation;
    MATRIX matrix;
} TurnWork;

typedef struct {
    VECTOR scale;
    MATRIX matrix;
} ScaleWork;

typedef struct {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
} ModelWork;

// The same with the matrix first
typedef struct {
    MATRIX matrix;
    VECTOR scale;
} MatrixScaleWork;

typedef struct {
    MATRIX matrix;
    SVECTOR rotation;
} MatrixTurnWork;

typedef struct {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
} PieceWork;

// A vector and the matrix that turns it. Many tasks keep the angles in the vector first, then what is turned.
typedef struct {
    SVECTOR vector;
    MATRIX matrix;
} VectorWork;

// The same with angles of its own
typedef struct {
    SVECTOR vector;
    SVECTOR rotation;
    MATRIX matrix;
} VectorTurnWork;

// Of a comet or a meteor that throws off sparks
typedef struct {
    MATRIX world;
    MATRIX view;
    MATRIX rock;
    SVECTOR offset; // of a spark from the rock
    VECTOR pos;
} CometWork;

// Two edges of a face and what is at right angles to them
typedef struct {
    VECTOR edges[2];
    VECTOR normal;
} FaceWork;

// The corners of a face that has come loose, around its center. Of a triangle the last one is not used.
typedef struct {
    SVECTOR corners[4];
    SVECTOR center;
} LooseFaceWork;

typedef struct {
    SVECTOR corners[4];
    SVECTOR center;
    MATRIX matrix; // its own, then with the view
} TurnedFaceWork;

// Moves the corners of a triangle so that its center is the origin.
#define CENTER_FACE(work, v0, v1, v2)                                                                                  \
    {                                                                                                                  \
        (work)->center.vx = ((v0)->vx + (v1)->vx + (v2)->vx) / 3;                                                      \
        (work)->center.vy = ((v0)->vy + (v1)->vy + (v2)->vy) / 3;                                                      \
        (work)->center.vz = ((v0)->vz + (v1)->vz + (v2)->vz) / 3;                                                      \
        (work)->corners[0].vx = (v0)->vx - (work)->center.vx;                                                          \
        (work)->corners[0].vy = (v0)->vy - (work)->center.vy;                                                          \
        (work)->corners[0].vz = (v0)->vz - (work)->center.vz;                                                          \
        (work)->corners[1].vx = (v1)->vx - (work)->center.vx;                                                          \
        (work)->corners[1].vy = (v1)->vy - (work)->center.vy;                                                          \
        (work)->corners[1].vz = (v1)->vz - (work)->center.vz;                                                          \
        (work)->corners[2].vx = (v2)->vx - (work)->center.vx;                                                          \
        (work)->corners[2].vy = (v2)->vy - (work)->center.vy;                                                          \
        (work)->corners[2].vz = (v2)->vz - (work)->center.vz;                                                          \
    }

// What RotTrans gives for a point
typedef struct {
    VECTOR pos;
    s32 flag;
} RotTransWork;

// ... and the matrix that it uses
typedef struct {
    MATRIX matrix;
    VECTOR pos;
    s32 flag;
} PlaceWork;

// What RotTransPers and its like give: the depth, the depth cue and the flags
typedef struct {
    s32 otz;
    s32 p;
    s32 flag;
} ProjectWork;

// The same behind what is projected: a line,
typedef struct {
    SVECTOR from;
    SVECTOR to;
    MATRIX matrix;
    s32 otz;
    s32 p;
    s32 flag;
} LineWork;

// the corners of a quad,
typedef struct {
    SVECTOR corners[4];
    s32 p;
    s32 flag;
} QuadWork;

// or the points of a table, which the matrix scales and puts in their place
typedef struct {
    MATRIX matrix;
    VECTOR scale;
    s32 otz;
    s32 p;
    s32 flag;
} ScaledProjectWork;

// Of a ray that lies flat on the screen: its middle is projected, then its matrix puts it there.
typedef struct {
    VECTOR scale;
    MATRIX matrix;
    DVECTOR screen;
    s32 otz;
    s32 p;
    s32 flag;
    s32 offsetX; // the middle of the screen
    s32 offsetY;
} ScreenRayWork;

#endif
