#ifndef RETAIL_MAGIC_TRAIL_H
#define RETAIL_MAGIC_TRAIL_H

#ifndef TRAIL_CAPACITY
#define TRAIL_CAPACITY 20
#endif

// The latest points of something that moves, in a ring. One place stays free. point_trail.h has another MagicTrail,
// whose length is fixed.
typedef struct {
    s32 write; // where the next point goes
    s32 read;  // the oldest point
    s32 count;
    s32 length;   // places in use, up to TRAIL_CAPACITY
    s32 last;     // the newest point, -1 before the first
    s32 previous; // the one before it
    SVECTOR* points[TRAIL_CAPACITY];
} MagicTrail;

void MagicTrailPush(MagicTrail* trail, SVECTOR* point);

#endif
