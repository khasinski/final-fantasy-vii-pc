//! PSYQ=3.6 CC1=2.6.3
#include "effect.h"
#include "view.h"

// Transform the origin onto the view ray and shift it along that ray before scaling.
// Both variants build the rotation directly in the matrix that holds the translation.
#define POSITION()                                                                                                     \
    SetRotMatrix(&g_BattleWorldView.m);                                                                                \
    SetTransMatrix(&g_BattleWorldView.m);                                                                              \
    RotTrans(pos, (VECTOR*)transform.t, &flag);                                                                        \
    if (depthBias) {                                                                                                   \
        VectorNormal((VECTOR*)transform.t, &direction);                                                                \
        transform.t[0] += (depthBias * direction.vx) >> 12;                                                            \
        transform.t[1] += (depthBias * direction.vy) >> 12;                                                            \
        transform.t[2] += (depthBias * direction.vz) >> 12;                                                            \
    }                                                                                                                  \
    RotMatrixYXZ(angles, &transform)

void MagicSetViewTransform(SVECTOR* pos, SVECTOR* angles, s16 scale, s32 depthBias) {
    MATRIX transform;
    MATRIX rotation; // Unused second matrix, as in the older view.c layout.
    VECTOR direction;
    VECTOR size;
    s32 flag;

    POSITION();
    size.vx = size.vy = size.vz = scale;
    ScaleMatrix(&transform, &size);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
}

void MagicSetViewScale(SVECTOR* pos, SVECTOR* angles, VECTOR* scale, s32 depthBias) {
    MATRIX transform;
    MATRIX rotation; // Unused second matrix, as in the older view.c layout.
    VECTOR direction;
    s32 flag;

    POSITION();
    ScaleMatrix(&transform, scale);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
}
