#ifndef RETAIL_MAGIC_SHARDS_H
#define RETAIL_MAGIC_SHARDS_H

// A model that breaks up: every face flies on its own. For queig, queir, satan and debaria.
#include "model_prims.h"
#include <gtemac.h>

typedef struct {
    SVECTOR pos;      // the middle of the face; pad: it goes after this frame
    SVECTOR rotation; // pad: how long it has been flying
    s16 spinX;
    s16 height; // how far it has gone, along Y, in debaria along Z
    s16 spinZ;
    s16 speed;
} MagicShard;

// These set x, y, z and vertex and read pool, variables of the function. The offsets are read as u16, here and in
// SET_VERTEX: needed by the compiler.
#define FACE_SUM_3(face)                                                                                               \
    vertex = MODEL_VERTEX(pool, (u16)(face)->v0);                                                                      \
    x = vertex->vx;                                                                                                    \
    y = vertex->vy;                                                                                                    \
    z = vertex->vz;                                                                                                    \
    vertex = MODEL_VERTEX(pool, (u16)(face)->v1);                                                                      \
    x += vertex->vx;                                                                                                   \
    y += vertex->vy;                                                                                                   \
    z += vertex->vz;                                                                                                   \
    vertex = MODEL_VERTEX(pool, (u16)(face)->v2);                                                                      \
    x += vertex->vx;                                                                                                   \
    y += vertex->vy;                                                                                                   \
    z += vertex->vz

#define FACE_MIDDLE_3(face)                                                                                            \
    FACE_SUM_3(face);                                                                                                  \
    x /= 3;                                                                                                            \
    y /= 3;                                                                                                            \
    z /= 3

#define FACE_MIDDLE_4(face)                                                                                            \
    FACE_SUM_3(face);                                                                                                  \
    vertex = MODEL_VERTEX(pool, (u16)(face)->v3);                                                                      \
    x += vertex->vx;                                                                                                   \
    y += vertex->vy;                                                                                                   \
    z += vertex->vz;                                                                                                   \
    x /= 4;                                                                                                            \
    y /= 4;                                                                                                            \
    z /= 4

// The shard is still in its place; it will turn about X and Z, each by up to seven times the unit a frame.
// About Z three of four turn forwards, about X half: rand() can set two of the bits in 0x204080.
#define SET_SPIN(shard, random, unit)                                                                                  \
    if ((random) & 0x800) {                                                                                            \
        (shard).spinX = ((random) & 7) * (unit);                                                                       \
    } else {                                                                                                           \
        (shard).spinX = -(((random) & 7) * (unit));                                                                    \
    }                                                                                                                  \
    (shard).height = 0;                                                                                                \
    if ((random) & 0x204080) {                                                                                         \
        (shard).spinZ = (((random) >> 3) & 7) * (unit);                                                                \
    } else {                                                                                                           \
        (shard).spinZ = -((((random) >> 3) & 7) * (unit));                                                             \
    }

// A corner of the face relative to its middle, about which the shard turns
#define SET_VERTEX(n, offset)                                                                                          \
    work->vertices[n] = *MODEL_VERTEX(pool, (u16)(offset));                                                            \
    work->vertices[n].vx -= work->middle.vx;                                                                           \
    work->vertices[n].vy -= work->middle.vy;                                                                           \
    work->vertices[n].vz -= work->middle.vz

#endif
