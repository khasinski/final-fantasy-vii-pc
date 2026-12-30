//! PSYQ=3.3
#include "condor.h"

// How far a unit is away, in dx: of the way across and the way down only the shorter one counts when the closest unit
// is picked. An inline function gives other code.
#define CONDOR_SHORTER_WAY(dx, dy, across, down)                                                   \
    dx = across;                                                                                   \
    if (dx < 0) {                                                                                  \
        dx = -dx;                                                                                  \
    }                                                                                              \
    dy = down;                                                                                     \
    if (dy < 0) {                                                                                  \
        dy = -dy;                                                                                  \
    }                                                                                              \
    if (dx > dy) {                                                                                 \
        dx = dy;                                                                                   \
    }

// Lists the units of both sides around a point of the map and returns the closest one, -1 for none.
s16 CondorFindUnitsAt(CondorPoint* point) {
    CondorUnit* unit;
    s16 i;
    s16 best;
    s16 bestDist;
    s16 x;
    s16 y;
    s16 unitX;
    s16 unitY;
    s16 dx;
    s16 dy;

    g_CondorHitCount = 0;
    unit = g_CondorUnits;
    best = -1;
    bestDist = 0x4000;
    x = point->x;
    y = point->y;
    for (i = 0; i < CONDOR_FIGHTERS; unit++, i++) {
        if (unit->flags != 0 && unit->deadTimer == 0) {
            unitX = unit->pos.vx;
            if (unitX > x - 13 && unitX < x + 13) {
                unitY = unit->pos.vy;
                if (unitY > y - 10 && unitY < y + 14) {
                    dx = unitX - x;
                    g_CondorHits[g_CondorHitCount].index = 1; // not its number
                    g_CondorHits[g_CondorHitCount].unit = unit;
                    g_CondorHitCount++;
                    if (dx < 0) {
                        dx = -dx;
                    }
                    dy = unitY - y;
                    if (dy < 0) {
                        dy = -dy;
                    }
                    if (dx > dy) {
                        dx = dy;
                    }
                    if (dx < bestDist) {
                        bestDist = dx;
                        best = i;
                    }
                }
            }
        }
    }
    return best;
}

// Lists the units that touch this one and returns the closest one, -1 for none.
s16 CondorFindOverlaps(CondorUnit* self, s16 start, s16 end) {
    CondorUnit* other;
    s16 i;
    s16 bestDist;
    s16 best;
    s32 halfWidth;
    s16 dx;
    s16 dy;

    g_CondorHitCount = 0;
    bestDist = 0x4000;
    best = -1;
    other = &g_CondorUnits[start];
    for (i = start; i < end; i++, other++) {
        if (other->flags == 0) {
            continue;
        }
        if (other->pos.vy < self->pos.vy) {
            if (other->pos.vy < self->pos.vy - self->height) {
                continue;
            }
        } else {
            if (self->pos.vy < other->pos.vy - other->height) {
                continue;
            }
        }
        halfWidth = (other->width + self->width) >> 1;
        if (other->pos.vx < self->pos.vx) {
            if (other->pos.vx < self->pos.vx - halfWidth) {
                continue;
            }
        } else {
            if (self->pos.vx < other->pos.vx - halfWidth) {
                continue;
            }
        }
        if (other == self) {
            continue;
        }
        if (other->deadTimer != 0) {
            continue;
        }
        g_CondorHits[g_CondorHitCount].unit = other;
        g_CondorHits[g_CondorHitCount].index = i;
        g_CondorHitCount++;
        CONDOR_SHORTER_WAY(dx, dy, other->pos.vx - self->pos.vx, other->pos.vy - self->pos.vy);
        if (dx < bestDist) {
            bestDist = dx;
            best = i;
        }
    }
    return best;
}

// The same for all that is in the reach of something: its width and its height go both ways from its place.
s16 CondorFindInReach(CondorUnit* self, s16 start, s16 end) {
    CondorUnit* other;
    s16 i;
    s16 bestDist;
    s16 best;
    s32 reach;
    s16 height;
    s16 dx;
    s16 dy;

    g_CondorHitCount = 0;
    bestDist = 0x4000;
    best = -1;
    height = self->height;
    other = &g_CondorUnits[start];
    for (i = start; i < end; i++, other++) {
        if (other->flags == 0) {
            continue;
        }
        if (other->pos.vy < self->pos.vy) {
            if (other->pos.vy < self->pos.vy - height) {
                continue;
            }
        } else {
            if (self->pos.vy < other->pos.vy - height) {
                continue;
            }
        }
        reach = other->width + self->width;
        if (other->pos.vx < self->pos.vx) {
            if (other->pos.vx < self->pos.vx - reach) {
                continue;
            }
        } else {
            if (self->pos.vx < other->pos.vx - reach) {
                continue;
            }
        }
        if (other->deadTimer != 0) {
            continue;
        }
        g_CondorHits[g_CondorHitCount].unit = other;
        g_CondorHits[g_CondorHitCount].index = i;
        g_CondorHitCount++;
        CONDOR_SHORTER_WAY(dx, dy, other->pos.vx - self->pos.vx, other->pos.vy - self->pos.vy);
        if (dx < bestDist) {
            bestDist = dx;
            best = i;
        }
    }
    return best;
}

// Counts the units in the way of a new soldier, which takes a place of 28 by 22 whatever its kind is.
void CondorCountOverlaps(CondorUnit* self, s16 start, s16 end) {
    CondorUnit* other;
    s32 halfWidth;
    s16 otherPos;
    s16 selfPos;
    s16 hit;
    s16 i;

    g_CondorHitCount = 0;
    other = &g_CondorUnits[start];
    for (i = start; i < end; other++, i++) {
        if (other->flags != 0) {
            halfWidth = (other->width + 28) >> 1;
            otherPos = other->pos.vx;
            selfPos = self->pos.vx;
            hit = 0;
            if (otherPos < selfPos) {
                hit = otherPos >= selfPos - halfWidth;
            } else if (selfPos >= otherPos - halfWidth) {
                hit = 1;
            }
            if (hit) {
                otherPos = other->pos.vy;
                selfPos = self->pos.vy;
                hit = 0;
                if (otherPos < selfPos) {
                    hit = otherPos >= selfPos - 22;
                } else if (selfPos >= otherPos - other->height) {
                    hit = 1;
                }
                if (hit && other != self) {
                    g_CondorHitCount++;
                }
            }
        }
    }
}

// The number of a unit if it touches this one, -1 if it does not.
s16 CondorOverlapAt(CondorUnit* self, s16 index) {
    CondorUnit* other;
    s32 halfWidth;
    s16 otherPos;
    s16 selfPos;
    s16 hit;
    s16 result;

    other = &g_CondorUnits[index];
    result = -1;
    if (other->flags != 0) {
        halfWidth = (other->width + self->width) >> 1;
        otherPos = other->pos.vx;
        selfPos = self->pos.vx;
        hit = 0;
        if (otherPos < selfPos) {
            hit = otherPos >= selfPos - halfWidth;
        } else if (selfPos >= otherPos - halfWidth) {
            hit = 1;
        }
        if (hit) {
            otherPos = other->pos.vy;
            selfPos = self->pos.vy;
            hit = 0;
            if (otherPos < selfPos) {
                hit = otherPos >= selfPos - self->height;
            } else if (selfPos >= otherPos - other->height) {
                hit = 1;
            }
            if (hit && other != self) {
                result = index;
            }
        }
    }
    return result;
}
