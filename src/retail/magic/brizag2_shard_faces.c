//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"
#include "effect_prims.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

#define LOAD_VERTEX(i)                                                                                                 \
    work->vertices[i] = *MODEL_VERTEX(vertices, face->vertices[i]);                                                    \
    work->vertices[i].vx -= work->origin.vx;                                                                           \
    work->vertices[i].vy -= work->origin.vy;                                                                           \
    work->vertices[i].vz -= work->origin.vz

// A step of its flight. It is turned about its own center.
#define MOVE_SHARD()                                                                                                   \
    work->matrix.t[0] = work->origin.vx + shard->offset.vx;                                                            \
    work->matrix.t[1] = work->origin.vy + shard->offset.vy;                                                            \
    work->matrix.t[2] = work->origin.vz + shard->offset.vz;                                                            \
    if (!g_BattlePaused) {                                                                                             \
        shard->angles.vx += shard->spin.vx;                                                                            \
        shard->angles.vz += shard->spin.vz;                                                                            \
        shard->offset.vx += shard->velocity[0];                                                                        \
        shard->offset.vy += shard->velocity[1];                                                                        \
        shard->offset.vz += shard->velocity[2];                                                                        \
        shard->velocity[1] += shard->gravity;                                                                          \
        shard->gravity += shard->gravity >> 4;                                                                         \
    }                                                                                                                  \
    RotMatrix(&shard->angles, &work->matrix);                                                                          \
    CompMatrix(&work->view, &work->matrix, &work->matrix);                                                             \
    gte_SetRotMatrix(&work->matrix);                                                                                   \
    gte_SetTransMatrix(&work->matrix)

// A face that comes too close is not drawn any more. MagicAddShards passes `depth` to its four functions like
// MagicAddIce, but only the functions of brizag2_faces.c use it.
void* MagicAddTexturedTriangleShards(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    s32 count = (u16)*list;
    s32 shift = 14 - work->otLen;
    MagicTexturedTriangle* face = (MagicTexturedTriangle*)(list + 1);
    MagicShard* shard = work->shards;
    s32 i;
    POLY_FT3* prim = work->prim;

    for (i = 0; i < count; i++, face++, shard++) {
        if (!shard->angles.pad) {
            work->origin = shard->center;
            LOAD_VERTEX(0);
            LOAD_VERTEX(1);
            LOAD_VERTEX(2);
            MOVE_SHARD();
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setlen(prim, 7);
            PRIM_WORD(prim->r0) = MODEL_GREY(PRIM_POLY_FT3 | PRIM_TRANS, 0x68);
            PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
            PRIM_WORD(prim->u0) = face->uv0;
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                shard->angles.pad = 1;
            } else {
                gte_nclip();
                PRIM_HALF(prim->u2) = face->uv2;
                gte_stopz(&work->opz);
                if (work->opz != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&work->otz);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->shards = shard;
    work->prim = prim;
    return face;
}

void* MagicAddTexturedQuadShards(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    MagicTexturedQuad* face = (MagicTexturedQuad*)(list + 1);
    MagicShard* shard = work->shards;
    s32 i;
    POLY_FT4* prim = work->prim;

    for (i = 0; i < count; i++, face++, shard++) {
        if (!shard->angles.pad) {
            work->origin = shard->center;
            LOAD_VERTEX(0);
            LOAD_VERTEX(1);
            LOAD_VERTEX(2);
            LOAD_VERTEX(3);
            MOVE_SHARD();
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setlen(prim, 9);
            PRIM_WORD(prim->r0) = MODEL_GREY(PRIM_POLY_FT4 | PRIM_TRANS, 0x68);
            PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
            PRIM_WORD(prim->u0) = face->uv0;
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                shard->angles.pad = 1;
            } else {
                gte_nclip();
                PRIM_HALF(prim->u2) = face->uv2;
                PRIM_HALF(prim->u3) = face->uv3;
                gte_stopz(&work->opz);
                if (work->opz != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&work->vertices[3]);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    gte_stotz(&work->otz);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->shards = shard;
    work->prim = prim;
    return face;
}

void* MagicAddShadedTriangleShards(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    MagicShadedTriangle* face = (MagicShadedTriangle*)(list + 1);
    MagicShard* shard = work->shards;
    s32 i;
    POLY_G3* prim = work->prim;

    for (i = 0; i < count; i++, face++, shard++) {
        if (!shard->angles.pad) {
            work->origin = shard->center;
            LOAD_VERTEX(0);
            LOAD_VERTEX(1);
            LOAD_VERTEX(2);
            MOVE_SHARD();
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            PRIM_WORD(prim->r0) = face->colors[0];
            PRIM_WORD(prim->r1) = face->colors[1];
            PRIM_WORD(prim->r2) = face->colors[2];
            setlen(prim, 6);
            setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                shard->angles.pad = 1;
            } else {
                gte_nclip();
                gte_stopz(&work->opz);
                if (work->opz != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&work->otz);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->shards = shard;
    work->prim = prim;
    return face;
}

void* MagicAddShadedQuadShards(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    MagicShadedQuad* face = (MagicShadedQuad*)(list + 1);
    MagicShard* shard = work->shards;
    s32 i;
    POLY_G4* prim = work->prim;

    for (i = 0; i < count; i++, face++, shard++) {
        if (!shard->angles.pad) {
            work->origin = shard->center;
            LOAD_VERTEX(0);
            LOAD_VERTEX(1);
            LOAD_VERTEX(2);
            LOAD_VERTEX(3);
            MOVE_SHARD();
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            PRIM_WORD(prim->r0) = face->colors[0];
            PRIM_WORD(prim->r1) = face->colors[1];
            PRIM_WORD(prim->r2) = face->colors[2];
            PRIM_WORD(prim->r3) = face->colors[3];
            setlen(prim, 8);
            setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                shard->angles.pad = 1;
            } else {
                gte_nclip();
                gte_stopz(&work->opz);
                if (work->opz != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&work->vertices[3]);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    gte_stotz(&work->otz);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->shards = shard;
    work->prim = prim;
    return face;
}

void* MagicAddShards(MagicIceWork* work, s32 depth) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->tpage = *list & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    list = MagicAddTexturedTriangleShards(work, vertices, list, depth);
    list = MagicAddTexturedQuadShards(work, vertices, list, depth);
    list = MagicAddShadedTriangleShards(work, vertices, list, depth);
    MagicAddShadedQuadShards(work, vertices, list, depth);
    ResetSpadStack();
    return work->prim;
}
