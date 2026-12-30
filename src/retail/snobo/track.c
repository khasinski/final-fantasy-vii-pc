//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include <stdlib.h>
#include "track.h"
#include "rider.h"
#include <inline_o.h>

// What becomes of a move, see g_SnowZoneHandlers. Left and right are those of the rider, whose right is towards smaller
// X in a tile.
enum {
    SNOW_TRACK_INSIDE,
    SNOW_TRACK_OUTSIDE,
#ifdef SNOW_SECOND_COURSE
    SNOW_TRACK_END, // of the last tile of a course
    SNOW_TRACK_RIGHT_CLOSED,
    SNOW_TRACK_LEFT_CLOSED
#else
    // No function returns these two, but SnowHitTrackSide knows them.
    SNOW_TRACK_RIGHT_WALL,
    SNOW_TRACK_LEFT_WALL
#endif
};

// What a rider in a zone of a tile does. There are four rows of four zones, and only the middle ones are on the tile.
enum {
    STAY,
    NEXT,
    BACK, // to the previous tile
    STAY_OR_NEXT,
    RIGHT, // the branches after a fork
    LEFT,
    STAY_OR_RIGHT,
    STAY_OR_LEFT,
    LEAVE
};

// By the kind of the tile. The first row is before the tile, the first column at the right side of the rider.
u8 g_SnowTileZones[4 * 16] = {
    BACK, BACK, BACK, BACK,
    LEAVE, STAY, STAY, LEAVE,
    LEAVE, STAY, STAY, LEAVE,
    NEXT, NEXT, NEXT, NEXT,

    LEAVE, BACK, BACK, BACK,
    LEAVE, STAY, STAY, LEAVE,
    NEXT, STAY_OR_NEXT, STAY, LEAVE,
    NEXT, NEXT, LEAVE, LEAVE,

    BACK, BACK, BACK, LEAVE,
    LEAVE, STAY, STAY, LEAVE,
    LEAVE, STAY, STAY_OR_NEXT, NEXT,
    LEAVE, LEAVE, NEXT, NEXT,

    LEAVE, BACK, BACK, LEAVE,
    LEAVE, STAY, STAY, LEAVE,
    RIGHT, STAY_OR_RIGHT, STAY_OR_LEFT, LEFT,
    RIGHT, RIGHT, LEFT, LEFT,
};
extern s32 (*g_SnowZoneHandlers[])(SnowTrackWork* work);

void SnowTransformToSegment(SnowTrackWork* work, s16 segment);
void SnowHitTrackSide(SnowTrackWork* work, VECTOR* position, VECTOR* previous);
s32 SnowTurnFromSide(SnowTrackWork* work);

// Keeps the rider on the course after a move. A move that leaves it is undone. The limit of the tries never works,
// because every call begins with none.
void SnowFollowTrack(VECTOR* position, VECTOR* previous) {
    SnowTrackWork* work = SNOW_TRACK_WORK;
    SVECTOR* limits;
    s32 column;
    s32 row;
    s32 value; // position, then the handler of the zone

    work->tries = 0;
    work->courseId = g_SnowCourseId;
    work->segment = g_SnowSegment;
    work->course = g_SnowCourse;
    work->world.vx = position->vx >> 12;
    work->world.vz = position->vz >> 12;
    work->previous.vx = previous->vx >> 12;
    work->previous.vz = previous->vz >> 12;
    SnowTransformToSegment(work, g_SnowSegment);

    limits = work->tile->verts;
    value = work->local.vx;
    for (column = 0; column < 3; column++) {
        if (value < limits[column].pad) {
            break;
        }
    }
    value = work->local.vz;
    for (row = 0; row < 3; row++) {
        if (value > limits[row + 3].pad) {
            break;
        }
    }
    value = g_SnowTileZones[((row << 2) + column) + (work->tile->kind << 4)];
    work->result = g_SnowZoneHandlers[value](work);
    if (work->result && ++work->tries < 4) {
        *position = *previous;
        SnowHitTrackSide(work, position, previous);
    } else {
        g_SnowLocal.vx = work->local.vx;
        g_SnowLocal.vz = work->local.vz;
    }
}

// Whether the rider has to be put on the edge of the next tile. The first release has the test the wrong way round.
#ifdef RETAIL_JP
#define SNOW_BEFORE_EDGE(z) ((z) < 8)
#else
#define SNOW_BEFORE_EDGE(z) ((z) > 0)
#endif

void SnowTransformToSegment(SnowTrackWork* work, s16 segment) { SnowEnterSegment(work, segment); }

#define SNOW_IS_NEAR(v) (abs((v).vx - local->vx) <= reach && abs((v).vz - local->vz) <= reach)
#define SNOW_PACK_XZ(v) ((v)->vx << 16 | (u16)(v)->vz)

// Returns the polygon under a point, or -1.
s32 SnowFindSurfacePoly(SVECTOR* local, SnowTile* tile, SnowTrackWork* work) {
    s32 i;
    s32 point;
    s32 a, b, c;
    s16 reach;
    SVECTOR* vert;

    reach = tile->verts[6].pad;
    point = (u16)local->vx << 16 | (u16)local->vz;
    for (i = SNOW_TILE_POLYS - 1; i != -1; i--) {
        if (!SNOW_IS_NEAR(tile->verts[tile->polys.bytes[i][0]])) {
            continue;
        }
        if (!SNOW_IS_NEAR(tile->verts[tile->polys.bytes[i][1]])) {
            continue;
        }
        if (!SNOW_IS_NEAR(tile->verts[tile->polys.bytes[i][2]])) {
            continue;
        }
        work->triangle.word = tile->polys.words[i];
        vert = &tile->verts[work->triangle.vertices[0]];
        a = SNOW_PACK_XZ(vert);
        vert = &tile->verts[work->triangle.vertices[2]];
        c = SNOW_PACK_XZ(vert);
        gte_ldsxy3(point, c, a);
        gte_nclip();
        gte_stopz(&work->side);
        if (work->side < 0) {
            continue;
        }
        vert = &tile->verts[work->triangle.vertices[1]];
        b = SNOW_PACK_XZ(vert);
        gte_ldsxy3(point, a, b);
        gte_nclip();
        gte_stopz(&work->side);
        if (work->side < 0) {
            continue;
        }
        gte_ldsxy3(point, b, c);
        gte_nclip();
        gte_stopz(&work->side);
        if (work->side >= 0) {
            break;
        }
    }
    return i;
}

s32 SnowStayOnTile(SnowTrackWork* work) {
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SNOW_TRACK_OUTSIDE;
    }
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowEnterNextTile(SnowTrackWork* work) {
    if (++work->segment >= work->course->segmentCount) {
#ifdef SNOW_SECOND_COURSE
        return SNOW_TRACK_END;
#else
        g_SnowGoalReady = 1;
        return SNOW_TRACK_INSIDE;
#endif
    }
    SnowEnterSegment(work, work->segment);
    if (SNOW_BEFORE_EDGE(work->local.vz)) {
        work->local.vz = 0;
    }
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SNOW_TRACK_OUTSIDE;
    }
    g_SnowSegment = work->segment;
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowEnterPreviousTile(SnowTrackWork* work) {
    if (--work->segment < 0) {
        if (work->course->previous == SNOW_NO_COURSE) {
            return SNOW_TRACK_OUTSIDE;
        }
        work->courseId = work->course->previous;
        work->course = &g_SnowCourses[work->courseId];
        work->segment = work->course->segmentCount - 1;
        SnowEnterSegment(work, work->segment);
        work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
        if (work->poly < 0) {
            return SNOW_TRACK_OUTSIDE;
        }
        g_SnowCourseId = work->courseId;
        g_SnowCourse = work->course;
    } else {
        SnowEnterSegment(work, work->segment);
        work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
        if (work->poly < 0) {
            return SNOW_TRACK_OUTSIDE;
        }
    }
    g_SnowSegment = work->segment;
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowStayOrEnterNextTile(SnowTrackWork* work) {
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SnowEnterNextTile(work);
    }
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowEnterNextCourse(SnowTrackWork* work);

inline s32 SnowEnterRightBranch(SnowTrackWork* work) {
#ifdef SNOW_SECOND_COURSE
    if (g_SnowCourses[work->course->next].closed) {
        return SNOW_TRACK_RIGHT_CLOSED;
    }
#endif
    work->courseId = work->course->next;
    return SnowEnterNextCourse(work);
}

s32 SnowEnterNextCourse(SnowTrackWork* work) {
    work->course = &g_SnowCourses[work->courseId];
    work->segment = 0;
    SnowEnterSegment(work, 0);
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SNOW_TRACK_OUTSIDE;
    }
    g_SnowCourseId = work->courseId;
    g_SnowSegment = work->segment;
    g_SnowPolyIdx = work->poly;
    g_SnowCourse = work->course;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

inline s32 SnowEnterLeftBranch(SnowTrackWork* work) {
#ifdef SNOW_SECOND_COURSE
    if (g_SnowCourses[work->course->nextBranch].closed) {
        return SNOW_TRACK_LEFT_CLOSED;
    }
#endif
    work->courseId = work->course->nextBranch;
    return SnowEnterNextCourse(work);
}

s32 SnowStayOrEnterRightBranch(SnowTrackWork* work) {
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SnowEnterRightBranch(work);
    }
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowStayOrEnterLeftBranch(SnowTrackWork* work) {
    work->poly = SnowFindSurfacePoly(&work->local, work->tile, work);
    if (work->poly < 0) {
        return SnowEnterLeftBranch(work);
    }
    g_SnowPolyIdx = work->poly;
    g_SnowSurfaceType = work->triangle.vertices[SNOW_POLY_SURFACE];
    return SNOW_TRACK_INSIDE;
}

s32 SnowLeaveTrack(SnowTrackWork* work) { return SNOW_TRACK_OUTSIDE; }

// Bounces the rider off the side of the course. One who is slow or pushes just stops, except at the goal of the first
// game. The original passes both positions as well, but nothing reads them.
#ifdef SNOW_SECOND_COURSE
void SnowHitTrackSide(SnowTrackWork* work, VECTOR* position, VECTOR* previous) {
    s32 impact;

    if (g_SnowRider.state.bytes[0] == SNOW_STATE_PUSH || g_SnowRider.speed < 0x80) {
        g_SnowRider.velocity.vx = 0;
        g_SnowRider.velocity.vz = 0;
    } else {
        impact = SnowTurnFromSide(work);
        if (impact > 0x800) {
            impact = 0x1000 - impact;
        }
        SnowHandleCollision(&g_SnowRider, impact);
    }
}
#else
void SnowHitTrackSide(SnowTrackWork* work, VECTOR* position, VECTOR* previous) {
    s32 impact;

    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_GOAL) {
        SnowTurnFromSide(work);
        return;
    }
    if (g_SnowRider.state.bytes[0] != SNOW_STATE_PUSH) {
        if (work->result >= SNOW_TRACK_RIGHT_WALL) {
            if (g_SnowRider.speed > 0x80) {
                impact = (g_SnowTrackYaw + (work->result == SNOW_TRACK_RIGHT_WALL ? 0x200 : -0x200)) & 0x7FF;
                SnowHandleCollision(&g_SnowRider, impact);
                return;
            }
        } else if (g_SnowRider.speed > 0x80) {
            impact = SnowTurnFromSide(work);
            if (impact > 0x800) {
                impact = 0x1000 - impact;
            }
            SnowHandleCollision(&g_SnowRider, impact);
            return;
        }
    }
    g_SnowRider.velocity.vx = 0;
    g_SnowRider.velocity.vz = 0;
}
#endif

// Mirrors the velocity at the side of the course, or at a line across it where the way is closed, and returns the turn.
s32 SnowTurnFromSide(SnowTrackWork* work) {
    s32 angle;
    s32 turn;

    work->course = g_SnowCourse;
    work->segment = g_SnowSegment;
    work->tile = &g_SnowTiles[work->course->tiles[work->segment]];
    angle = ratan2(g_SnowRider.velocity.vx, g_SnowRider.velocity.vz) & 0xFFF;
#ifdef SNOW_SECOND_COURSE
    switch (work->result) {
    case SNOW_TRACK_OUTSIDE:
        turn = work->tile->verts[g_SnowPolyIdx / (SNOW_ROW_POLYS / 2) + 8].pad + work->course->headings[work->segment] +
               0x800;
        break;
    case SNOW_TRACK_END:
    case SNOW_TRACK_RIGHT_CLOSED:
    case SNOW_TRACK_LEFT_CLOSED:
        turn = g_SnowTrackYaw + 0x400;
        break;
    }
    turn = (0x800 - (angle - (turn & 0x7FF))) * 2 & 0xFFF;
#else
    turn = (work->tile->verts[g_SnowPolyIdx / (SNOW_ROW_POLYS / 2) + 8].pad + work->course->headings[work->segment] +
            0x800) &
           0x7FF;
    turn = (0x800 - (angle - turn)) * 2 & 0xFFF;
#endif
    SnowYawMatrix(turn, &work->mat);
    ApplyMatrixLV(&work->mat, &g_SnowRider.velocity, &g_SnowRider.velocity);
    return turn;
}

// What a zone does, in the order of the enum above. They return SNOW_TRACK_*.
s32 (*g_SnowZoneHandlers[LEAVE + 1])(SnowTrackWork* work) = {
    SnowStayOnTile,
    SnowEnterNextTile,
    SnowEnterPreviousTile,
    SnowStayOrEnterNextTile,
    SnowEnterRightBranch,
    SnowEnterLeftBranch,
    SnowStayOrEnterRightBranch,
    SnowStayOrEnterLeftBranch,
    SnowLeaveTrack,
};
