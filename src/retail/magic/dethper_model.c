//! PSYQ=3.3 CC1=2.6.3
#include "dethper.h"
#include "effect_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

#define SHARD g_MagicShards[emblem][faces]
#define FADE_START 4 // frames after the model broke

// Every face flies along its normal.
#define SET_SHARD()                                                                                                    \
    {                                                                                                                  \
        a = MODEL_VERTEX(pool, (u16)face->v0);                                                                         \
        b = MODEL_VERTEX(pool, (u16)face->v1);                                                                         \
        c = MODEL_VERTEX(pool, (u16)face->v2);                                                                         \
        work->edges[0].vx = b->vx - c->vx;                                                                             \
        work->edges[0].vy = b->vy - c->vy;                                                                             \
        work->edges[0].vz = b->vz - c->vz;                                                                             \
        work->edges[1].vx = a->vx - b->vx;                                                                             \
        work->edges[1].vy = a->vy - b->vy;                                                                             \
        work->edges[1].vz = a->vz - b->vz;                                                                             \
        SHARD.offset.vx = SHARD.offset.vy = SHARD.offset.vz = 0;                                                       \
        OuterProduct12(&work->edges[0], &work->edges[1], &work->normal);                                               \
        VectorNormal(&work->normal, &work->normal);                                                                    \
        SHARD.velocity.vx = (work->normal.vx * 384) >> 12;                                                             \
        SHARD.velocity.vy = (work->normal.vy * 384) >> 12;                                                             \
        SHARD.velocity.vz = (work->normal.vz * 384) >> 12;                                                             \
    }

#define MOVE_SHARD()                                                                                                   \
    x = SHARD.offset.vx;                                                                                               \
    y = SHARD.offset.vy;                                                                                               \
    z = SHARD.offset.vz;                                                                                               \
    if (!g_BattlePaused) {                                                                                             \
        SHARD.offset.vx += SHARD.velocity.vx;                                                                          \
        SHARD.offset.vy += SHARD.velocity.vy;                                                                          \
        SHARD.offset.vz += SHARD.velocity.vz;                                                                          \
    }

static ModelFaceFT4* BreakFacesFT3(ShatterWork* work, u8* pool, u16* list) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    s32 faces = work->faces;
    s32 emblem = work->emblem;
    s32 count = *list;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;

    for (i = 0; i < count; faces++, face++, i++) {
        SET_SHARD();
    }
    work->faces = faces;
    return (ModelFaceFT4*)face;
}

static ModelFaceG3* BreakFacesFT4(ShatterWork* work, u8* pool, u16* list) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 i;
    s32 faces = work->faces;
    s32 emblem = work->emblem;
    s32 count = *list;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;

    for (i = 0; i < count; faces++, face++, i++) {
        SET_SHARD();
    }
    work->faces = faces;
    return (ModelFaceG3*)face;
}

void MagicBreakModel(ShatterWork* work) {
    u8* pool = MODEL_POOL(work->model);
    void* list = pool + *work->model;

    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    list = BreakFacesFT3(work, pool, list);
    BreakFacesFT4(work, pool, list);
    ResetSpadStack();
}

static ModelFaceFT4* AddShardsFT3(ShatterWork* work, u8* pool, u16* list, s32 frame) {
    ModelFaceFT3* face;
    s32 faces = work->faces;
    s32 count = *list;
    s32 emblem = work->emblem;
    s32 shift = 14 - work->otLen;
    POLY_FT3* prim;
    s32 rgb;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    if (frame >= FADE_START) {
        rgb = (frame - FADE_START) * 0x0A0A0A;
        if (rgb > 0x808080) {
            rgb = 0x808080;
        }
        rgb = (0x808080 - rgb) | FT3_CODE_TRANS;
    } else {
        rgb = MODEL_GREY(PRIM_POLY_FT3 | PRIM_TRANS, 0x80);
    }
    face = (ModelFaceFT3*)(list + 2);
    prim = work->prim;
    for (i = 0; i < count; i++, faces++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        MOVE_SHARD();
        MOVE_VERTEX(0);
        MOVE_VERTEX(1);
        MOVE_VERTEX(2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setPolyFT3(prim);
        PRIM_WORD(prim->r0) = rgb;
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        gte_stopz(&work->opz);
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_avsz3();
        gte_stotz(&work->otz);
        addPrim(&work->ot[work->otz >> shift], prim);
        prim++;
    }
    work->faces = faces;
    work->prim = prim;
    return (ModelFaceFT4*)face;
}

static ModelFaceG3* AddShardsFT4(ShatterWork* work, u8* pool, u16* list, s32 frame) {
    ModelFaceFT4* face;
    s32 faces = work->faces;
    s32 count = *list;
    s32 emblem = work->emblem;
    s32 shift = 14 - work->otLen;
    POLY_FT4* prim;
    s32 rgb;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    if (frame >= FADE_START) {
        rgb = (frame - FADE_START) * 0x0A0A0A;
        if (rgb > 0x808080) {
            rgb = 0x808080;
        }
        rgb = (0x808080 - rgb) | ((PRIM_POLY_FT4 | PRIM_TRANS) << 24);
    } else {
        rgb = MODEL_GREY(PRIM_POLY_FT4 | PRIM_TRANS, 0x80);
    }
    face = (ModelFaceFT4*)(list + 2);
    prim = work->prim;
    for (i = 0; i < count; i++, faces++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        work->vertices[3] = *MODEL_VERTEX(pool, (u16)face->v3);
        MOVE_SHARD();
        MOVE_VERTEX(0);
        MOVE_VERTEX(1);
        MOVE_VERTEX(2);
        MOVE_VERTEX(3);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setPolyFT4(prim);
        PRIM_WORD(prim->r0) = rgb;
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        PRIM_HALF(prim->u3) = face->uv3;
        gte_stopz(&work->opz);
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&work->vertices[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&work->otz);
        addPrim(&work->ot[work->otz >> shift], prim);
        prim++;
    }
    work->faces = faces;
    work->prim = prim;
    return (ModelFaceG3*)face;
}

#define SHARDS_WORK ShatterWork
#include "shards_add.c"
