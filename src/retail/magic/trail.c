//! PSYQ=3.3 CC1=2.6.3

#include <common.h>
#include <libgte.h>
#include "trail.h"

// Adds a point. When that takes the last free place, the oldest point is forgotten.
void MagicTrailPush(MagicTrail* trail, SVECTOR* point) {
    s32 read = trail->read;
    s32 last = trail->write;
    s32 count = trail->count;
    s32 write;
    s32 length;

    trail->previous = trail->last;
    trail->last = last;
    write = last;
    length = trail->length;
    trail->points[write++] = point;
    count++;
    if (write >= length) {
        write = 0;
    }
    if (count >= length) {
        count = length;
    }
    if (write == read) {
        read++;
        count--;
        if (read >= length) {
            read = 0;
        }
    }
    trail->write = write;
    trail->read = read;
    trail->count = count;
    trail->length = length;
}
