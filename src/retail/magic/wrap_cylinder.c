//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "wrap_cylinder.h"
#include "model_prims.h"

#define WRAP_MIDDLE -555

WrapEntry g_MagicWrapUpper[WRAP_FACES];
WrapEntry g_MagicWrapLower[WRAP_FACES];

// Stretches a texture once around a cylinder made of two rows of quads: sorts the
// quads of each row by their angle and hands out the width of the texture in order.
void* MagicWrapFaces(WrapWork* work, u8* vertices, WrapFaceList* list) {
    WrapFace* face;
    s32 count;
    s32 upper;
    s32 lower;
    s32 n;       // angle of a quad, then quads in a row
    s32 x, y, z; // in the last loop, x and y are the indices of the quads
    s32 i;
    s32 j;     // in the last loop, the right edge of the quad
    s32 value; // a word on the move, then the left edge of a quad
    s32 rest;

    work->forward.vx = 0;
    work->forward.vy = 0;
    work->forward.vz = -0x1000;
    count = list->count;
    face = list->faces;
    for (i = 0, lower = 0, upper = 0; i < count; i++, face++) {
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
        if (y < WRAP_MIDDLE) {
            g_MagicWrapUpper[upper].angle = n;
            g_MagicWrapUpper[upper].face = i;
            g_MagicWrapUpper[upper].upper = 1;
            upper++;
        } else {
            g_MagicWrapLower[lower].angle = n;
            g_MagicWrapLower[lower].face = i;
            g_MagicWrapLower[lower].upper = 0;
            lower++;
        }
    }
    n = count / 2;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (g_MagicWrapUpper[i].angle > g_MagicWrapUpper[j].angle) {
                value = ENTRY_WORD(g_MagicWrapUpper[i]);
                ENTRY_WORD(g_MagicWrapUpper[i]) = ENTRY_WORD(g_MagicWrapUpper[j]);
                ENTRY_WORD(g_MagicWrapUpper[j]) = value;
            }
            if (g_MagicWrapLower[i].angle > g_MagicWrapLower[j].angle) {
                value = ENTRY_WORD(g_MagicWrapLower[i]);
                ENTRY_WORD(g_MagicWrapLower[i]) = ENTRY_WORD(g_MagicWrapLower[j]);
                ENTRY_WORD(g_MagicWrapLower[j]) = value;
            }
        }
    }
    j = 255;
    rest = 256 % n;
    face = list->faces;
    for (i = 0; i < n; i++) {
        x = g_MagicWrapUpper[i].face;
        y = g_MagicWrapLower[i].face;
        if (i < n - rest) {
            value = j - 256 / n;
        } else {
            value = j - 256 / n - 1;
            if (value < 0) {
                value = 0;
            }
        }
        face[x].u0 = face[x].u2 = value;
        face[x].u1 = face[x].u3 = j;
        face[x].v0 = face[x].v1 = 0xC0;
        face[x].v2 = face[x].v3 = 0x80;
        face[y].u0 = face[y].u2 = j;
        face[y].u1 = face[y].u3 = value;
        face[y].v0 = face[y].v1 = 0xC0;
        face[y].v2 = face[y].v3 = 0xFF;
        j = value;
    }
    return face;
}
