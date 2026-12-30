//! PSYQ=3.3
#include "line.h"
#include "nav.h"

// The angle of the way between two points.
s16 CondorCalcDirAngle(SVECTOR* from, SVECTOR* to) {
    SVECTOR step;

    CondorStartLine(from->vx, from->vy + CONDOR_NAV_BIAS, to->vx, to->vy + CONDOR_NAV_BIAS);
    step.vx = g_CondorLineStepX;
    step.vy = g_CondorLineStepY;
    step.vz = 0;
    return CondorDirToAngle(&step);
}

// The triangles of the ground.

// Whether an angle is not between two others, on the side where they are closer.
static inline s32 CondorAngleOutside(s16 angle, s16 side, s16 otherSide) {
    s16 high;
    s16 low;

    if (side >= otherSide) {
        high = side;
        low = otherSide;
    } else {
        high = otherSide;
        low = side;
    }
    if (high - low < 0x800) {
        if (high < angle || angle < low) {
            return 1;
        }
    } else {
        if (angle < high && low < angle) {
            return 1;
        }
    }
    return 0;
}

// The result is 0 for a point in the triangle. It looks at the point from two of the corners.
s16 CondorPointOutsideTri(CondorNavTri* tri, s16 x, s16 y) {
    SVECTOR point;
    SVECTOR* corner;

    point.vx = x;
    point.vy = y;
    point.vz = 0;
    corner = &tri->corners[0];
    g_CondorPointAngle = CondorCalcDirAngle(corner, &point);
    g_CondorSideAngle0 = CondorCalcDirAngle(corner, &tri->corners[1]);
    g_CondorSideAngle1 = CondorCalcDirAngle(corner, &tri->corners[2]) + 8;
    if (CondorAngleOutside(g_CondorPointAngle, g_CondorSideAngle0, g_CondorSideAngle1)) {
        return 1;
    }
    corner = &tri->corners[1];
    g_CondorPointAngle = CondorCalcDirAngle(corner, &point);
    g_CondorSideAngle0 = CondorCalcDirAngle(corner, &tri->corners[2]);
    g_CondorSideAngle1 = CondorCalcDirAngle(corner, &tri->corners[0]);
    return CondorAngleOutside(g_CondorPointAngle, g_CondorSideAngle0, g_CondorSideAngle1);
}

// The number of the triangle where a unit is, -1 for none. The unit gets the slope of the ground.
s16 CondorFindNav(CondorUnit* unit) {
    CondorNavTri* tri;
    s16 i;
    s16 x;
    s16 y;
    s16 ox;
    s16 oy;

    tri = g_CondorNav.tris;
    x = unit->view.vx;
    y = unit->view.vy;
    ox = x + CONDOR_NAV_BIAS;
    oy = y + CONDOR_NAV_BIAS;

    for (i = 0; i < g_CondorNavTriCount; i++, tri++) {
        if (ox < tri->minX || ox > tri->maxX) {
            continue;
        }
        if (oy < tri->minY || oy > tri->maxY) {
            continue;
        }
        if (CondorPointOutsideTri(tri, x, y) == 0) {
            unit->angle.vx = tri->angleX;
            unit->angle.vz = tri->angleZ;
            return i;
        }
    }

    return -1;
}

// Looks in the neighbors of the last triangle first.
s16 CondorFindNeighborNav(CondorUnit* unit) {
    s16 res;

    res = CondorCheckNavTri(g_CondorNav.tris[unit->navTri].neighbors[0], unit->view.vx, unit->view.vy);
    if (res != -1) {
        return res;
    }
    res = CondorCheckNavTri(g_CondorNav.tris[unit->navTri].neighbors[1], unit->view.vx, unit->view.vy);
    if (res != -1) {
        return res;
    }
    res = CondorCheckNavTri(g_CondorNav.tris[unit->navTri].neighbors[2], unit->view.vx, unit->view.vy);
    if (res != -1) {
        return res;
    }
    return CondorFindNav(unit);
}

// Which side of the triangle under a unit is the edge of the ground, 0 for none.
static inline s16 CondorFindEdge(CondorNavTri* tri) {
    if (tri->neighbors[0] == -1) {
        return 1;
    }
    if (tri->neighbors[1] == -1) {
        return 2;
    }
    if (tri->neighbors[2] == -1) {
        return 3;
    }
    return 0;
}

// Turns a unit that meets the edge of the ground so that it walks along it.
s16 CondorSlideAlongEdge(CondorUnit* unit) {
    // The original stores these two on the stack and never loads them.
    SVECTOR now;
    SVECTOR before;
    CondorNavTri* tri;
    s16 edge;
    s16 side;
    s16 angle;

    tri = &g_CondorNav.tris[unit->navTri];
    setVector(&now, unit->view.vx, unit->view.vy, 0);
    setVector(&before, g_CondorPrevView.vx, g_CondorPrevView.vy, 0);
    edge = CondorFindEdge(tri);
    switch (edge) {
    case 1:
        side = CondorCalcDirAngle(&tri->corners[0], &tri->corners[1]);
        break;
    case 2:
        side = CondorCalcDirAngle(&tri->corners[1], &tri->corners[2]);
        break;
    case 3:
        side = CondorCalcDirAngle(&tri->corners[2], &tri->corners[0]);
        break;
    }
    if (edge == 0) {
        return 0;
    }
    angle = CondorDirToAngle(&unit->vel) & 0xFFF;
    angle = 0x1000 - angle;
    angle += side;
    angle = (angle + 0x400) & 0xFFF;
    if (angle >= 0x800) {
        side = ((side + 0x800) & 0xFFF) - 0x40;
    } else {
        side += 0x40;
    }
    CondorAngleToVector(side);
    unit->vel.vx = g_CondorLineStepX;
    unit->vel.vy = g_CondorLineStepY;
    return 1;
}
