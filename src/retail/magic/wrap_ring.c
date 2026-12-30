//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "wrap_cylinder.h"
#include "model_prims.h"

WrapEntry g_MagicWrapFaces[WRAP_FACES];

// Stretches a texture once around a cylinder made of a row of quads: sorts the quads
// by their angle and hands out the width of the texture in order.
void* MagicWrapFaces(WrapWork* work, u8* vertices, WrapFaceList* list) {
    WrapFace* face;
    s32 count;
    s32 n;       // angle of a quad, then quads in a row
    s32 x, y, z; // in the last loop, y is the index of the quad
    s32 i;
    s32 j;     // in the last loop, the right edge of the quad
    s32 value; // a word on the move, then the left edge of the quad
    s32 rest;

    work->forward.vx = 0;
    work->forward.vy = 0;
    work->forward.vz = -0x1000;
    count = list->count;
    face = list->faces;
    for (i = 0; i < count; i++, face++) {
        SVECTOR* v = MODEL_VERTEX(vertices, face->v[0]);
        x = v->vx;
        y = v->vy;
        z = v->vz;
        v = MODEL_VERTEX(vertices, face->v[1]);
        x += v->vx;
        y += v->vy;
        z += v->vz;
        v = MODEL_VERTEX(vertices, face->v[2]);
        x += v->vx;
        y += v->vy;
        z += v->vz;
        v = MODEL_VERTEX(vertices, face->v[3]);
        x += v->vx;
        y += v->vy;
        z += v->vz;
        face->u0 = face->u1 = face->u2 = face->u3 = 0;
        x /= 4;
        // Only the version for two rows, wrap_cylinder.c, uses the height.
        y /= 4;
        z /= 4;
        work->direction.vx = x;
        work->direction.vy = 0;
        work->direction.vz = z;
        VectorNormal(&work->direction, &work->direction);
        n = MagicGetRotationAxis(&work->forward, &work->direction, &work->axis);
        if (work->axis.vy > 0) {
            n = 0x1000 - n;
        }
        g_MagicWrapFaces[i].angle = n;
        g_MagicWrapFaces[i].face = i;
        g_MagicWrapFaces[i].upper = 0;
    }
    n = count;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (g_MagicWrapFaces[i].angle > g_MagicWrapFaces[j].angle) {
                value = ENTRY_WORD(g_MagicWrapFaces[i]);
                ENTRY_WORD(g_MagicWrapFaces[i]) = ENTRY_WORD(g_MagicWrapFaces[j]);
                ENTRY_WORD(g_MagicWrapFaces[j]) = value;
            }
        }
    }
    j = 255;
    rest = 256 % n;
    face = list->faces;
    for (i = 0; i < n; i++) {
        y = g_MagicWrapFaces[i].face;
        if (i < n - rest) {
            value = j - 256 / n;
        } else {
            value = j - 256 / n - 1;
            if (value < 0) {
                value = 0;
            }
        }
        face[y].u0 = face[y].u1 = j;
        face[y].u2 = face[y].u3 = value;
        face[y].v0 = face[y].v2 = 0xFF;
        face[y].v1 = face[y].v3 = 0x80;
        j = value;
    }
    return face;
}
