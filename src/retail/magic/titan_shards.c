//! PSYQ=3.3 CC1=2.6.3
#include "titan_shards.h"

VECTOR g_MagicShardScale;

// Finds the triangles of the model and the corners of the first one.
#define FIRST_TRIANGLE()                                                                                               \
    pool = MODEL_POOL(desc->model);                                                                                    \
    face.list = (s16*)(pool + desc->model[0]);                                                                         \
    count = *face.list++;                                                                                              \
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);                                                           \
    corners[0] = MODEL_VERTEX(pool, face.ft3->v0);                                                                     \
    corners[1] = MODEL_VERTEX(pool, face.ft3->v1);                                                                     \
    corners[2] = MODEL_VERTEX(pool, face.ft3->v2);                                                                     \
    prim = buffer

// Turns a triangle about its middle and moves it to its shard.
#define TURN_TRIANGLE()                                                                                                \
    vertices[4].vx = (corners[0]->vx + corners[1]->vx + corners[2]->vx) / 3;                                           \
    vertices[4].vy = (corners[0]->vy + corners[1]->vy + corners[2]->vy) / 3;                                           \
    vertices[4].vz = (corners[0]->vz + corners[1]->vz + corners[2]->vz) / 3;                                           \
    for (j = 0; j < 3; j++) {                                                                                          \
        vertices[j].vx = corners[j]->vx - vertices[4].vx;                                                              \
        vertices[j].vy = corners[j]->vy - vertices[4].vy;                                                              \
        vertices[j].vz = corners[j]->vz - vertices[4].vz;                                                              \
    }                                                                                                                  \
    RotMatrixYXZ(&shard->rotation, matrix);                                                                            \
    matrix->t[0] = vertices[4].vx + shard->pos.vx;                                                                     \
    matrix->t[1] = vertices[4].vy + shard->pos.vy;                                                                     \
    matrix->t[2] = vertices[4].vz + shard->pos.vz

// Projects and adds the triangle unless it is clipped or has faded out, and loads the corners of the next one.
#define ADD_TRIANGLE()                                                                                                 \
    gte_CompMatrix(view, matrix, matrix);                                                                              \
    gte_SetRotMatrix(matrix);                                                                                          \
    gte_SetTransMatrix(matrix);                                                                                        \
    gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);                                                                \
    gte_rtpt();                                                                                                        \
    if (i + 1 < count) {                                                                                               \
        corners[0] = MODEL_VERTEX(pool, face.ft3[1].v0);                                                               \
        corners[1] = MODEL_VERTEX(pool, face.ft3[1].v1);                                                               \
        corners[2] = MODEL_VERTEX(pool, face.ft3[1].v2);                                                               \
    }                                                                                                                  \
    gte_stflg(&flag);                                                                                                  \
    if (!(flag & GTE_CLIP_FLAGS) && shard->fade < SHARD_FADE_END) {                                                    \
        gte_avsz3();                                                                                                   \
        setlen(prim, 7);                                                                                    \
        gte_stotz(&otz);                                                                                               \
        addPrim(&ot[otz >> (14 - shift)], prim);                                                                       \
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);                                                                   \
        PRIM_WORD(prim->u0) = face.ft3->uv0;                                                                           \
        PRIM_HALF(prim->u1) = face.ft3->uv1;                                                                           \
        PRIM_HALF(prim->u2) = face.ft3->uv2;                                                                           \
        prim->tpage = tpage;                                                                                           \
        rgb = *(s16*)&face.ft3->grey; /* read together with attr, which must be 0 for it */                            \
        rgb = MODEL_GREY(0, rgb);                                                                                      \
        if (shard->fade < SHARD_FADE_START) {                                                                          \
            PRIM_WORD(prim->r0) = rgb | (PRIM_POLY_FT3 << 24);                                                         \
        } else {                                                                                                       \
            gte_ldrgb(&rgb);                                                                                           \
            gte_lddp(shard->fade);                                                                                     \
            gte_dpcs();                                                                                                \
            gte_strgb(&prim->r0);                                                                                      \
            setcode(prim, PRIM_POLY_FT3 | PRIM_TRANS);                                                                 \
        }                                                                                                              \
        prim++;                                                                                                        \
    }

// Draws the triangles of a model, each at its shard. A shard that comes down stays on the ground. Original bug: its
// velocity.vz is not cleared, so it slides on along z.
void* MagicAddLandingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* view,
                            MagicShard* shard) {
    s32 flag;
    s32 otz;
    s32 rgb;
    SVECTOR* vertices = SHARD_WORK->vertices;
    MATRIX* matrix = &SHARD_WORK->matrix;
    SVECTOR** corners = SHARD_WORK->corners;
    u8* pool;
    ModelFacePtr face;
    POLY_FT3* prim;
    s32 i;
    s32 j;
    s32 count;
    u16 tpage;

    FIRST_TRIANGLE();
    for (i = 0; i < count; i++) {
        TURN_TRIANGLE();
        if (matrix->t[1] > 0) {
            shard->velocity.vx = 0;
            shard->velocity.vy = 0;
            matrix->t[1] = 0;
        }
        ScaleMatrix(matrix, &g_MagicShardScale);
        ADD_TRIANGLE();
        shard++;
        face.ft3++;
    }
    return prim;
}

// Draws the textured faces of a model, each at its shard.
void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* view, MagicShard* shard) {
    s32 flag;
    s32 otz;
    s32 rgb;
    SVECTOR* vertices = SHARD_WORK->vertices;
    MATRIX* matrix = &SHARD_WORK->matrix;
    SVECTOR** corners = SHARD_WORK->corners;
    u8* pool;
    ModelFacePtr face;
    POLY_FT3* prim;
    POLY_FT4* quad;
    s32 i;
    s32 j;
    s32 count;
    u16 tpage;

    FIRST_TRIANGLE();
    for (i = 0; i < count; i++) {
        TURN_TRIANGLE();
        ADD_TRIANGLE();
        shard++;
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    corners[0] = MODEL_VERTEX(pool, face.ft4->v0);
    corners[1] = MODEL_VERTEX(pool, face.ft4->v1);
    corners[2] = MODEL_VERTEX(pool, face.ft4->v2);
    corners[3] = MODEL_VERTEX(pool, face.ft4->v3);
    quad = (POLY_FT4*)prim;
    for (i = 0; i < count; i++) {
        vertices[4].vx = (corners[0]->vx + corners[1]->vx + corners[2]->vx + corners[3]->vx) / 4;
        vertices[4].vy = (corners[0]->vy + corners[1]->vy + corners[2]->vy + corners[3]->vy) / 4;
        vertices[4].vz = (corners[0]->vz + corners[1]->vz + corners[2]->vz + corners[3]->vz) / 4;
        for (j = 0; j < 4; j++) {
            vertices[j].vx = corners[j]->vx - vertices[4].vx;
            vertices[j].vy = corners[j]->vy - vertices[4].vy;
            vertices[j].vz = corners[j]->vz - vertices[4].vz;
        }
        RotMatrixYXZ(&shard->rotation, matrix);
        matrix->t[0] = vertices[4].vx + shard->pos.vx;
        matrix->t[1] = vertices[4].vy + shard->pos.vy;
        matrix->t[2] = vertices[4].vz + shard->pos.vz;
        gte_CompMatrix(view, matrix, matrix);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);
        gte_rtpt();
        if (i + 1 < count) {
            corners[0] = MODEL_VERTEX(pool, face.ft4[1].v0);
            corners[1] = MODEL_VERTEX(pool, face.ft4[1].v1);
            corners[2] = MODEL_VERTEX(pool, face.ft4[1].v2);
            corners[3] = MODEL_VERTEX(pool, face.ft4[1].v3);
        }
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&vertices[3]);
            gte_rtps();
            gte_stsxy(&quad->x3);
            gte_avsz4();
            gte_stotz(&otz);
            setlen(quad, 9);
            addPrim(&ot[otz >> (14 - shift)], quad);
            PRIM_WORD(quad->u0) = face.ft4->uv0;
            PRIM_HALF(quad->u1) = face.ft4->uv1;
            PRIM_HALF(quad->u2) = face.ft4->uv2;
            PRIM_HALF(quad->u3) = face.ft4->uv3;
            quad->tpage = tpage;
            rgb = face.ft4->grey;
            rgb = MODEL_GREY(0, rgb);
            if (shard->fade < SHARD_FADE_START) {
                PRIM_WORD(quad->r0) = rgb | (PRIM_POLY_FT4 << 24);
            } else {
                gte_ldrgb(&rgb);
                gte_lddp(shard->fade);
                gte_dpcs();
                gte_strgb(&quad->r0);
                setcode(quad, PRIM_POLY_FT4 | PRIM_TRANS);
            }
            quad++;
        }
        face.ft4++;
        shard++;
    }
    return quad;
}
