#ifndef MAGIC_SATAN_GRID_H
#define MAGIC_SATAN_GRID_H

#include "satan_ground.h"

// The faces of the ground, sorted into the squares of a grid by where their middle is,
// so that the height of the ground under a point is found without looking at them all.
#define GRID_ROWS 14
#define GRID_COLUMNS 9
#define GRID_SQUARE 512
// From the middle to the edges at -X and -Z. The face looks to -Z.
#define GRID_LEFT 2184
#define GRID_FRONT 3696
#define GRID_FACES 1042 // 2 * 521 faces of g_MagicSkullModel (440 FT3 + 81 FT4)
#define GRID_END ((GridFace*)1)

typedef struct GridFace {
    struct GridFace* next;
    ModelFaceFT4* face; // or a ModelFaceFT3
    s32 isQuad;
} GridFace;

GridFace* g_MagicGrid[GRID_ROWS][GRID_COLUMNS];
s32 g_MagicGridCount;
GridFace g_MagicGridFaces[GRID_FACES];

#endif
