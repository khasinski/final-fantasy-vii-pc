//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "geometry.h"
#include "sine_table.h"

// Like RotMatrix and then ScaleMatrix of the SDK: each column of the rotation is multiplied by its scale.
void MagicRotateScale(SVECTOR* rotation, MATRIX* matrix, VECTOR* scale) {
    s32 cosX = Cosine(rotation->vx);
    s32 cosY = Cosine(rotation->vy);
    s32 cosZ = Cosine(rotation->vz);
    s32 sinX = Sine(rotation->vx);
    s32 sinY = Sine(rotation->vy);
    s32 sinZ = Sine(rotation->vz);
    s32 m00 = (((cosZ * cosY) >> 12) * scale->vx) >> 12;
    s32 m10 = ((((sinZ * cosX) >> 12) - ((((cosZ * -sinY) >> 12) * sinX) >> 12)) * scale->vx) >> 12;
    s32 m20 = ((((sinZ * sinX) >> 12) + ((((cosZ * -sinY) >> 12) * cosX) >> 12)) * scale->vx) >> 12;
    s32 m01 = (((-sinZ * cosY) >> 12) * scale->vy) >> 12;
    s32 m11 = ((((cosZ * cosX) >> 12) + ((((sinZ * -sinY) >> 12) * sinX) >> 12)) * scale->vy) >> 12;
    s32 m21 = ((((cosZ * sinX) >> 12) - ((((sinZ * -sinY) >> 12) * cosX) >> 12)) * scale->vy) >> 12;
    s32 m02 = (sinY * scale->vz) >> 12;
    s32 m12 = (((-cosY * sinX) >> 12) * scale->vz) >> 12;
    s32 m22 = (((cosY * cosX) >> 12) * scale->vz) >> 12;

    matrix->m[0][0] = m00;
    matrix->m[1][0] = m10;
    matrix->m[2][0] = m20;
    matrix->m[0][1] = m01;
    matrix->m[1][1] = m11;
    matrix->m[2][1] = m21;
    matrix->m[0][2] = m02;
    matrix->m[1][2] = m12;
    matrix->m[2][2] = m22;
}
