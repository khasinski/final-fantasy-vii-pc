//! PSYQ=3.3 CC1=2.6.3

#include "model_prims.h"
#include "model_prims_scatter.h"
#include <inline_c.h>
#include <gtemac.h>

#define SCATTER_WORK ((TurnedFaceWork*)PSX_SCRATCHPAD(0x300))

#ifdef RETAIL_JP
#define SCATTER_BUCKET(ot, z) ((ot)[z])
#else
#define SCATTER_BUCKET(ot, z) (&(ot)[z])
#endif

// Draws a model whose triangles fly apart: every face has its own offset and spins
// around its centre by the rotation in local. Only the two triangle lists are drawn,
// from both sides. The textured quad list is skipped, so it has to be empty.
static inline void* AddScatteredPrims(ModelRenderDesc* desc, ScatterBucket* ot, s32 shift, ModelPrimPtr prim,
                                      SVECTOR* offset, MATRIX* view, MATRIX* local) {
    s32 flag;
    s32 otz;
    s32 i;
    s32 count;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    TurnedFaceWork* work = SCATTER_WORK;
    MATRIX* transform = &work->matrix;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        // Move the face to its own offset, turned by local around its centre.
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = work->center.vx + offset->vx;
        local->t[1] = work->center.vy + offset->vy;
        local->t[2] = work->center.vz + offset->vz;
        offset++;
        gte_CompMatrix(view, local, transform);
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            s16 code;

            gte_avsz3();
            setlen(prim.ft3, 7);
            gte_stotz(&otz);
            addPrim(SCATTER_BUCKET(ot, otz >> (14 - shift)), prim.next);
            gte_stsxy3(&prim.ft3->x0, &prim.ft3->x1, &prim.ft3->x2);
            PRIM_WORD(prim.ft3->u0) = face.ft3->uv0;
            PRIM_HALF(prim.ft3->u1) = face.ft3->uv1;
            PRIM_HALF(prim.ft3->u2) = face.ft3->uv2;
            prim.ft3->tpage = tpage;
            if (desc->flags & MODEL_DEPTH_CUE) {
                s16 grey = face.ft3->grey;
                PRIM_WORD(prim.ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
            } else {
                s16 grey = desc->color;
                PRIM_WORD(prim.ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
            }
            code = prim.ft3->code;
            prim.ft3->code = desc->flags & MODEL_SEMI_TRANS ? code | PRIM_TRANS : code;
            prim.ft3++;
        }
        face.ft3++;
    }

    face.list += 2; // skip the textured quads
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.g3->v0);
        v1 = MODEL_VERTEX(pool, face.g3->v1);
        v2 = MODEL_VERTEX(pool, face.g3->v2);
        // Move the face to its own offset, turned by local around its centre.
        CENTER_FACE(work, v0, v1, v2);
        local->t[0] = work->center.vx + offset->vx;
        local->t[1] = work->center.vy + offset->vy;
        local->t[2] = work->center.vz + offset->vz;
        offset++;
        gte_CompMatrix(view, local, transform);
        gte_SetRotMatrix(transform);
        gte_SetTransMatrix(transform);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(prim.g3, 6);
            gte_stotz(&otz);
            addPrim(SCATTER_BUCKET(ot, otz >> (14 - shift)), prim.next);
            gte_stsxy3(&prim.g3->x0, &prim.g3->x1, &prim.g3->x2);
            gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
            gte_lddp(desc->color);
            gte_dpct();
            gte_strgb3(&prim.g3->r0, &prim.g3->r1, &prim.g3->r2);
            prim.g3->code = desc->flags & MODEL_SEMI_TRANS ? PRIM_POLY_G3 | PRIM_TRANS : PRIM_POLY_G3;
            prim.g3++;
        }
        face.g3++;
    }
    return prim.next;
}

void* MagicAddScatteredPrims(ModelRenderDesc* desc, ScatterBucket* ot, s32 shift, void* buffer, SVECTOR* offset,
                             MATRIX* view, MATRIX* local) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddScatteredPrims(desc, ot, shift, prim, offset, view, local);
}
