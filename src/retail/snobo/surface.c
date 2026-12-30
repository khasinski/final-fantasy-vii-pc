//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include "camera.h"

s32 SnowPlaneHeight(SVECTOR* p, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2) {
    s32 dy1;
    s32 dz2;
    s32 dy2;
    s32 dz1;
    s32 termX;
    s32 dx2;
    s32 dx1;
    s32 ny;
    s32 termZ;

    dy1 = v0->vy - v1->vy;
    dz2 = v0->vz - v2->vz;
    dy2 = v0->vy - v2->vy;
    dz1 = v0->vz - v1->vz;
    termX = (dy1 * dz2 - dy2 * dz1) * (v0->vx - p->vx);

    dx2 = v0->vx - v2->vx;
    dx1 = v0->vx - v1->vx;
    ny = dz1 * dx2 - dz2 * dx1;
    termZ = (dx1 * dy2 - dx2 * dy1) * (v0->vz - p->vz);

    if (ny != 0) {
        ny = (termX + termZ) / ny;
    }
    return ny + v0->vy;
}

s32 SnowCalcCourseHeading(SVECTOR* pos, SnowTile* tile) {
    s32 curve = tile->curve;

    if (curve > 0) {
        g_SnowCurveAngle = -ratan2(pos->vz, curve + pos->vx);
    } else if (curve < 0) {
        g_SnowCurveAngle = ratan2(pos->vz, tile->verts[6].vx - pos->vx - curve);
    } else {
        g_SnowCurveAngle = 0;
    }
    return (s16)(g_SnowCourse->headings[g_SnowSegment] + g_SnowCurveAngle);
}

void SnowNormalToAngles(SVECTOR* normal, SVECTOR* angles) {
    angles->vx = ratan2(-normal->vz, normal->vy);
    angles->vy = 0;
    angles->vz = ratan2(normal->vx, normal->vy);
}

void SnowCalcSurfaceNormal(s32 segment, s32 polyIdx, SVECTOR* outNormal, SnowWork* work) {
    u8 type;
    u8* poly;
    SVECTOR* verts;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    s32 dy01;
    s32 dz01;
    s32 dy12;
    s32 dz12;
    s32 dx12;
    s32 dx01;

    if (polyIdx < 0) {
        return;
    }

    type = g_SnowCourse->tiles[segment];
    poly = g_SnowTiles[type].polys.bytes[polyIdx];
    verts = g_SnowTiles[type].verts;

    v0 = &verts[poly[0]];
    v1 = &verts[poly[1]];
    v2 = &verts[poly[2]];

    dy01 = v1->vy - v0->vy;
    dz01 = v1->vz - v0->vz;
    dy12 = v2->vy - v1->vy;
    dz12 = v2->vz - v1->vz;
    dx01 = v1->vx - v0->vx;
    dx12 = v2->vx - v1->vx;

    work->local.vx = (dz01 * dy12 - dy01 * dz12) >> 3;
    work->local.vy = (dz01 * dx12 - dx01 * dz12) >> 3;
    work->local.vz = (dy01 * dx12 - dx01 * dy12) >> 3;

    ApplyMatrixSV(&g_SnowSegmentMatrix, &work->local, outNormal);
}
