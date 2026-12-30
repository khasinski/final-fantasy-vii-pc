//! PSYQ=3.3 CC1=2.6.3
#include "satan_grid.h"

static void* SortFacesFT3(GroundWork* work, u8* pool, u16* list) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 count = *list;
    s32 i;
    s32 x;
    s32 z;
    s32 added;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        x = (work->vertices[0].vx + work->vertices[1].vx + work->vertices[2].vx);
        x /= 3;
        z = (work->vertices[0].vz + work->vertices[1].vz + work->vertices[2].vz);
        z /= 3;
        x += GRID_LEFT;
        z += GRID_FRONT;
        x /= GRID_SQUARE;
        z /= GRID_SQUARE;
        if (g_MagicGrid[z][x] != GRID_END) {
            g_MagicGridFaces[g_MagicGridCount].next = g_MagicGrid[z][x];
        }
        added = g_MagicGridCount;
        g_MagicGrid[z][x] = &g_MagicGridFaces[added];
        g_MagicGridFaces[added].face = (ModelFaceFT4*)face;
        g_MagicGridFaces[added].isQuad = 0;
        g_MagicGridCount = added + 1;
    }
    return face;
}

static void* SortFacesFT4(GroundWork* work, u8* pool, u16* list) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 count = *list;
    s32 i;
    s32 x;
    s32 z;
    s32 added;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        work->vertices[3] = *MODEL_VERTEX(pool, (u16)face->v3);
        x = (work->vertices[0].vx + work->vertices[1].vx + work->vertices[2].vx + work->vertices[3].vx);
        x /= 4;
        z = (work->vertices[0].vz + work->vertices[1].vz + work->vertices[2].vz + work->vertices[3].vz);
        z /= 4;
        x += GRID_LEFT;
        z += GRID_FRONT;
        x /= GRID_SQUARE;
        z /= GRID_SQUARE;
        if (g_MagicGrid[z][x] != GRID_END) {
            g_MagicGridFaces[g_MagicGridCount].next = g_MagicGrid[z][x];
        }
        added = g_MagicGridCount;
        g_MagicGrid[z][x] = &g_MagicGridFaces[added];
        g_MagicGridFaces[added].face = face;
        g_MagicGridFaces[added].isQuad = 1;
        g_MagicGridCount = added + 1;
    }
    return face;
}

void MagicSortGround(GroundWork* work) {
    s32 i;
    s32 j;
    u8* pool;
    void* list;

    g_MagicGridCount = 0;
    for (i = 0; i < GRID_ROWS; i++) {
        for (j = 0; j < GRID_COLUMNS; j++) {
            g_MagicGrid[i][j] = GRID_END;
        }
    }
    for (i = 0; i < GRID_FACES; i++) {
        g_MagicGridFaces[i].next = GRID_END;
    }
    pool = MODEL_POOL(work->model);
    list = pool + *work->model;
    list = SortFacesFT3(work, pool, list);
    SortFacesFT4(work, pool, list);
}
