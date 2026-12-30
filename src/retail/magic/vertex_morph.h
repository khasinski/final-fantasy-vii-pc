#ifndef RETAIL_MAGIC_VERTEX_MORPH_H
#define RETAIL_MAGIC_VERTEX_MORPH_H

#include "effect.h"

// The way of every vertex from one shape to the other
static inline void GetShapeChange(SVECTOR* from, SVECTOR* to, SVECTOR* change, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        change[i].vx = to[i].vx - from[i].vx;
        change[i].vy = to[i].vy - from[i].vy;
        change[i].vz = to[i].vz - from[i].vz;
    }
}

void MagicGetVertexDeltas(s32* from, SVECTOR* to, SVECTOR* deltas);
void MagicMorphVertices(s32* model, SVECTOR* to, SVECTOR* deltas, s32 progress);

#endif
