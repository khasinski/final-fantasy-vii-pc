//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"
#include "model_prims.h"
#include "model_prims_scatter.h"
#include "effect_data.h"
#include <inline_o.h>
#include <gtemac.h>

typedef union {
    s16* list;
    MagicShardFace* shard;
} ShardFacePtr;

#define SHARD_WORK ((TurnedFaceWork*)PSX_SCRATCHPAD(0x300))

#define SHARD_CODE (PRIM_POLY_FT3 | PRIM_TRANS)
#define SHARD_LIGHTNING_CLUT PALETTE(0)
#define SHARD_LIGHTNING_TPAGE PAGE(1, 768, 0)
#define SHARD_LIGHTNING_COLOR 0x808080

// Colours the triangle: rgb fades to the far colour.
#define SET_SHARD_COLOR(poly, rgb, value, fade)                                                                        \
    {                                                                                                                  \
        rgb = value;                                                                                                   \
        gte_ldrgb(&rgb);                                                                                               \
        gte_lddp(fade);                                                                                                \
        gte_dpcs();                                                                                                    \
        gte_strgb(&rgb);                                                                                               \
        PRIM_WORD((poly)->r0) = rgb | (SHARD_CODE << 24);                                                              \
    }

// The texture of the model.
#define SET_SHARD_MODEL_UV(poly, face)                                                                                 \
    {                                                                                                                  \
        PRIM_WORD((poly)->u0) = (face)->uv0;                                                                           \
        PRIM_HALF((poly)->u1) = (face)->uv1;                                                                           \
        PRIM_HALF((poly)->u2) = (face)->uv2;                                                                           \
    }

// The texture of the lightning.
#define SET_SHARD_LIGHTNING_UV(poly, uv)                                                                               \
    {                                                                                                                  \
        PRIM_WORD((poly)->u0) = (uv)->uv0 | (SHARD_LIGHTNING_CLUT << 16);                                              \
        PRIM_HALF((poly)->u1) = (uv)->uv1;                                                                             \
        PRIM_HALF((poly)->u2) = (uv)->uv2;                                                                             \
    }

// Draws the textured triangles of a model as pieces of lightning that fly from the points `from`
// to their places around the points `to` (t from 0 to 0x1000). The lightning fades out by fade, and
// the texture of the model appears.
void* MagicAddGatheringShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* from, SVECTOR* to,
                              KujataShardUv* uv, s16 t, s16 fade, MATRIX* view, MATRIX* local) {
    s32 flag;
    s32 otz;
    s32 rgb;
    s32 i;
    s32 count;
    ShardFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    POLY_FT3* poly;
    TurnedFaceWork* work;
    MATRIX* transform;

    SetFarColor(0, 0, 0);
    work = SHARD_WORK;
    transform = &work->matrix;
    poly = buffer;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.shard->v0);
        v1 = MODEL_VERTEX(pool, face.shard->v1);
        v2 = MODEL_VERTEX(pool, face.shard->v2);
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = ((work->center.vx + to->vx) * t + from->vx * (FP12_ONE - t)) >> 12;
        local->t[1] = ((work->center.vy + to->vy) * t + from->vy * (FP12_ONE - t)) >> 12;
        local->t[2] = ((work->center.vz + to->vz) * t + from->vz * (FP12_ONE - t)) >> 12;
        from++;
        to++;
        gte_CompMatrix(view, local, transform);
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(poly, 7);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - shift)], poly);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->tpage = SHARD_LIGHTNING_TPAGE;
            SET_SHARD_COLOR(poly, rgb, SHARD_LIGHTNING_COLOR, fade);
            SET_SHARD_LIGHTNING_UV(poly, uv);
            poly++;
            if (fade != 0) {
                setlen(poly, 7);
                addPrim(&ot[otz >> (14 - shift)], poly);
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                poly->tpage = tpage;
                SET_SHARD_COLOR(poly, rgb, (face.shard->grey << 8) | face.shard->grey | (face.shard->grey << 16),
                                0x1000 - fade);
                SET_SHARD_MODEL_UV(poly, face.shard);
                poly++;
            }
        }
        face.shard++;
        uv++;
    }
    return poly;
}

// Draws the textured triangles of a model as pieces that fly apart: each is moved by its own
// velocity times t. The texture of the model fades out by fade, and that of the lightning appears.
void* MagicAddBurstingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* velocity,
                             KujataShardUv* uv, s16 t, s16 fade, MATRIX* view, MATRIX* local) {
    s32 flag;
    s32 otz;
    s32 rgb;
    s32 i;
    s32 count;
    ShardFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    POLY_FT3* poly;
    TurnedFaceWork* work;
    MATRIX* transform;

    SetFarColor(0, 0, 0);
    work = SHARD_WORK;
    transform = &work->matrix;
    poly = buffer;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.shard->v0);
        v1 = MODEL_VERTEX(pool, face.shard->v1);
        v2 = MODEL_VERTEX(pool, face.shard->v2);
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = work->center.vx + ((velocity->vx * t) >> 12);
        local->t[1] = work->center.vy + ((velocity->vy * t) >> 12);
        local->t[2] = work->center.vz + ((velocity->vz * t) >> 12);
        velocity++;
        gte_CompMatrix(view, local, transform);
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(poly, 7);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - shift)], poly);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->tpage = tpage;
            SET_SHARD_COLOR(poly, rgb, face.shard->grey | (face.shard->grey << 8) | (face.shard->grey << 16), fade);
            SET_SHARD_MODEL_UV(poly, face.shard);
            poly++;
            if (fade != 0) {
                setlen(poly, 7);
                addPrim(&ot[otz >> (14 - shift)], poly);
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                poly->tpage = SHARD_LIGHTNING_TPAGE;
                SET_SHARD_COLOR(poly, rgb, SHARD_LIGHTNING_COLOR, 0x1000 - fade);
                SET_SHARD_LIGHTNING_UV(poly, uv);
                poly++;
            }
        }
        face.shard++;
        uv++;
    }
    return poly;
}

// Like MagicAddBurstingShards, but without the lightning: at every second piece a glint grows with fade.
void* MagicAddGlintingShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* velocity, s16 t,
                             s16 fade, MATRIX* view, MATRIX* local) {
    s32 flag;
    s32 otz;
    s32 rgb;
    s32 i;
    s32 count;
    ShardFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    POLY_FT3* poly;
    TurnedFaceWork* work;
    MATRIX* transform;

    SetFarColor(0, 0, 0);
    work = SHARD_WORK;
    transform = &work->matrix;
    poly = buffer;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.shard->v0);
        v1 = MODEL_VERTEX(pool, face.shard->v1);
        v2 = MODEL_VERTEX(pool, face.shard->v2);
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = work->center.vx + ((velocity->vx * t) >> 12);
        local->t[1] = work->center.vy + ((velocity->vy * t) >> 12);
        local->t[2] = work->center.vz + ((velocity->vz * t) >> 12);
        velocity++;
        gte_CompMatrix(view, local, transform);
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(poly, 7);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - shift)], poly);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->tpage = tpage;
            SET_SHARD_COLOR(poly, rgb, face.shard->grey | (face.shard->grey << 8) | (face.shard->grey << 16), fade);
            SET_SHARD_MODEL_UV(poly, face.shard);
            poly++;
            if (fade != 0 && !(i & 1)) {
                transform->m[0][0] = transform->m[1][1] = transform->m[2][2] = fade * 2;
                transform->m[0][1] = transform->m[0][2] = transform->m[1][0] = transform->m[1][2] = transform->m[2][0] =
                    transform->m[2][1] = 0;
                SetRotMatrix(transform);
                poly = BattleSpriteAnimAdd(&g_MagicShardGlint, g_CurrentDb->ot, 12, poly);
            }
        }
        face.shard++;
    }
    return poly;
}

// Draws a sprite at every second triangle of a model, on its way from the origin (t = 0) to
// its place around the point of `to`.
// The original passes `ot` and `shift`, but the function does not use them.
void* MagicAddGatheringGlints(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, SVECTOR* to, s16 t,
                              MATRIX* view, MATRIX* local, SpriteRenderDesc* sprite) {
    s32 i;
    s32 count;
    ShardFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    TurnedFaceWork* work = SHARD_WORK;
    MATRIX* transform = &work->matrix;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i += 2) {
        v0 = MODEL_VERTEX(pool, face.shard->v0);
        v1 = MODEL_VERTEX(pool, face.shard->v1);
        v2 = MODEL_VERTEX(pool, face.shard->v2);
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = ((work->center.vx + to->vx) * t) >> 12;
        local->t[1] = ((work->center.vy + to->vy) * t) >> 12;
        local->t[2] = ((work->center.vz + to->vz) * t) >> 12;
        to += 2;
        gte_CompMatrix(view, local, transform);
        transform->m[0][0] = transform->m[1][1] = transform->m[2][2] = 0x2000;
        transform->m[0][1] = transform->m[0][2] = transform->m[1][0] = transform->m[1][2] = transform->m[2][0] =
            transform->m[2][1] = 0;
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        face.shard++;
        face.shard++; // skip one
        buffer = BattleSpriteAnimAdd(sprite, g_CurrentDb->ot, 12, buffer);
    }
    return buffer;
}
