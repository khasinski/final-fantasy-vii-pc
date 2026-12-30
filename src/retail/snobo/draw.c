//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "draw.h"
#include "models.h"
#include "prims.h"
#include "tmd.h"
#include "yaw.h"
#include <gtemac.h>
#include <inline_o.h>

// A tile whose last row is nearer than this is drawn in triangles, a farther one in quads.
#define SNOW_NEAR_DEPTH 0x1000
#define SNOW_LAST_ROW_MIDDLE (SNOW_TILE_VERTS - SNOW_ROW + SNOW_ROW / 2)
// The first game tests only one bit, although it always passes 0.
#ifdef SNOW_SECOND_COURSE
#define SNOW_IS_CHECKERED(work) ((work)->checkered)
#else
#define SNOW_IS_CHECKERED(work) ((work)->checkered & 1)
#endif
// The colors of the tiles carry the code of a shaded triangle. This bit makes it the code of a quad.
#define SNOW_QUAD_CODE 0x08000000
#define SNOW_SIDE_TREES 6

typedef struct {
    OT_TYPE tag;
    u32 color;
    u32 xy[3];
} SnowCheckerPrim;

typedef union {
    u32 word;
    struct {
        s16 x, y;
    } pos;
    struct {
        u8 r, g, b, code;
    } rgb;
} SnowPacked;

// The two colors of the squares on every course. The upper byte is the code of a flat triangle.
// SNOBO2 only has 5 courses, so its last two rows are not used.
u32 g_SnowCheckerColors[7][2] = {
#ifdef SNOW_SECOND_COURSE
    {0x20F8E8E0, 0x20F0C8B0}, {0x20F8E8E0, 0x20F0C8B0}, {0x20E0F8E0, 0x20B0F0B0}, {0x20E0F8E0, 0x20B0F0B0},
    {0x20F8E0E0, 0x20F0C0C0}, {0x20D8F8F8, 0x20A8E8E8}, {0x20F8E0F8, 0x20F0C0F0},
#else
    {0x20F8E8E0, 0x20F0C8B0}, {0x20F8E0E0, 0x20F0C0C0}, {0x20E0F8E0, 0x20B0F0B0}, {0x20E0E0F8, 0x20B8B8F0},
    {0x20E8E8E8, 0x20C8C8C8}, {0x20D8F8F8, 0x20A8E8E8}, {0x20F8E0F8, 0x20F0C0F0},
#endif
};

// Vertices of a tile with a tree, at both sides of the course.
#ifdef SNOW_SECOND_COURSE
s16 g_SnowSideTrees[SNOW_SIDE_TREES] = {7, 13, 21, 27, 35, 41};
#else
s16 g_SnowSideTrees[SNOW_SIDE_TREES] = {0, 14, 28, 13, 27, 41};
#endif

void SnowDispatchEvent(); // takes a halfword, but the original passes the whole word

// Draws the tiles around the rider, starting some tiles further back. Where the
// course splits, the tiles of both branches are drawn.
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
void SnowDrawCourse(s32 behind, s32 count) {
#else
void SnowDrawCourse(s32 checkered, s32 behind, s32 count) {
#endif
    SnowDrawWork* work = SNOW_DRAW_WORK;
    s16 segment;
    s16 courseId;
    s16 previous;

    work->branch = 0;
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
    work->checkered = g_SnowTimeTrial & g_SnowCheckered;
#else
    work->checkered = checkered;
#endif
    work->camera = g_SnowCamMat;
    work->tilesLeft = count;
    work->tileCount = 0;
    work->riderCourse = g_SnowCourseId;
    work->riderSegment = g_SnowSegment;
    work->ot = g_SnowOt;
    work->prim = g_SnowPrim;
    work->origin.x = g_SnowViewOrigin.x;
    work->origin.y = g_SnowViewOrigin.y;
    work->origin.z = g_SnowViewOrigin.z;
    segment = g_SnowSegment - behind;
    courseId = g_SnowCourseId;
    if (segment < 0) {
        previous = g_SnowCourse->previous;
        if (previous == SNOW_NO_COURSE) {
            segment = 0;
        } else {
            segment += g_SnowCourses[previous].segmentCount;
            if (segment < 0) {
                segment = 0;
            }
            courseId = previous;
        }
    }
    work->segment = segment;
    work->courseId = courseId;
    work->course = &g_SnowCourses[courseId];
    work->point = &work->course->points[work->segment];
    SnowSetupSegMatrix(work);
    SnowTransformSegVerts(work);
    // Most probably a goto in the original too. GCC weighs registers by loop depth, and the first test of tilesLeft has
    // the registers of code outside of a loop. In an outer loop it gets those of the later test and merges with it.
drawBranch:
    SnowDrawTile(work);
    SnowNoteDrawnTile(work);
    work->branching = 0;
    while (work->tilesLeft-- > 0) {
        if (work->tile->kind == SNOW_TILE_FORK) {
            work->courseId = work->course->next;
            work->branch = work->course->nextBranch;
            work->course = &g_SnowCourses[work->courseId];
            work->segment = 0;
            work->point = work->course->points;
            work->branchTilesLeft = --work->tilesLeft;
            work->flag.newCourse = 1;
        } else {
            if (++work->segment >= work->course->segmentCount) {
                break;
            }
            work->flag.newCourse = 0;
            work->point++;
        }
        SnowSetupSegMatrix(work);
        if (work->flag.newCourse) {
            SnowTransformSegVertsStitch(work, work->stitchSxy, work->stitchSz, work->stitchColors);
        } else {
            SnowTransformSegVertsStitch(work, &work->sxy[SNOW_TILE_VERTS - SNOW_ROW],
                                        &work->u.sz[SNOW_TILE_VERTS - SNOW_ROW],
                                        &work->colors[SNOW_TILE_VERTS - SNOW_ROW]);
        }
        SnowDrawTile(work);
        SnowNoteDrawnTile(work);
    }
    if (work->branch) {
        work->courseId = work->branch;
        work->branch = 0;
        work->course = &g_SnowCourses[work->courseId];
        work->segment = 0;
        work->point = work->course->points;
        work->tilesLeft = work->branchTilesLeft;
        SnowSetupSegMatrix(work);
        // The other branch starts at the half of the split row that is on the left of the rider.
        if (!SnowTransformSegVertsStitch(work, &work->stitchSxy[SNOW_ROW - 1], &work->stitchSz[SNOW_ROW - 1],
                                         &work->stitchColors[SNOW_ROW - 1])) {
            goto drawBranch; // draw the branch course with the same loop
        }
    }
    g_SnowPrim = work->prim;
    SnowQueueTileModels(work);
    SnowTriggerSegmentEvents(work);
    SnowUpdateProps(work);
}

// Remembers the tile for its models, trees and events.
void SnowNoteDrawnTile(SnowDrawWork* work) {
    SnowDrawnTile* drawn = &g_SnowDrawnTiles[work->tileCount];

    drawn->courseId = work->courseId;
    drawn->segment = work->segment;
    drawn->tile = work->tile;
    drawn->mat = work->mat;
    work->tileCount++;
}

// Places the current tile and gives the GTE its matrix.
void SnowSetupSegMatrix(SnowDrawWork* work) {
    u16* sc;
    s32 yaw;
    s16 sinVal;
    s16 cosVal;
    MATRIX* local;
    MATRIX* world;
    MATRIX* camera;

    yaw = work->course->headings[work->segment];
    sc = g_SnowSinCos[yaw & 0xFFF];
    sinVal = sc[SNOW_SIN];
    cosVal = sc[SNOW_COS];
    work->local.m[1][1] = 0x1000;
    work->local.m[0][1] = 0;
    work->local.m[1][0] = 0;
    work->local.m[1][2] = 0;
    work->local.m[2][1] = 0;
    work->local.m[0][2] = sinVal;
    work->local.m[0][0] = cosVal;
    work->local.m[2][0] = -sinVal;
    work->local.m[2][2] = cosVal;

    work->local.t[0] = work->point->x - work->origin.x;
    work->local.t[1] = work->point->y - work->origin.y;
    work->local.t[2] = work->point->z - work->origin.z;

    camera = &work->camera;
    local = &work->local;
    gte_CompMatrix(camera, local, &work->mat);
    world = &work->mat;
    gte_SetRotMatrix(world);
    gte_SetTransMatrix(world);

    work->tile = &g_SnowTiles[work->course->tiles[work->segment]];
}

// Transforms the vertices of a tile. Its first row is the last one of the tile before it.
s32 SnowTransformSegVertsStitch(SnowDrawWork* work, u32* prevSxy, u32* prevSz, u32* prevColors) {
    u32* sxyDst;
    u32* szDst;
    u32* colorDst;
    SVECTOR* v;
    u32* colorSrc;
    s32 n;

    sxyDst = work->sxy;
    szDst = work->u.sz;
    colorDst = work->colors;
    for (n = SNOW_ROW; --n != -1;) {
        *sxyDst++ = *prevSxy++;
        *szDst++ = *prevSz++;
        *colorDst++ = *prevColors++;
    }

    v = &work->tile->verts[SNOW_ROW];
    n = SNOW_TILE_VERTS - SNOW_ROW;
    do {
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&sxyDst[0], &sxyDst[1], &sxyDst[2]);
        gte_stsz3c(szDst);
        n -= 3;
        v += 3;
        sxyDst += 3;
        szDst += 3;
    } while (n > 0);

    colorSrc = &work->tile->colors[SNOW_ROW];
    for (n = SNOW_TILE_VERTS - SNOW_ROW; --n != -1;) {
        *colorDst++ = *colorSrc++;
    }

    if (work->tile->kind == SNOW_TILE_FORK) {
        SnowSubdivideRow(work);
    }
    return 0;
}

// Draws the 72 triangles of the tile, or its 36 squares. The farthest corner decides the place in the ordering table.
void SnowDrawTile(SnowDrawWork* work) {
    s32 i;
    s32 column;
    u32* polys;

    if (!SNOW_IS_CHECKERED(work)) {
        if (work->u.sz[SNOW_LAST_ROW_MIDDLE] < SNOW_NEAR_DEPTH) {
            SnowShadedTriangle* prim = work->prim;

            s32 a, b, c;
            u32 depth;

            polys = work->tile->polys.words;
            for (i = SNOW_TILE_POLYS - 1; i != -1; i--) {
                a = *polys++;
                b = (u32)a >> 8;
                c = (u32)a >> 16;
                a &= 0xFF;
                b &= 0xFF;
                c &= 0xFF;
                gte_ldsxy3(work->sxy[a], work->sxy[b], work->sxy[c]);
                gte_nclip();
                gte_stopz(&work->facing);
                if (work->facing >= 0) {
                    depth = work->u.sz[a];
                    if (depth < work->u.sz[b]) {
                        depth = work->u.sz[b];
                    }
                    if (depth < work->u.sz[c]) {
                        depth = work->u.sz[c];
                    }
                    depth = (s32)depth >> 2;
                    if (depth - 1 < SNOW_OT_SIZE - 1) {
                        SNOW_SET_TAG(prim, 6);
                        prim->points[0].colorCode = work->colors[a];
                        prim->points[0].xy = work->sxy[a];
                        prim->points[1].colorCode = work->colors[b];
                        prim->points[1].xy = work->sxy[b];
                        prim->points[2].colorCode = work->colors[c];
                        prim->points[2].xy = work->sxy[c];
                        addPrim(&work->ot[depth], prim);
                        prim++;
                    }
                }
            }
            work->prim = prim;
        } else {
            SnowGradient* prim = work->prim;
            s32 a, b, c, d;
            u32 depth;

            a = 0;
            column = 0;
            do {
                b = a + 1;
                c = a + SNOW_ROW;
                d = a + SNOW_ROW + 1;
                gte_ldsxy3(work->sxy[a], work->sxy[b], work->sxy[c]);
                gte_nclip();
                gte_stopz(&work->facing);
                if (work->facing >= 0) {
                    depth = work->u.sz[a];
                    if (depth < work->u.sz[b]) {
                        depth = work->u.sz[b];
                    }
                    if (depth < work->u.sz[c]) {
                        depth = work->u.sz[c];
                    }
                    if (depth < work->u.sz[d]) {
                        depth = work->u.sz[d];
                    }
                    depth = (s32)depth >> 2;
                    if (depth - 1 < SNOW_OT_SIZE - 1) {
                        SNOW_SET_TAG(prim, 8);
                        prim->points[0].colorCode = work->colors[a] | SNOW_QUAD_CODE;
                        prim->points[0].xy = work->sxy[a];
                        prim->points[1].colorCode = work->colors[b];
                        prim->points[1].xy = work->sxy[b];
                        prim->points[2].colorCode = work->colors[c];
                        prim->points[2].xy = work->sxy[c];
                        prim->points[3].colorCode = work->colors[d];
                        prim->points[3].xy = work->sxy[d];
                        addPrim(&work->ot[depth], prim);
                        prim++;
                    }
                }
                column++;
                a++;
                if (column >= SNOW_ROW - 1) {
                    column = 0;
                    a++;
                }
            } while (a < SNOW_TILE_VERTS - SNOW_ROW - 1);
            work->prim = prim;
        }
    } else {
        SnowCheckerPrim* prim = work->prim;
        s32 a, b, c, d;
        u32 depth;

        work->column = 0;
        work->checkerColors[0] = g_SnowCheckerColors[work->courseId][0];
        work->checkerColors[1] = g_SnowCheckerColors[work->courseId][1];
        for (a = 0; a < SNOW_TILE_VERTS - SNOW_ROW; a++) {
            if (++work->column >= SNOW_ROW) {
                work->column = 0;
                continue;
            }
            b = a + 1;
            c = a + SNOW_ROW;
            d = a + SNOW_ROW + 1;
            depth = work->u.sz[a];
            if (depth < work->u.sz[b]) {
                depth = work->u.sz[b];
            }
            if (depth < work->u.sz[c]) {
                depth = work->u.sz[c];
            }
            if (depth < work->u.sz[d]) {
                depth = work->u.sz[d];
            }
            depth = (s32)depth >> 2;
            if (depth - 1 < SNOW_OT_SIZE - 1) {
                gte_ldsxy3(work->sxy[a], work->sxy[b], work->sxy[c]);
                gte_nclip();
                gte_stopz(&work->facing);
                if (work->facing > 0) {
                    SNOW_SET_TAG(prim, 4);
                    prim->color = work->checkerColors[a & 1];
                    prim->xy[0] = work->sxy[a];
                    prim->xy[1] = work->sxy[b];
                    prim->xy[2] = work->sxy[c];
                    addPrim(&work->ot[depth], prim);
                    prim++;
                }
                gte_ldsxy3(work->sxy[b], work->sxy[d], work->sxy[c]);
                gte_nclip();
                gte_stopz(&work->facing);
                if (work->facing > 0) {
                    SNOW_SET_TAG(prim, 4);
                    prim->color = work->checkerColors[a & 1];
                    prim->xy[0] = work->sxy[b];
                    prim->xy[1] = work->sxy[d];
                    prim->xy[2] = work->sxy[c];
                    addPrim(&work->ot[depth], prim);
                    prim++;
                }
            }
        }
        work->prim = prim;
    }
}

// Transforms the vertices of the first tile that is drawn, which has no row to take over. Only the colors of its first
// row come from the tile before it.
void SnowTransformSegVerts(SnowDrawWork* work) {
    u32* sxyDst;
    u32* szDst;
    SVECTOR* v;
    s32 n;
    s32 prevSeg;
    u32* colorSrc;
    s32 i;
    u32* colorDst;

    sxyDst = work->sxy;
    szDst = work->u.sz;
    v = work->tile->verts;
    n = SNOW_TILE_VERTS;
    do {
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&sxyDst[0], &sxyDst[1], &sxyDst[2]);
        gte_stsz3c(szDst);
        n -= 3;
        v += 3;
        sxyDst += 3;
        szDst += 3;
    } while (n > 0);

    prevSeg = work->segment - 1;
    if (prevSeg < 0) {
        u8 prevCourse = work->course->previous;
        if (prevCourse == SNOW_NO_COURSE) {
            colorSrc = work->tile->colors;
        } else {
            SnowCourse* c = &g_SnowCourses[prevCourse];
            colorSrc = &g_SnowTiles[c->tiles[c->segmentCount - 1]].colors[SNOW_TILE_VERTS - SNOW_ROW];
        }
    } else {
        colorSrc = &g_SnowTiles[work->course->tiles[prevSeg]].colors[SNOW_TILE_VERTS - SNOW_ROW];
    }

    colorDst = work->colors;
    for (i = SNOW_ROW; --i != -1;) {
        *colorDst++ = *colorSrc++;
    }
    colorSrc = &work->tile->colors[SNOW_ROW];
    for (i = SNOW_TILE_VERTS - SNOW_ROW; --i != -1;) {
        *colorDst++ = *colorSrc++;
    }

    if (work->tile->kind == SNOW_TILE_FORK) {
        SnowSubdivideRow(work);
    }
}

// Each course after a fork begins with a whole row of vertices at one half of
// the tile with the fork. Puts the last row of that tile in the stitch buffers
// and adds the points between the vertices.
void SnowSubdivideRow(SnowDrawWork* work) {
    s32 from;
    s32 to;
    u32 depth;
    u32 next;
    SnowPacked position0;
    SnowPacked position1;
    SnowPacked middle;
    SnowPacked color;
    SnowPacked color0;
    SnowPacked color1;

    to = 0;
    for (from = SNOW_TILE_VERTS - SNOW_ROW; from < SNOW_TILE_VERTS - 1; from++) {
        position0.word = work->sxy[from];
        position1.word = work->sxy[from + 1];
        work->stitchSxy[to] = position0.word;
        middle.pos.x = (u32)(position0.pos.x + position1.pos.x) >> 1;
        middle.pos.y = (u32)(position0.pos.y + position1.pos.y) >> 1;
        work->stitchSxy[to + 1] = middle.word;

        depth = work->u.sz[from];
        next = work->u.sz[from + 1];
        work->stitchSz[to] = depth;
        work->stitchSz[to + 1] = (depth + next) >> 1;

        color0.word = work->colors[from];
        color1.word = work->colors[from + 1];
        color.rgb.r = (color0.rgb.r + color1.rgb.r) >> 1;
        color.rgb.g = (color0.rgb.g + color1.rgb.g) >> 1;
        color.rgb.b = (color0.rgb.b + color1.rgb.b) >> 1;
        color.rgb.code = color0.rgb.code;
        work->stitchColors[to] = color0.word;
        work->stitchColors[to + 1] = color.word;
        to += 2;
    }
    work->stitchSxy[to] = work->sxy[from];
    work->stitchSz[to] = work->u.sz[from];
    work->stitchColors[to] = work->colors[from];
}

static inline void SnowQueueModel(MATRIX* mat, s32 model, u32 drawMode) {
    SnowTmdQueueItem* item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];

    item->mat = *mat;
    item->xformMode = SNOW_XFORM_FULL;
    item->objIdx = model;
    item->drawMode = drawMode;
    item->flags = 0;
}

// Drawn with the matrix of the model before it.
static inline void SnowQueueSubModel(s32 model) {
    SnowTmdQueueItem* item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];

    item->xformMode = SNOW_XFORM_KEEP;
    item->objIdx = model;
    item->drawMode = SNOW_DRAW_G3;
    item->flags = 0;
}

// Queues the models that belong to the drawn tiles. Tiles without any get a
// row of trees at each side.
void SnowQueueTileModels(SnowDrawWork* work) {
    SnowDrawnTile* drawn;
    SVECTOR* vert;
    SnowTmdQueueItem* item;
    u32 models;
    s32 count;
    s32 i;

    drawn = g_SnowDrawnTiles;
    count = work->tileCount;
    while (--count != -1) {
        work->mat = drawn->mat;
        models = g_SnowCourses[drawn->courseId].models[drawn->segment];
        if (models) {
            SnowQueueModel(&work->mat, models & 0xFF, SNOW_DRAW_G3);
            for (models >>= 8; models; models >>= 8) {
                SnowQueueSubModel(models & 0xFF);
            }
        } else {
            work->local.t[0] = work->mat.t[0];
            work->local.t[1] = work->mat.t[1];
            work->local.t[2] = work->mat.t[2];
            for (i = 0; i < SNOW_SIDE_TREES; i++) {
                vert = &drawn->tile->verts[g_SnowSideTrees[i]];
                work->vector.vx = vert->vx;
                work->vector.vy = vert->vy;
                work->vector.vz = vert->vz;
                gte_SetRotMatrix(&work->mat);
                gte_ldv0(&work->vector);
                gte_rtv0();
                gte_stlvnl(work->mat.t);
                work->mat.t[0] += work->local.t[0];
                work->mat.t[1] += work->local.t[1];
                work->mat.t[2] += work->local.t[2];
                // Like SnowQueueModel, which takes the address of the matrix and gives other code here.
                item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
                item->mat = work->mat;
                item->xformMode = SNOW_XFORM_FULL;
                item->objIdx = SNOW_MODEL_SIDE_TREE;
                item->drawMode = SNOW_DRAW_FT3;
                item->flags = 0;
            }
        }
        drawn++;
    }
}

// Lets every drawn segment place its props and do its work.
void SnowTriggerSegmentEvents(SnowDrawWork* work) {
    SnowDrawnTile* drawn;
    s16 count;

    drawn = g_SnowDrawnTiles;
    for (count = work->tileCount; --count != -1; drawn++) {
        SnowDispatchEvent(g_SnowCourseFirstSec[drawn->courseId] + drawn->segment);
    }
}
