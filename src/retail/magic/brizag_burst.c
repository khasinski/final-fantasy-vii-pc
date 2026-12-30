//! PSYQ=3.3 CC1=2.6.3
#include "brizag.h"
#include "effect_prims.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

// The first 128 faces are the inside of the ice: their normals point inwards and are turned round, so that all fly out.
void* MagicInitBurstFaces(MagicIceWork* work, u8* vertices, s32* list) {
    MagicIceFace* face = (MagicIceFace*)(list + 1);
    s32 count = *list;
    s32 shard = work->shard;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;
    s32 speed;
    s32 i;

    for (i = 0; i < count; i++) {
        a = MODEL_VERTEX(vertices, face->vertices[0]);
        b = MODEL_VERTEX(vertices, face->vertices[1]);
        c = MODEL_VERTEX(vertices, face->vertices[2]);
        work->edges[0].vx = b->vx - c->vx;
        work->edges[0].vy = b->vy - c->vy;
        work->edges[0].vz = b->vz - c->vz;
        work->edges[1].vx = a->vx - b->vx;
        work->edges[1].vy = a->vy - b->vy;
        work->edges[1].vz = a->vz - b->vz;
        OuterProduct12(&work->edges[0], &work->edges[1], &work->normal);
        VectorNormal(&work->normal, &work->normal);
        g_MagicShards[shard].burst.offset[0] = g_MagicShards[shard].burst.offset[1] =
            g_MagicShards[shard].burst.offset[2] = 0;
        if (i < 128) {
            work->normal.vx = -work->normal.vx;
            work->normal.vy = -work->normal.vy;
            work->normal.vz = -work->normal.vz;
        }
        speed = rand() % 120 + 280;
        g_MagicShards[shard].burst.velocity[0] = (speed * work->normal.vx) >> 12;
        g_MagicShards[shard].burst.velocity[1] = (speed * work->normal.vy) >> 12;
        g_MagicShards[shard].burst.velocity[2] = (speed * work->normal.vz) >> 12;
        speed = rand() % 12 + 9;
        g_MagicShards[shard].burst.drag[0] = (speed * work->normal.vx) >> 12;
        g_MagicShards[shard].burst.drag[1] = (speed * work->normal.vy) >> 12;
        g_MagicShards[shard].burst.drag[2] = (speed * work->normal.vz) >> 12;
        shard++;
        face++;
    }
    work->shard = shard;
    return face;
}

void MagicInitBurst(MagicIceWork* work) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->shard = 0;
    SetSpadStack(SPAD_STACK);
    MagicInitBurstFaces(work, vertices, list + 2);
    ResetSpadStack();
}

// Fades from frame 7 on.
void* MagicAddBurstFaces(MagicIceWork* work, u8* vertices, s32* list, s32 frame) {
    s32 shift = 14 - work->otLen;
    s32 shard = work->shard;
    s32 count = *list;
    s32 fade;
    MagicIceFace* face;
    POLY_G3* prim;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    if (frame < 7) {
        fade = 0;
    } else {
        fade = (frame - 6) << 9;
    }
    face = (MagicIceFace*)(list + 1);
    prim = work->prim;
    for (i = 0; i < count; i++, shard++, face++) {
        work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
        work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
        work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
        x = g_MagicShards[shard].burst.offset[0];
        y = g_MagicShards[shard].burst.offset[1];
        z = g_MagicShards[shard].burst.offset[2];
        if (!g_BattlePaused) {
            g_MagicShards[shard].burst.offset[0] += g_MagicShards[shard].burst.velocity[0];
            g_MagicShards[shard].burst.offset[1] += g_MagicShards[shard].burst.velocity[1];
            g_MagicShards[shard].burst.offset[2] += g_MagicShards[shard].burst.velocity[2];
            g_MagicShards[shard].burst.velocity[0] -= g_MagicShards[shard].burst.drag[0];
            g_MagicShards[shard].burst.velocity[1] -= g_MagicShards[shard].burst.drag[1];
            g_MagicShards[shard].burst.velocity[2] -= g_MagicShards[shard].burst.drag[2];
        }
        work->vertices[0].vx += x;
        work->vertices[0].vy += y;
        work->vertices[0].vz += z;
        work->vertices[1].vx += x;
        work->vertices[1].vy += y;
        work->vertices[1].vz += z;
        work->vertices[2].vx += x;
        work->vertices[2].vy += y;
        work->vertices[2].vz += z;
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->colors[0], &face->colors[1], &face->colors[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setlen(prim, 6);
            setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->shard = shard;
    work->prim = prim;
    return face;
}

void* MagicAddBurst(MagicIceWork* work, s32 frame) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->tpage = *list & 0xFFFF0000;
    work->shard = 0;
    work->matrix.m[0][0] = work->matrix.m[1][1] = work->matrix.m[2][2] = work->scale.vx;
    work->matrix.m[0][1] = work->matrix.m[0][2] = work->matrix.m[1][0] = work->matrix.m[1][2] = work->matrix.m[2][0] =
        work->matrix.m[2][1] = 0;
    work->matrix.t[0] = work->pos.vx;
    work->matrix.t[1] = work->pos.vy;
    work->matrix.t[2] = work->pos.vz;
    CompMatrix(&work->view, &work->matrix, &work->matrix);
    SetRotMatrix(&work->matrix);
    SetTransMatrix(&work->matrix);
    SetSpadStack(SPAD_STACK);
    list += 2;
    MagicAddBurstFaces(work, vertices, list, frame);
    ResetSpadStack();
    return work->prim;
}
