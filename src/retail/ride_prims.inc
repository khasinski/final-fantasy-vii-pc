// The primitives of a frame. Included by jet/jet_buffer.c and highway/highway_buffer.c, see ride.h. Only the
// buffer of JET has room for lines.

// Tag every primitive of the pools with its type and length.
void RidePrimsInit(RidePrimBuffer* prims) {
    s32 i;

    for (i = 0; i < LEN(prims->f3); i++) {
        SetPolyF3(&prims->f3[i]);
    }
    for (i = 0; i < LEN(prims->f4); i++) {
        SetPolyF4(&prims->f4[i]);
    }
    for (i = 0; i < LEN(prims->g3); i++) {
        SetPolyG3(&prims->g3[i]);
    }
    for (i = 0; i < LEN(prims->g4); i++) {
        SetPolyG4(&prims->g4[i]);
    }
    for (i = 0; i < LEN(prims->ft3); i++) {
        SetPolyFT3(&prims->ft3[i]);
    }
    for (i = 0; i < LEN(prims->ft4); i++) {
        SetPolyFT4(&prims->ft4[i]);
    }
    for (i = 0; i < LEN(prims->gt3); i++) {
        SetPolyGT3(&prims->gt3[i]);
    }
    for (i = 0; i < LEN(prims->gt4); i++) {
        SetPolyGT4(&prims->gt4[i]);
    }
#ifndef RIDE_HIGHWAY
    for (i = 0; i < LEN(prims->line); i++) {
        SetLineF2(&prims->line[i]);
    }
#endif
}

void RidePrimCursorsReset(RidePrimBuffer* prims) {
    prims->f3Cursor = prims->f3;
    prims->f4Cursor = prims->f4;
    prims->g3Cursor = prims->g3;
    prims->g4Cursor = prims->g4;
    prims->ft3Cursor = prims->ft3;
    prims->ft4Cursor = prims->ft4;
    prims->gt3Cursor = prims->gt3;
    prims->gt4Cursor = prims->gt4;
#ifndef RIDE_HIGHWAY
    prims->lineCursor = prims->line;
#endif
}
