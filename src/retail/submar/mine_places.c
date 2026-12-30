//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// Lists the middle of every mine of the map for SubDrawMines.
void SubListMines(s32 count) {
    s32 i;
    s32 found;

    for (i = 0, found = 0; i < SUB_MAP_CELLS; i++) {
        SubMapCell* cell = &g_SubMapCells[i];
        SVECTOR* place = &g_SubMinePlaces[found];

        if (cell->flags & SUB_CELL_MINE) {
            place->vx = i % SUB_MAP_SIDE * SUB_CELL_SIZE - (SUB_SEA_HALF - SUB_CELL_SIZE / 2);
            place->vy = cell->mineY - SUB_CELL_SIZE / 2;
            place->vz = SUB_SEA_HALF - SUB_CELL_SIZE / 2 - i / SUB_MAP_SIDE * SUB_CELL_SIZE;
            place->pad = i;
            found++;
            if (count < found) {
                break;
            }
        }
    }
}
