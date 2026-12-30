//! PSYQ=3.3 CC1=2.6.3
#include "queig.h"
#include "vertex_morph.h"

void MagicSetRockShape(SVECTOR* shape) {
    s32 i;

    for (i = 0; i < ROCK_VERTICES; i++) {
        MODEL_VERTICES(g_MagicRockModel)[i] = shape[i];
    }
}

void MagicSetRockChange(SVECTOR* from, SVECTOR* to, SVECTOR* change) {
    GetShapeChange(from, to, change, ROCK_VERTICES);
}
