//! PSYQ=3.3 CC1=2.6.3
#include "satan_grid.h"

// Used for the ends of the loops too, which are not reached: the last row and the last column are never looked at, a
// bug of the original. A few faces have their middle there.
#define CLAMP_INDEX(x, count) ((x) >= 0 ? ((x) < (count) ? (x) : (count) - 1) : 0)

// Is the point in the triangle, seen from above? On an edge counts as inside.
s32 MagicIsInside(SVECTOR* point, SVECTOR* a, SVECTOR* b, SVECTOR* c) {
    s32 ab;
    s32 bc;
    s32 ca;

    ab = (point->vx - a->vx) * (a->vz - b->vz) + (point->vz - a->vz) * (b->vx - a->vx);
    bc = (point->vx - b->vx) * (b->vz - c->vz) + (point->vz - b->vz) * (c->vx - b->vx);
    ca = (point->vx - c->vx) * (c->vz - a->vz) + (point->vz - c->vz) * (a->vx - c->vx);
    if (ab == 0) {
        ab = -1;
    }
    if (bc == 0) {
        bc = -1;
    }
    if (ca == 0) {
        ca = -1;
    }
    ab = ab & bc & ca;
    return (u32)ab >> 31;
}

// Finds the highest face of the ground under or over a point.
void MagicFindGround(GroundWork* work, SVECTOR* pos) {
    s32 best = 1;
    u8* pool;
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 left;
    s32 right;
    s32 front;
    s32 back;
    s32 inside;
    s32 height;
    GridFace* node;
    ModelFaceFT4* face;

    x = pos->vx - g_MagicGroundMatrix.t[0];
    z = pos->vz - g_MagicGroundMatrix.t[2];
    pool = MODEL_POOL(work->model);
    if (work->flags) {
        x = -x;
        z = -z;
    }
    work->point.vx = x;
    work->point.vy = pos->vy;
    work->point.vz = z;
    x += GRID_LEFT;
    z += GRID_FRONT;
    x /= GRID_SQUARE;
    z /= GRID_SQUARE;
    left = x - 1;
    right = x + 2;
    front = z - 1;
    back = z + 2;
    left = CLAMP_INDEX(left, GRID_COLUMNS);
    right = CLAMP_INDEX(right, GRID_COLUMNS);
    front = CLAMP_INDEX(front, GRID_ROWS);
    back = CLAMP_INDEX(back, GRID_ROWS);
    work->squares = 0;
    work->found = 0;
    for (i = front; i < back; i++) {
        for (j = left; j < right; j++) {
            if (g_MagicGrid[i][j] != GRID_END) {
                work->squares++;
                node = g_MagicGrid[i][j];
                for (;;) {
                    face = node->face;
                    work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
                    work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
                    work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
                    work->vertices[3] = *MODEL_VERTEX(pool, (u16)face->v3); // a triangle has none; not used then
                    inside = MagicIsInside(&work->point, &work->vertices[0], &work->vertices[1], &work->vertices[2]);
                    height = work->vertices[0].vy + work->vertices[1].vy + work->vertices[2].vy;
                    if (node->isQuad) {
                        if (!inside) {
                            inside =
                                MagicIsInside(&work->point, &work->vertices[1], &work->vertices[3], &work->vertices[2]);
                        }
                        height += work->vertices[3].vy;
                        height /= 4;
                    } else {
                        height /= 3;
                    }
                    if (inside == 1 && height < best) {
                        work->edges[0].vx = work->vertices[1].vx - work->vertices[2].vx;
                        work->edges[0].vy = work->vertices[1].vy - work->vertices[2].vy;
                        work->edges[0].vz = work->vertices[1].vz - work->vertices[2].vz;
                        work->edges[1].vx = work->vertices[0].vx - work->vertices[1].vx;
                        work->edges[1].vy = work->vertices[0].vy - work->vertices[1].vy;
                        work->edges[1].vz = work->vertices[0].vz - work->vertices[1].vz;
                        OuterProduct12(&work->edges[0], &work->edges[1], &work->normal);
                        if (work->normal.vy <= 0) {
                            VectorNormal(&work->normal, &work->normal);
                            best = height;
                            work->corner = work->vertices[0];
                            work->found++;
                            g_BattleTrianglesDrawn++; // here the faces that count as found
                        }
                    }
                    g_BattleTrianglesTested++; // the engine's counter takes these faces too
                    if (node->next == GRID_END) {
                        break;
                    }
                    node = node->next;
                }
            }
        }
    }
}
