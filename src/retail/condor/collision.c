//! PSYQ=3.3
#include "condor.h"

// The ways that a unit goes: one of them, or one of the first two together with one of the others.
#define CONDOR_UP 1
#define CONDOR_DOWN 2
#define CONDOR_LEFT 4
#define CONDOR_RIGHT 8

// Each of these gives 0 when the other unit stands right in that way, and else the way.
static inline s16 CondorBlockUp(s16 x, s16 y, s16 otherX, s16 otherY, s32 width, s32 height) {
    if (y > otherY && otherY == y - height) {
        if (x >= otherX) {
            if (x - width < otherX) {
                return 0;
            }
        } else {
            if (otherX - width < x) {
                return 0;
            }
        }
    }
    return CONDOR_UP;
}

static inline s16 CondorBlockDown(s16 x, s16 y, s16 otherX, s16 otherY, s32 width, s32 otherHeight) {
    if (y < otherY && y == otherY - otherHeight) {
        if (x >= otherX) {
            if (x - width < otherX) {
                return 0;
            }
        } else {
            if (otherX - width < x) {
                return 0;
            }
        }
    }
    return CONDOR_DOWN;
}

static inline s16 CondorBlockLeft(s16 x, s16 y, s16 otherX, s16 otherY, s32 width, s32 height, s32 otherHeight) {
    if (x > otherX && otherX == x - width) {
        if (y >= otherY) {
            if (y - height < otherY) {
                return 0;
            }
        } else {
            if (otherY - otherHeight < y) {
                return 0;
            }
        }
    }
    return CONDOR_LEFT;
}

static inline s16 CondorBlockRight(s16 x, s16 y, s16 otherX, s16 otherY, s32 width, s32 height, s32 otherHeight) {
    if (x < otherX && x == otherX - width) {
        if (y >= otherY) {
            if (y - height < otherY) {
                return 0;
            }
        } else {
            if (otherY - otherHeight < y) {
                return 0;
            }
        }
    }
    return CONDOR_RIGHT;
}

// The ways that stay open to a unit that goes in a direction and has another one beside it.
s16 CondorCheckCollision(CondorUnit* unit, CondorUnit* other, s16 dir) {
    s16 way;
    s16 side;
    s16 x;
    s16 y;
    s16 otherX;
    s16 otherY;
    s32 height;
    s32 otherHeight;
    s32 width;

    way = dir & (CONDOR_UP | CONDOR_DOWN);
    side = dir & (CONDOR_LEFT | CONDOR_RIGHT);
    x = unit->pos.vx;
    y = unit->pos.vy;
    otherX = other->pos.vx;
    otherY = other->pos.vy;
    height = unit->height;
    otherHeight = other->height;
    width = (u32)(unit->width + other->width) / 2;
    switch (dir) {
    case CONDOR_UP:
        way = CondorBlockUp(x, y, otherX, otherY, width, height);
        break;
    case CONDOR_DOWN:
        way = CondorBlockDown(x, y, otherX, otherY, width, otherHeight);
        break;
    case CONDOR_LEFT:
        way = CondorBlockLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case CONDOR_RIGHT:
        way = CondorBlockRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case CONDOR_UP | CONDOR_LEFT:
        way = CondorBlockUp(x, y, otherX, otherY, width, height);
        side = CondorBlockLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case CONDOR_UP | CONDOR_RIGHT:
        way = CondorBlockUp(x, y, otherX, otherY, width, height);
        side = CondorBlockRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case CONDOR_DOWN | CONDOR_LEFT:
        way = CondorBlockDown(x, y, otherX, otherY, width, otherHeight);
        side = CondorBlockLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case CONDOR_DOWN | CONDOR_RIGHT:
        way = CondorBlockDown(x, y, otherX, otherY, width, otherHeight);
        side = CondorBlockRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    }
    return way | side;
}

// Nothing calls this. Moves a unit that goes at a slant when only one of its two ways is open. A way is open if one of
// the units that it touches leaves it open. The result is 1 when it has moved a pixel, 0 when all the ways that it goes
// are open, and 0x80 when it touches none or no way is open. Once it has gone aside, it tries that way again instead of
// the 0x80.
s16 CondorResolveUnitCollision(CondorUnit* unit) {
    s16 openCount;
    s16 open;
    s16 dir;
    s16 i;

    openCount = 0;
    open = 0;
    dir = 0;
    if (unit->vel.vy != 0) {
        if (unit->vel.vy < 0) {
            dir = CONDOR_UP;
        } else {
            dir = CONDOR_DOWN;
        }
    }
    if (unit->vel.vx != 0) {
        if (unit->vel.vx < 0) {
            dir |= CONDOR_LEFT;
        } else {
            dir |= CONDOR_RIGHT;
        }
    }
    for (i = 0; i < g_CondorHitCount; i++) {
        open |= CondorCheckCollision(unit, g_CondorHits[i].unit, dir);
        if (open != 0) {
            openCount++;
        }
    }
    if (open == 0 && openCount == 0) {
        if (!(unit->flags & CONDOR_UNIT_ASIDE)) {
            return 0x80;
        }
        open = unit->asideWay;
    }
    if ((open & (CONDOR_UP | CONDOR_DOWN)) && (open & (CONDOR_LEFT | CONDOR_RIGHT))) {
        return 0;
    }
    if (dir != open) {
        i = 1;
        switch (open) {
        case CONDOR_UP:
        case CONDOR_DOWN:
            if (unit->vel.vy < 0) {
                unit->pos.vy--;
                unit->view.vy--;
            }
            if (unit->vel.vy > 0) {
                unit->pos.vy++;
                unit->view.vy++;
            }
            break;
        case CONDOR_LEFT:
        case CONDOR_RIGHT:
            if (unit->vel.vx < 0) {
                unit->pos.vx--;
                unit->view.vx--;
            }
            if (unit->vel.vx > 0) {
                unit->pos.vx++;
                unit->view.vx++;
            }
            break;
        case 0:
        default:
            i = 0;
            break;
        }
    } else {
        // GCC merges this with the return above only when it stands in the else.
        return 0;
    }
    if (i != 0) {
        unit->asideWay = open;
        unit->flags |= CONDOR_UNIT_ASIDE;
    }
    return i;
}
