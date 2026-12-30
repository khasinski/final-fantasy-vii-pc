//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "geometry.h"

// The way from b to the point at the given distance from a, on the line through both.
void MagicExtendLine(SVECTOR* a, SVECTOR* b, s32 distance, SVECTOR* out) {
    VECTOR direction;

    direction.vx = b->vx - a->vx;
    direction.vy = b->vy - a->vy;
    direction.vz = b->vz - a->vz;
    VectorNormal(&direction, &direction);
    out->vx = a->vx + (distance * direction.vx >> 12) - b->vx;
    out->vy = a->vy + (distance * direction.vy >> 12) - b->vy;
    out->vz = a->vz + (distance * direction.vz >> 12) - b->vz;
}
