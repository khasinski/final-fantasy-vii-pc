//! PSYQ=3.3 CC1=2.6.3
#include "wpsi.h"

#ifndef MAGIC_TRAIL_ONLY
void MagicProjectEdge(MagicTrailWork* work, SVECTOR* left, SVECTOR* right) {
    work->depth = RotTransPers(left, &work->points[0], &work->depthCue, &work->flag);
    RotTransPers(right, &work->points[1], &work->depthCue, &work->flag);
}

#ifndef MAGIC_EDGE_ONLY
#include "world_line.c"
#endif
#endif

#ifndef MAGIC_EDGE_ONLY
void MagicClearTrails(void) {
    s32 i;
    s32 j;

    for (i = 0; i < TRAIL_COUNT; i++) {
        g_MagicTrails[i].write = g_MagicTrails[i].read = g_MagicTrails[i].count = 0;
        for (j = 0; j < TRAIL_LENGTH; j++) {
            g_MagicTrails[i].points[j] = NULL;
        }
    }
}

void MagicTrailPush(MagicTrail* trail, SVECTOR* point) {
    s32 write = trail->write;
    s32 read = trail->read;
    s32 count = trail->count;

    trail->points[write] = point;
    write++;
    count++;
    if (count >= TRAIL_LENGTH) {
        count = TRAIL_LENGTH;
    }
    if (write >= TRAIL_LENGTH) {
        write = 0;
    }
    if (write == read) {
        read++;
        count--;
        if (count < 0) {
            count = 0;
        }
        if (read >= TRAIL_LENGTH) {
            read = 0;
        }
    }
    trail->write = write;
    trail->read = read;
    trail->count = count;
}
#endif
