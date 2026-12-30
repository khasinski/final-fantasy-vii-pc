// Drawing of the terrain and the height of its triangles, handwritten assembly in the original.
#include <host/enhancements.h>
#include <host/gte.h>
#include "world_camera.h"
#include "world_chunk.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_terrain.h"
#include "world_track.h"

#define TERRAIN_VERTICES ((SVECTOR*)PSX_SCRATCHPAD(0))
#define TERRAIN_VERTEX_COUNT 122
#define TERRAIN_PROJECTED_COUNT 126 // projected by threes
#define VERTEX_INDEX(vertex) ((vertex) & 0x7F)
#define COMMAND_NCT 0x0D80420 // light on the normals of three vertices
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SCREEN_CENTER 160     // the original compares y with it, too

// Takes the place of an SVECTOR in the scratchpad.
typedef struct {
    s16 x;
    s16 y;
    u16 z;
    u8 xOnScreen;
    u8 yOnScreen;
} TerrainPoint;
#define TERRAIN_POINTS ((TerrainPoint*)PSX_SCRATCHPAD(0))

// Copies the vertices of a chunk to the scratchpad and lowers the distant ones for the curved horizon.
void WorldTransformVertices(SVECTOR* vertices, s32 distance) {
    SVECTOR* transformed = TERRAIN_VERTICES;
    s32 i;

    // The original adjusts each vertex during the projection of the next one and so never the last.
    for (i = 0; i < TERRAIN_VERTEX_COUNT; i++) {
        s32 beyond;

        transformed[i] = vertices[i];
        gte_ldv0(&vertices[i]);
        gte_rtps();
        beyond = ((s32)Psyz_GteDataRead(19) >> 2) - distance;
        if (beyond > 0 && i < TERRAIN_VERTEX_COUNT - 1) {
            s32 side = (s16)Psyz_GteDataRead(14) - SCREEN_CENTER;
            u32 drop = ((u32)beyond >> 6) + ((u32)(side < 0 ? -side : side) >> 5);

            transformed[i].vy -= drop * drop;
        }
    }
}

// Projects the vertices in the scratchpad and marks the ones on the screen. The original leaves out the marks of the
// last three, which no triangle uses: a chunk has fewer vertices.
void WorldProjectVertices(void) {
    s32 widescreen = HostWidescreen();
    s32 i;
    s32 j;

    for (i = 0; i < TERRAIN_PROJECTED_COUNT; i += 3) {
        SVECTOR* v = &TERRAIN_VERTICES[i];

        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        for (j = 0; j < 3; j++) {
            TerrainPoint* point = &TERRAIN_POINTS[i + j];

            GteSwc2(12 + j, &point->x);
            GteSwc2(17 + j, &point->z);
            point->xOnScreen = widescreen ? (point->x >= -120 && point->x < 440) : ((u16)point->x < 320);
            point->yOnScreen = (u16)point->y < 240;
        }
    }
}

static inline s32 IsAroundCenter(s32 a, s32 b, s32 c) {
    return (a < SCREEN_CENTER || b < SCREEN_CENTER || c < SCREEN_CENTER) &&
           (a > SCREEN_CENTER || b > SCREEN_CENTER || c > SCREEN_CENTER);
}

// Adds the visible triangles of a chunk to the ordering table. Like the original it draws at least one.
void WorldDrawTriangles(WorldTriangle* triangles, WorldTriangle* end, SVECTOR* normals, POLY_GT3* prims) {
    WorldTriangle* triangle = triangles;
    POLY_GT3* prim = prims;

    do {
        s32 i0 = VERTEX_INDEX(triangle->vertices[0]);
        s32 i1 = VERTEX_INDEX(triangle->vertices[1]);
        s32 i2 = VERTEX_INDEX(triangle->vertices[2]);
        TerrainPoint* p0 = &TERRAIN_POINTS[i0];
        TerrainPoint* p1 = &TERRAIN_POINTS[i1];
        TerrainPoint* p2 = &TERRAIN_POINTS[i2];
        s32 area;
        s32 depth;
        s32 paletteOffset = 0; // darker palettes in the distance
        u32 palette;

        if (!(p0->xOnScreen | p1->xOnScreen | p2->xOnScreen) || !(p0->yOnScreen | p1->yOnScreen | p2->yOnScreen)) {
            continue;
        }
        GteLwc2(12, p0);
        GteLwc2(13, p1);
        GteLwc2(14, p2);
        gte_nclip();
        area = Psyz_GteDataRead(24);
        if (g_WorldTrackLastTriangle == triangle) {
            g_WorldTrackLastTriangle = NULL;
        }
        if (area < 0) {
            continue;
        }
        depth = MAX(p0->z, MAX(p1->z, p2->z));
        GteLwc2(6, &prim->r0);
        gte_ldv3(&normals[i0], &normals[i1], &normals[i2]);
        if (depth <= g_WorldCenterDistance && IsAroundCenter(p0->x, p1->x, p2->x) &&
            IsAroundCenter(p0->y, p1->y, p2->y)) {
            g_WorldTiltInput = 1;
        }
        GteSwc2(12, &prim->x0);
        GteSwc2(13, &prim->x1);
        GteSwc2(14, &prim->x2);
        Psyz_GteCommand(COMMAND_NCT);
        if (g_WorldPaletteDistance != 0 && depth > g_WorldPaletteDistance) {
            paletteOffset = MIN(((depth - g_WorldPaletteDistance) >> 3) & 0xFFC0, 0x3C0);
        }
        palette = g_WorldPalettes[(triangle->flags & 1) << 8 | triangle->texture];
        GteStoreH(&prim->u0, GteLoadHu(&triangle->uvs[0]));
        GteStoreH(&prim->u1, GteLoadHu(&triangle->uvs[2]));
        GteStoreH(&prim->u2, GteLoadHu(&triangle->uvs[4]));
        prim->clut = palette + paletteOffset;
        prim->tpage = palette >> 16;
        GteSwc2(20, &prim->r0);
        GteSwc2(21, &prim->r1);
        GteSwc2(22, &prim->r2);
        addPrim(&g_WorldOt[(depth >> 4) & 0x3FFF], prim);
        prim++;
    } while (++triangle < end);
}

// Positive when the point is outside of the edge from a to b, seen from above. The GTE takes 16 bits of each value.
static s32 GetSide(SVECTOR* a, SVECTOR* b, SVECTOR* point) {
    s32 edgeX = (s16)(b->vx - a->vx);
    s32 edgeZ = (s16)(b->vz - a->vz);

    return edgeZ * (s16)(point->vx - a->vx) - edgeX * (s16)(point->vz - a->vz);
}

// Tells whether a point is inside of a triangle, and the height there.
s32 WorldTriangleContains(WorldTriangle* triangle, SVECTOR* position, s32* height) {
    SVECTOR* v0 = &TERRAIN_VERTICES[VERTEX_INDEX(triangle->vertices[0])];
    SVECTOR* v1 = &TERRAIN_VERTICES[VERTEX_INDEX(triangle->vertices[1])];
    SVECTOR* v2 = &TERRAIN_VERTICES[VERTEX_INDEX(triangle->vertices[2])];
    s32 ax, ay, az, bx, by, bz;
    s32 nx, ny, nz;

    if (GetSide(v0, v1, position) > 0 || GetSide(v1, v2, position) > 0 || GetSide(v2, v0, position) > 0) {
        return 0;
    }
    ax = (s16)(v1->vx - v0->vx);
    ay = (s16)(v1->vy - v0->vy);
    az = (s16)(v1->vz - v0->vz);
    bx = (s16)(v2->vx - v0->vx);
    by = (s16)(v2->vy - v0->vy);
    bz = (s16)(v2->vz - v0->vz);
    nx = (ay * bz - az * by) >> 8;
    ny = (az * bx - ax * bz) >> 8;
    nz = (ax * by - ay * bx) >> 8;
    if (ny != 0) {
        *height = MipsDiv(ny * v0->vy + nx * (v0->vx - position->vx) + nz * (v0->vz - position->vz), ny);
    } else {
        *height = (v0->vy + v1->vy + v2->vy) / 3;
    }
    return 1;
}
