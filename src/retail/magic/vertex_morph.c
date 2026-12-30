//! PSYQ=3.3 CC1=2.6.3
#include "vertex_morph.h"

// How far every vertex of a model is from that of another one.
void MagicGetVertexDeltas(s32* from, SVECTOR* to, SVECTOR* deltas) {
    s32 count = MODEL_VERTEX_COUNT(from);
    s32 i;
    SVECTOR* vertex = MODEL_VERTICES(from);

    for (i = 0; i < count; i++) {
        deltas->vx = vertex->vx - to->vx;
        deltas->vy = vertex->vy - to->vy;
        deltas->vz = vertex->vz - to->vz;
        vertex++;
        to++;
        deltas++;
    }
}

// Writes the shape between the two into the model: a progress of 0 is the one it had when the deltas were taken,
// 0x1000 the other one.
void MagicMorphVertices(s32* model, SVECTOR* to, SVECTOR* deltas, s32 progress) {
    s32 count = MODEL_VERTEX_COUNT(model);
    s32 i;
    SVECTOR* vertex = MODEL_VERTICES(model);

    progress = 0x1000 - progress;
    for (i = 0; i < count; i++) {
        vertex->vx = to->vx + ((deltas->vx * progress) >> 12);
        vertex->vy = to->vy + ((deltas->vy * progress) >> 12);
        vertex->vz = to->vz + ((deltas->vz * progress) >> 12);
        vertex++;
        to++;
        deltas++;
    }
}
