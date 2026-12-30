#ifndef RETAIL_SNOW_DRAW_H
#define RETAIL_SNOW_DRAW_H

#include "tile.h"
#include <libgpu.h>

// Work area in the scratchpad while the course is drawn and then while the props move. The props find the origin, the
// camera and the matrix there.
typedef struct {
    /* 0x000 */ u8 checkered; // draw in squares of two colors instead of the shaded snow
    /* 0x001 */ u8 pad001;
    /* 0x002 */ union {
        u8 newCourse; // the last tile was the end of a course
        u8 running;   // the props move
    } flag;
    /* 0x003 */ u8 branching; // only cleared
    /* 0x004 */ s16 column;   // counts the vertices of a row of the checkered tile
    /* 0x006 */ u8 pad006[6];
    /* 0x00C */ u32 checkerColors[2];
    /* 0x014 */ s32 facing; // negative for a triangle that is seen from behind
    /* 0x018 */ SnowPoint origin;
    /* 0x024 */ s16 segment;
    /* 0x026 */ s16 courseId;
    /* 0x028 */ s16 branch; // course to draw after this one, 0 for none
    /* 0x02A */ u8 pad02A[4];
    /* 0x02E */ s16 tilesLeft;
    /* 0x030 */ s16 branchTilesLeft;
    /* 0x032 */ s16 riderCourse; // this and the next one are never read
    /* 0x034 */ s16 riderSegment;
    /* 0x036 */ s16 tileCount;
    /* 0x038 */ SnowCourse* course;
    /* 0x03C */ SnowTile* tile;
    /* 0x040 */ SnowPoint* point;
    /* 0x044 */ MATRIX mat;
    /* 0x064 */ MATRIX local;
    /* 0x084 */ MATRIX camera;
    /* 0x0A4 */ u32 colors[SNOW_TILE_VERTS];
    /* 0x168 */ u32 stitchColors[2 * SNOW_ROW - 1];
    /* 0x19C */ u32 sxy[SNOW_TILE_VERTS + 2]; // the first tile is projected in whole triples
    /* 0x268 */ u32 stitchSxy[2 * SNOW_ROW - 1];
    /* 0x29C */ union {
        u32 sz[SNOW_TILE_VERTS + 2];
        SnowPoint rider; // for the props
    } u;
    /* 0x368 */ u32 stitchSz[2 * SNOW_ROW - 1];
    /* 0x39C */ OT_TYPE* ot;
    /* 0x3A0 */ void* prim;
    /* 0x3A4 */ SVECTOR vector;
} SnowDrawWork;

// The tiles drawn in this frame, for what belongs to them.
typedef struct {
    /* 0x00 */ s16 courseId;
    /* 0x02 */ s16 segment;
    /* 0x04 */ u32 pad04;
    /* 0x08 */ SnowTile* tile;
    /* 0x0C */ MATRIX mat;
} SnowDrawnTile;

SnowDrawnTile g_SnowDrawnTiles[20];

#define SNOW_DRAW_WORK ((SnowDrawWork*)SNOW_SCRATCH)

// The scratchpad keeps one byte of the flag and a halfword of the tile count.
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
void SnowDrawCourse(s32 behind, s32 count);
#else
void SnowDrawCourse(s32 checkered, s32 behind, s32 count);
#endif

void SnowUpdateProps(SnowDrawWork* work);

// Tile projection, stitching and event dispatch in draw.c.
void SnowNoteDrawnTile(SnowDrawWork* work);
void SnowSetupSegMatrix(SnowDrawWork* work);
s32 SnowTransformSegVertsStitch(SnowDrawWork* work, u32* prevSxy, u32* prevSz, u32* prevColors);
void SnowDrawTile(SnowDrawWork* work);
void SnowTransformSegVerts(SnowDrawWork* work);
void SnowSubdivideRow(SnowDrawWork* work);
void SnowQueueTileModels(SnowDrawWork* work);
void SnowTriggerSegmentEvents(SnowDrawWork* work);

#endif
