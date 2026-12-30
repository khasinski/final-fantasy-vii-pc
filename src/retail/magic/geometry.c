//! PSYQ=3.3 CC1=2.6.3

#include <common.h>
#include <libgte.h>
#include "geometry.h"

#define FIXED_ONE 4096

// The angle and the axis of the rotation from one unit vector to another. The cross product gives the axis and the
// sine.
s32 MagicGetRotationAxis(VECTOR* from, VECTOR* to, VECTOR* axis) {
    VECTOR unused; // the original reserves this space
    s32 dot;
    s32 angle;

    dot = (from->vx * to->vx + from->vy * to->vy + from->vz * to->vz) >> 12;
    OuterProduct12(from, to, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

// The matrix that turns by `angle` about `axis`, a unit vector (Rodrigues' rotation formula).
void MagicRotateAboutAxis(s32 angle, MATRIX* matrix, VECTOR* axis) {
    s32 sine = rsin(angle);
    s32 cosine = rcos(angle);
    s32 complement = FIXED_ONE - cosine;
    s32 x = axis->vx;
    s32 y = axis->vy;
    s32 z = axis->vz;
    s32 xx = FIXED_MUL(x, x);
    s32 yy = FIXED_MUL(y, y);
    s32 zz = FIXED_MUL(z, z);

    matrix->m[0][0] = xx + FIXED_MUL(FIXED_ONE - xx, cosine);
    matrix->m[0][1] = FIXED_MUL(FIXED_MUL(x, y), complement) - FIXED_MUL(z, sine);
    matrix->m[0][2] = FIXED_MUL(FIXED_MUL(x, z), complement) + FIXED_MUL(y, sine);
    matrix->m[1][0] = FIXED_MUL(FIXED_MUL(x, y), complement) + FIXED_MUL(z, sine);
    matrix->m[1][1] = yy + FIXED_MUL(FIXED_ONE - yy, cosine);
    matrix->m[1][2] = FIXED_MUL(FIXED_MUL(y, z), complement) - FIXED_MUL(x, sine);
    matrix->m[2][0] = FIXED_MUL(FIXED_MUL(x, z), complement) - FIXED_MUL(y, sine);
    matrix->m[2][1] = FIXED_MUL(FIXED_MUL(y, z), complement) + FIXED_MUL(x, sine);
    matrix->m[2][2] = zz + FIXED_MUL(FIXED_ONE - zz, cosine);
}

// Moves the point along the normal onto the plane through `origin`. Not used.
void MagicProjectOntoPlane(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR delta;
    s32 distance;

    delta.vx = point->vx - origin->vx;
    delta.vy = point->vy - origin->vy;
    delta.vz = point->vz - origin->vz;
    distance = (normal->vx * delta.vx + normal->vy * delta.vy + normal->vz * delta.vz) >> 12;
    point->vx -= FIXED_MUL(distance, normal->vx);
    point->vy -= FIXED_MUL(distance, normal->vy);
    point->vz -= FIXED_MUL(distance, normal->vz);
}

// How far the plane through `origin` lies above the point (negative: below it).
s16 MagicVerticalDistance(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR up;
    s32 start;
    s32 end;
    s32 slope;

    up.vx = 0;
    up.vy = -FIXED_ONE;
    up.vz = 0;
    start = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    end = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    slope = (normal->vx * up.vx + normal->vy * up.vy + normal->vz * up.vz) >> 12;
    return (end - start) / slope;
}
