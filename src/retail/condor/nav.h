#ifndef CONDOR_NAV_H
#define CONDOR_NAV_H

#include "condor.h"

// The number if the point is in the triangle, otherwise -1.
static inline s16 CondorCheckNavTri(s16 index, s16 x, s16 y) {
    s16 mapX = x + CONDOR_NAV_BIAS;
    s16 mapY = y + CONDOR_NAV_BIAS;
    CondorNavTri* tri = &g_CondorNav.tris[index];

    if (mapX < tri->minX) {
        return -1;
    }
    if (mapX > tri->maxX) {
        return -1;
    }
    if (mapY < tri->minY) {
        return -1;
    }
    if (mapY > tri->maxY) {
        return -1;
    }
    if (CondorPointOutsideTri(tri, x, y) != 0) {
        return -1;
    }
    return index;
}

// Leans a unit with the ground.
static inline void CondorStandOn(CondorUnit* unit) {
    CondorNavTri* tri;

    tri = &g_CondorNav.tris[unit->navTri];
    unit->angle.vx = tri->angleX;
    unit->angle.vz = tri->angleZ;
    unit->view.vz = g_CondorScreenDist;
}

#endif
