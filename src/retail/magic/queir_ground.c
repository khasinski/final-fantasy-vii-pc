//! PSYQ=3.3 CC1=2.6.3
#include "queir.h"
#include "spad_stack.h"
#include <inline_c.h>

// A shard goes when the frame is past (distance from the middle)^2 / BOWL_STEP: inner ones first and mostly faster.
// At 28, which is 2052 from the middle, the speed would be 0, but the outermost shards of the model only have 22.
#define BOWL_STEP 150416

#define SHARD g_MagicShards[faces]

#define SET_SHARD()                                                                                                    \
    SHARD.pos.vy = y;                                                                                                  \
    y = (x * x + z * z) / step;                                                                                        \
    SHARD.pos.vx = x;                                                                                                  \
    SHARD.pos.vz = z;                                                                                                  \
    SHARD.pos.pad = y;                                                                                                 \
    SHARD.rotation.vx = SHARD.rotation.vy = SHARD.rotation.vz = SHARD.rotation.pad = 0;                                \
    rnd = rand();                                                                                                      \
    SET_SPIN(SHARD, rnd, 16);                                                                                          \
    SHARD.speed = (28 - y) * ((rnd & 1) + 3);

static void* BreakFacesFT3(GroundWork* work, u8* pool, u16* list) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 step = BOWL_STEP;
    s32 count = *list;
    s32 faces = work->faces;
    SVECTOR* vertex;
    s32 rnd;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    for (i = 0; i < count; faces++, face++, i++) {
        FACE_MIDDLE_3(face);
        SET_SHARD();
    }
    work->faces = faces;
    return face;
}

static void* BreakFacesFT4(GroundWork* work, u8* pool, u16* list) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 step = BOWL_STEP;
    s32 count = *list;
    s32 faces = work->faces;
    SVECTOR* vertex;
    s32 rnd;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    for (i = 0; i < count; faces++, face++, i++) {
        FACE_MIDDLE_4(face);
        SET_SHARD();
    }
    work->faces = faces;
    return face;
}

void MagicBreakGround(GroundWork* work) {
    u8* pool = MODEL_POOL(work->model);
    void* list = pool + *work->model;

    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    list = BreakFacesFT3(work, pool, list);
    BreakFacesFT4(work, pool, list);
    ResetSpadStack();
}

static MATRIX* RotateShard(SVECTOR* rotation, MATRIX* matrix);

#define MOVE_SHARD()                                                                                                   \
    work->matrix.t[0] = work->middle.vx;                                                                               \
    work->matrix.t[2] = work->middle.vz;                                                                               \
    if (SHARD.pos.pad < frame) {                                                                                       \
        work->matrix.t[1] = work->middle.vy + SHARD.height;                                                            \
        if (!g_BattlePaused) {                                                                                         \
            SHARD.rotation.vx += SHARD.spinX;                                                                          \
            SHARD.rotation.vz += SHARD.spinZ;                                                                          \
            SHARD.height -= SHARD.speed;                                                                               \
            SHARD.rotation.pad++;                                                                                      \
        }                                                                                                              \
    } else {                                                                                                           \
        work->matrix.t[1] = work->middle.vy;                                                                           \
    }                                                                                                                  \
    RotateShard(&SHARD.rotation, &work->matrix)

// matrix = view * matrix, moved to where the ground is
#define SET_SHARD_MATRIX()                                                                                             \
    gte_CompMatrix(&work->view, &work->matrix, &work->matrix);                                                         \
    gte_SetRotMatrix(&work->view);                                                                                     \
    gte_ldv0(&work->pos);                                                                                              \
    gte_rtv0();                                                                                                        \
    gte_stlvnl(&work->offset);                                                                                         \
    work->matrix.t[0] += work->offset.vx;                                                                              \
    work->matrix.t[1] += work->offset.vy;                                                                              \
    work->matrix.t[2] += work->offset.vz;                                                                              \
    gte_SetRotMatrix(&work->matrix);                                                                                   \
    gte_SetTransMatrix(&work->matrix)

static void* AddShardsFT3(GroundWork* work, u8* pool, u16* list, s32 frame) {
    s32 fade = 0;
    u32 rgb = FT3_GREY;
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    s32 faces = work->faces;
    POLY_FT3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;

    for (i = 0; i < count; i++, faces++, face++) {
        if (SHARD.rotation.pad >= SHARD_FADE_START) {
            fade = (SHARD.rotation.pad - SHARD_FADE_START) * 0x060606;
            if (fade > 0x808080) {
                continue;
            }
        }
        work->middle = SHARD.pos;
        SET_VERTEX(0, face->v0);
        SET_VERTEX(1, face->v1);
        SET_VERTEX(2, face->v2);
        MOVE_SHARD();
        SET_SHARD_MATRIX();
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setPolyFT3(prim);
        if (SHARD.rotation.pad < SHARD_FADE_START) {
            PRIM_WORD(prim->r0) = rgb;
        } else {
            PRIM_WORD(prim->r0) = (rgb - fade) | FT3_CODE_TRANS;
        }
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

#include "sine_table.h" // here, because its functions stand at this place in the overlay

static MATRIX* RotateShard(SVECTOR* rotation, MATRIX* matrix) {
    s32 cx, cy, cz;
    s32 sx, sy, sz;

    cx = Cosine(rotation->vx);
    cy = Cosine(rotation->vy);
    cz = Cosine(rotation->vz);
    sx = Sine(rotation->vx);
    sy = Sine(rotation->vy);
    sz = Sine(rotation->vz);
    matrix->m[0][0] = (cz * cy) >> 12;
    matrix->m[1][0] = ((sz * cx) >> 12) - ((((cz * -sy) >> 12) * sx) >> 12);
    matrix->m[2][0] = ((sz * sx) >> 12) + ((((cz * -sy) >> 12) * cx) >> 12);
    matrix->m[0][1] = (-sz * cy) >> 12;
    matrix->m[1][1] = ((cz * cx) >> 12) + ((((sz * -sy) >> 12) * sx) >> 12);
    matrix->m[2][1] = ((cz * sx) >> 12) - ((((sz * -sy) >> 12) * cx) >> 12);
    matrix->m[0][2] = sy;
    matrix->m[1][2] = (-cy * sx) >> 12;
    matrix->m[2][2] = (cy * cx) >> 12;
    return matrix;
}

static void* AddShardsFT4(GroundWork* work, u8* pool, u16* list, s32 frame) {
    s32 fade = 0;
    u32 rgb = FT4_GREY;
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 i;
    s32 faces = work->faces;
    POLY_FT4* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;

    for (i = 0; i < count; i++, faces++, face++) {
        if (SHARD.rotation.pad >= SHARD_FADE_START) {
            fade = (SHARD.rotation.pad - SHARD_FADE_START) * 0x060606;
            if (fade > 0x808080) {
                continue;
            }
        }
        work->middle = SHARD.pos;
        SET_VERTEX(0, face->v0);
        SET_VERTEX(1, face->v1);
        SET_VERTEX(2, face->v2);
        SET_VERTEX(3, face->v3);
        MOVE_SHARD();
        SET_SHARD_MATRIX();
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setPolyFT4(prim);
        if (SHARD.rotation.pad < SHARD_FADE_START) {
            PRIM_WORD(prim->r0) = rgb;
        } else {
            PRIM_WORD(prim->r0) = (rgb - fade) | FT4_CODE_TRANS;
        }
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        PRIM_HALF(prim->u3) = face->uv3;
        gte_stopz(&work->opz);
        if (work->opz > 0) {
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
    work->faces = faces;
    work->prim = prim;
    return face;
}

#define SHARDS_WORK GroundWork
#include "shards_add.c"
