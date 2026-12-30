//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// Taken for the neighbours beyond the border.
#define SUB_BORDER_Y 0x3C0
#define SUB_DEPTH_BASE 48 // the depths of the file are higher by this number

// Makes the squares of the sea floor from the depths of the file. No column stands yet.
void SubInitMapCells(void) {
    u8* src;
    SubMapCell* cell;
    s32 i;
    s32 h;
    s32 base;

    src = g_SubFloorDepths;
    cell = g_SubMapCells;
    base = g_SubSeaLevel - SUB_DEPTH_BASE;
    do {
        h = *src++ + base;
        if (h < 0) {
            h = 0;
        }
        if (h > SUB_DEPTH_STEPS) {
            h = SUB_DEPTH_STEPS;
        }
        cell->floorY = h * SUB_DEPTH_STEP;
        cell->topY = h * SUB_DEPTH_STEP;
        cell->mineY = h * SUB_DEPTH_STEP;
        cell->flags = 0;
        cell++;
    } while (cell < &g_SubMapCells[SUB_MAP_CELLS]);

    cell = g_SubMapCells;
    for (i = 0; i < SUB_MAP_CELLS; i++, cell++) {
        if (i % SUB_MAP_SIDE != SUB_MAP_SIDE - 1) {
            cell->rightY = cell[1].topY;
        } else {
            cell->rightY = SUB_BORDER_Y;
        }
        if (i & (SUB_MAP_SIDE - 1)) {
            cell->leftY = cell[-1].topY;
        } else {
            cell->leftY = SUB_BORDER_Y;
        }
        if (i / SUB_MAP_SIDE != SUB_MAP_SIDE - 1) {
            cell->downY = cell[SUB_MAP_SIDE].topY;
        } else {
            cell->downY = SUB_BORDER_Y;
        }
        if (i / SUB_MAP_SIDE != 0) {
            cell->upY = cell[-SUB_MAP_SIDE].topY;
        } else {
            cell->upY = SUB_BORDER_Y;
        }
    }
}

// Places mines at random in the lower half of the water or on a higher floor, but not near the player.
void SubPlaceMines(s16 count) {
    s32 minDepth;
    s32 pz;
    s32 px;
    s32 i;
    s32 roomLeft; // a square without a mine was found
    s32 cz;
    s32 cx;
    s32 y;
    SubMapCell* cell;

    minDepth = g_SubMinDepth / SUB_ONE;
    pz = g_SubPlayer.cell / SUB_MAP_SIDE;
    px = g_SubPlayer.cell % SUB_MAP_SIDE;

    if (count > SUB_MINES) {
        count = SUB_MINES;
    }

    while (count > 0) {
        roomLeft = 0;
        for (i = 0; i < SUB_MAP_CELLS; i++) {
            cell = &g_SubMapCells[i];
            if (cell->flags & SUB_CELL_MINE) {
                continue;
            }
            roomLeft = 1;
            cz = i / SUB_MAP_SIDE - pz;
            cx = i % SUB_MAP_SIDE - px;
            if ((u32)(cz + 2) < 5 && (u32)(cx + 2) < 5) {
                continue;
            }
            if (minDepth >= cell->floorY) {
                continue;
            }
            // About one square of 256 gets a mine in each round. The compiler needs the cast.
            if ((s16)rand() >= 127) {
                continue;
            }
            cell->flags = SUB_CELL_MINE;
            y = SUB_SEA_DEPTH - rand() * 8 / 32767 * SUB_DEPTH_STEP;
            if (y < 0) {
                y = 0;
            }
            if (cell->floorY < y) {
                y = cell->floorY;
            }
            cell->mineY = y;
            if (--count <= 0) {
                break;
            }
        }
        if (roomLeft == 0) {
            break;
        }
    }
}

// Moves the columns a step: fast up to a mine that the sonar finds, then slowly back to the floor. Counts down
// the frames of the exploding mines, which are gone at the end.
void SubUpdateColumns(void) {
    u32 i;
    s32 y;
    s32 flags;
    s32 goal;
    s32 diff;
    s32 state;
    s32 frames;
    SubMapCell* cell;
    SubMapCell* left;
    SubMapCell* right;
    SubMapCell* up;
    SubMapCell* down;

    i = 0;
    cell = g_SubMapCells;
    left = cell - 1;
    right = cell + 1;
    up = cell - SUB_MAP_SIDE;
    down = cell + SUB_MAP_SIDE;
    for (; i < SUB_MAP_CELLS; cell++, left++, right++, down++, up++, i++) {
        y = cell->topY;
        flags = cell->flags;
        goal = cell->floorY;
        if (flags & SUB_CELL_SONAR) {
            goal = cell->mineY;
        }
        if (y != goal) {
            if (y < goal) {
                if (goal - y > 2) {
                    y += 2;
                } else {
                    y++;
                }
            } else {
                diff = y - goal;
                if (diff > 4) {
                    y -= diff / 4;
                } else {
                    y--;
                }
            }
            cell->topY = y;
            if (i % SUB_MAP_SIDE != 0) {
                left->rightY = y;
            }
            if (i % SUB_MAP_SIDE != SUB_MAP_SIDE - 1) {
                right->leftY = y;
            }
            if (i / SUB_MAP_SIDE != SUB_MAP_SIDE - 1) {
                down->upY = y;
            }
            if (i / SUB_MAP_SIDE != 0) {
                up->downY = y;
            }
        } else {
            cell->flags = flags & ~SUB_CELL_SONAR;
        }
        if (cell->flags & SUB_CELL_EXPLODING) {
            frames = cell->flags & SUB_CELL_FRAMES;
            frames--;
            state = cell->flags & ~SUB_CELL_FRAMES;
            if (frames < 0) {
                frames = 0;
                state = 0;
                cell->mineY = cell->floorY;
            }
            cell->flags = state | frames;
        }
    }
}
