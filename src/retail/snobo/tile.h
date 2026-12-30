#ifndef RETAIL_SNOW_TILE_H
#define RETAIL_SNOW_TILE_H

#include "snow.h"

// A tile of the course is a grid of 7 by 7 vertices. Its first row joins the
// last row of the previous tile.
#define SNOW_ROW 7
#define SNOW_TILE_VERTS (SNOW_ROW * SNOW_ROW)
#define SNOW_TILE_POLYS 72
#define SNOW_ROW_POLYS 12 // in a row across the course

// The spare halfword of the vertices holds what the collision code needs:
// vertices 0 to 2 the X limits between the columns of zones, 3 to 5 the Z
// limits between the rows, 6 the longest side of a polygon and 8 to 19 the
// direction of the course, two for every row of polygons: at the right side of
// the rider and at the left one. Left and right are those of the rider.
enum {
    SNOW_TILE_STRAIGHT,
    SNOW_TILE_BEND_RIGHT,
    SNOW_TILE_BEND_LEFT,
    SNOW_TILE_FORK // the last tile of a course that splits into two
};

#define SNOW_POLY_SURFACE 3

// The polygons of a tile: three vertices and at SNOW_POLY_SURFACE the kind of ground, or all four as one word.
typedef union {
    u8 bytes[SNOW_TILE_POLYS][4];
    u32 words[SNOW_TILE_POLYS];
} SnowTilePolys;

typedef struct {
    /* 0x000 */ s16 kind; // SNOW_TILE_*
    /* 0x002 */ s16 slope;
    /* 0x004 */ s16 curve; // radius, positive for a bend to the right
    /* 0x006 */ s16 curveAngle;
    /* 0x008 */ SVECTOR verts[SNOW_TILE_VERTS];
    /* 0x190 */ u32 colors[SNOW_TILE_VERTS];
    /* 0x254 */ SnowTilePolys polys;
} SnowTile;

extern SnowTile g_SnowTiles[];
extern SnowCourse g_SnowCourses[];

// The first row of a tile takes its heights from the last row of the tile before it, except at the start of a course.
static inline SVECTOR* SnowPreviousRow(SnowTile* tile) {
    if (g_SnowSegment > 0) {
        return &g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment - 1]].verts[SNOW_TILE_VERTS - SNOW_ROW];
    }
    return tile->verts;
}

#endif
