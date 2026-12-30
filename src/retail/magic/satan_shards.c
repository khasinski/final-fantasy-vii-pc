//! PSYQ=3.3 CC1=2.6.3
#include "satan_ground.h"
#include "spad_stack.h"
#include <inline_c.h>

#define MOVE_SHARD()                                                                                                   \
    work->matrix.t[0] = work->middle.vx;                                                                               \
    work->matrix.t[1] = work->middle.vy + SHARD.height;                                                                \
    work->matrix.t[2] = work->middle.vz;                                                                               \
    if (SHARD.pos.pad < frame && !g_BattlePaused) {                                                                    \
        SHARD.rotation.vx += SHARD.spinX;                                                                              \
        SHARD.rotation.vz += SHARD.spinZ;                                                                              \
        SHARD.height += SHARD.speed;                                                                                   \
        SHARD.rotation.pad++;                                                                                          \
    }

static void* AddShardsFT3(GroundWork* work, u8* pool, u16* list, s32 frame) {
    s32 count = *list;
    s32 faces = work->faces;
    s32 shift = 14 - work->otLen;
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    POLY_FT3* prim = work->prim;
    s32 depth;
    s32 code;
    s32 grey;

    for (i = 0; i < count; i++, faces++, face++) {
        if (SHARD.rotation.pad < SHARD_LIFE) {
            work->middle = SHARD.pos;
            SET_VERTEX(0, face->v0);
            SET_VERTEX(1, face->v1);
            SET_VERTEX(2, face->v2);
            MOVE_SHARD();
            RotMatrix(&SHARD.rotation, &work->matrix);
            CompMatrix(&work->view, &work->matrix, &work->matrix);
            gte_SetRotMatrix(&work->matrix);
            gte_SetTransMatrix(&work->matrix);
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setlen(prim, 7);
            PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
            PRIM_WORD(prim->u0) = face->uv0;
            if (SHARD.rotation.pad <= SHARD_FADE_START) {
                depth = 0;
                code = PRIM_POLY_FT3;
            } else {
                depth = (SHARD.rotation.pad - SHARD_FADE_START) << 9;
                code = PRIM_POLY_FT3 | PRIM_TRANS;
            }
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                SHARD.rotation.pad = SHARD_LIFE;
            } else {
                gte_nclip();
                PRIM_HALF(prim->u2) = face->uv2;
                gte_stopz(&work->opz);
                if (work->opz != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&work->otz);
                    grey = face->grey;
                    work->grey = (grey << 16) | (grey << 8) | grey;
                    gte_ldrgb(&work->grey);
                    gte_lddp(depth);
                    gte_dpcs();
                    gte_strgb(&prim->r0);
                    setcode(prim, code);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

static void* AddShardsFT4(GroundWork* work, u8* pool, u16* list, s32 frame) {
    s32 count = *(s32*)list; // the whole word, needed by the compiler; the upper half is 0
    s32 faces = work->faces;
    s32 shift = 14 - work->otLen;
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 i;
    POLY_FT4* prim = work->prim;
    s32 depth;
    s32 code;
    s32 grey;

    for (i = 0; i < count; i++, faces++, face++) {
        if (SHARD.rotation.pad < SHARD_LIFE) {
            work->middle = SHARD.pos;
            SET_VERTEX(0, face->v0);
            SET_VERTEX(1, face->v1);
            SET_VERTEX(2, face->v2);
            SET_VERTEX(3, face->v3);
            MOVE_SHARD();
            RotMatrix(&SHARD.rotation, &work->matrix);
            CompMatrix(&work->view, &work->matrix, &work->matrix);
            gte_SetRotMatrix(&work->matrix);
            gte_SetTransMatrix(&work->matrix);
            gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
            gte_rtpt();
            setlen(prim, 9);
            PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
            PRIM_WORD(prim->u0) = face->uv0;
            if (SHARD.rotation.pad <= SHARD_FADE_START) {
                depth = 0;
                code = PRIM_POLY_FT4;
            } else {
                depth = (SHARD.rotation.pad - SHARD_FADE_START) << 9;
                code = PRIM_POLY_FT4 | PRIM_TRANS;
            }
            gte_stflg(&work->flag);
            if (work->flag & GTE_CLIP_FLAGS) {
                SHARD.rotation.pad = SHARD_LIFE;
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
                    grey = face->grey;
                    work->grey = (grey << 16) | (grey << 8) | grey;
                    gte_ldrgb(&work->grey);
                    gte_lddp(depth);
                    gte_dpcs();
                    gte_strgb(&prim->r0);
                    setcode(prim, code);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

#define SHARDS_WORK GroundWork
#include "shards_add.c"
