//! PSYQ=3.3 CC1=2.6.3
#include "brizag.h"
#include "geometry.h"
#include "effect_prims.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

// The higher a face is, the sooner it comes loose; the later ones rise faster.
void* MagicInitRisingFaces(MagicIceWork* work, u8* vertices, s32* list) {
    MagicIceFace* face = (MagicIceFace*)(list + 1);
    s32 shard = work->shard;
    s32 count = *list;
    s32 rate = 2200 * 2200 / work->opz;
    s32 lag = work->lag;
    SVECTOR* vertex;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    for (i = 0; i < count; i++) {
        vertex = MODEL_VERTEX(vertices, face->vertices[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = MODEL_VERTEX(vertices, face->vertices[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = MODEL_VERTEX(vertices, face->vertices[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        g_MagicShards[shard].rising.center.vx = x;
        g_MagicShards[shard].rising.center.vy = y;
        g_MagicShards[shard].rising.center.vz = z;
        y += 2200;
        y = (y * y) / rate;
        g_MagicShards[shard].rising.center.pad = y;
        g_MagicShards[shard].rising.angles[0] = g_MagicShards[shard].rising.angles[1] =
            g_MagicShards[shard].rising.angles[2] = g_MagicShards[shard].rising.age = 0;
        random = rand();
        if (random & 0x800) {
            g_MagicShards[shard].rising.spinX = (random & 7) * 12;
        } else {
            g_MagicShards[shard].rising.spinX = -((random & 7) * 12);
        }
        g_MagicShards[shard].rising.height = 0;
        if (random & 0x204080) {
            g_MagicShards[shard].rising.spinZ = ((random >> 3) & 7) * 12;
        } else {
            g_MagicShards[shard].rising.spinZ = -(((random >> 3) & 7) * 12);
        }
        g_MagicShards[shard].rising.rise = -((y + lag) * ((random & 3) + 2));
        shard++;
        face++;
    }
    work->shard = shard;
    return face;
}

void MagicInitRising(MagicIceWork* work) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->shard = 0;
    SetSpadStack(SPAD_STACK);
    MagicInitRisingFaces(work, vertices, list + 2);
    ResetSpadStack();
}

// Each turns around its own centre.
void* MagicAddRisingFaces(MagicIceWork* work, u8* vertices, s32* list, s32 frame) {
    MagicIceFace* face = (MagicIceFace*)(list + 1);
    s32 i = 0;
    s32 shard = work->shard;
    POLY_G3* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 count = *list;
    s32 scale = work->scale.vx;
    s32 age = work->age;
    s32 fade;

    for (; i < count; i++, shard++, face++) {
        if (g_MagicShards[shard].rising.age < age + 7) {
            work->center = g_MagicShards[shard].rising.center;
            work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
            work->vertices[0].vx -= work->center.vx;
            work->vertices[0].vy -= work->center.vy;
            work->vertices[0].vz -= work->center.vz;
            work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
            work->vertices[1].vx -= work->center.vx;
            work->vertices[1].vy -= work->center.vy;
            work->vertices[1].vz -= work->center.vz;
            work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
            work->vertices[2].vx -= work->center.vx;
            work->vertices[2].vy -= work->center.vy;
            work->vertices[2].vz -= work->center.vz;
            work->matrix.t[0] = ((work->center.vx * scale) >> 12) + work->pos.vx;
            work->matrix.t[1] = ((work->center.vy * scale) >> 12) + work->pos.vy;
            work->matrix.t[2] = ((work->center.vz * scale) >> 12) + work->pos.vz;
            if (g_MagicShards[shard].rising.center.pad < frame) {
                work->matrix.t[1] = g_MagicShards[shard].rising.height + work->matrix.t[1];
                if (!g_BattlePaused) {
                    g_MagicShards[shard].rising.angles[0] += g_MagicShards[shard].rising.spinX;
                    g_MagicShards[shard].rising.angles[2] += g_MagicShards[shard].rising.spinZ;
                    g_MagicShards[shard].rising.height += g_MagicShards[shard].rising.rise;
                    g_MagicShards[shard].rising.age++;
                }
            }
            MagicRotateScale((SVECTOR*)g_MagicShards[shard].rising.angles, &work->matrix, &work->scale);
            gte_SetRotMatrix(&work->view);
            gte_ldclmv(&work->matrix.m[0][0]);
            gte_rtir();
            gte_stclmv(&work->matrix.m[0][0]);
            gte_ldclmv(&work->matrix.m[0][1]);
            gte_rtir();
            gte_stclmv(&work->matrix.m[0][1]);
            gte_ldclmv(&work->matrix.m[0][2]);
            gte_rtir();
            gte_stclmv(&work->matrix.m[0][2]);
            gte_SetTransMatrix(&work->view);
            gte_ldlv0(&work->matrix.t);
            gte_rt();
            gte_stlvl(&work->matrix.t);
            gte_SetRotMatrix(&work->matrix);
            gte_SetTransMatrix(&work->matrix);
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setPolyG3(prim);
            if (age >= g_MagicShards[shard].rising.age) {
                fade = 0;
            } else {
                fade = (g_MagicShards[shard].rising.age - age) * 585;
            }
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
                setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
                addPrim(&work->ot[work->otz >> shift], prim);
                prim++;
            }
        }
    }
    work->shard = shard;
    work->prim = prim;
    return face;
}

#include "rotate_scale.c" // here, because its functions stand at this place in the overlay

void* MagicAddRising(MagicIceWork* work, s32 frame) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->tpage = *list & 0xFFFF0000;
    work->shard = 0;
    SetSpadStack(SPAD_STACK);
    MagicAddRisingFaces(work, vertices, list + 2, frame);
    ResetSpadStack();
    return work->prim;
}
