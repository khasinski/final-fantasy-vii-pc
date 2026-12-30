#ifndef RETAIL_SNOW_TRACK_H
#define RETAIL_SNOW_TRACK_H

#include "tile.h"
#include "yaw.h"

// Work area in the scratchpad while the rider is kept on the course.
typedef struct {
    /* 0x00 */ s16 courseId;
    /* 0x02 */ s16 segment;
    /* 0x04 */ s16 poly;   // below the rider, -1 for none
    /* 0x06 */ s16 result; // SNOW_TRACK_*
    /* 0x08 */ s16 tries;
    /* 0x0A */ s16 pad0A;
    /* 0x0C */ s32 side; // of an edge on which a point lies, negative outside the triangle
    /* 0x10 */ SnowCourse* course;
    /* 0x14 */ MATRIX mat;
    /* 0x34 */ SVECTOR local; // the rider in the space of the segment, only X and Z
    /* 0x3C */ SnowTile* tile;
    /* 0x40 */ VECTOR world;    // the rider in whole world units, only X and Z
    /* 0x50 */ VECTOR previous; // the same before the move, never read
    /* 0x60 */ union {
        u8 vertices[4]; // and the surface, as in SnowTilePolys
        u32 word;
    } triangle; // below the rider

    // For the time of the run, in the segment of the goal.
    /* 0x64 */ s32 before; // Z before the last move, then the part of the frame up to the goal
    /* 0x68 */ s32 after;  // Z after it
    /* 0x6C */ s32 moved;
} SnowTrackWork;

#define SNOW_TRACK_WORK ((SnowTrackWork*)SNOW_SCRATCH)

// Looks up the tile of a segment and takes the position into the space of the segment.
static inline void SnowEnterSegment(SnowTrackWork* work, s16 segment) {
    SnowPoint* point;

    work->tile = &g_SnowTiles[work->course->tiles[segment]];
    SnowYawMatrixAt(g_SnowSinCos[-work->course->headings[segment] & 0xFFF], &work->mat);
    point = &work->course->points[segment];
    work->local.vx = work->world.vx - point->x;
    work->local.vz = work->world.vz - point->z;
    ApplyMatrixSV(&work->mat, &work->local, &work->local);
}

#endif
