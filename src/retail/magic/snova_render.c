//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include "model_prims.h"
#include <inline_o.h>
#include <gtemac.h>

typedef struct {
    SVECTOR corners[4];
    SVECTOR center;
    MATRIX local;
    MATRIX transform;
    VECTOR scale;
} SuperNovaFaceWork;

// Ring faces shrink until age 20. Both effects stop culling back faces as soon as the triangle moves.
static inline void* AddFaces(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, SVECTOR* offsets, s16* age,
                             MATRIX* view, int shrink) {
    s32 flag;
    s32 opz;
    s32 otz;
    u8* pool = MODEL_POOL(desc->model);
    s32 i = 0;
    s32 count;
    ModelFacePtr face;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    SuperNovaFaceWork* work = (SuperNovaFaceWork*)PSX_SCRATCHPAD(0x000);
    MATRIX* local = &work->local;
    MATRIX* transform = &work->transform;
    VECTOR* scale = &work->scale;
    POLY_FT3* out = prim;

    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);
    for (; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        if (!shrink || age[i] < 20) {
            work->corners[0].vx = age[i] * 256;
            work->corners[0].vy = age[i] * 128;
            work->corners[0].vz = 0;
            RotMatrix(&work->corners[0], local);
            if (shrink) {
                scale->vx = scale->vy = scale->vz = 4096 - age[i] * 200;
                ScaleMatrix(local, scale);
            }
            CENTER_FACE(work, v0, v1, v2);
            local->t[0] = work->center.vx + offsets->vx;
            local->t[1] = work->center.vy + offsets->vy;
            local->t[2] = work->center.vz + offsets->vz;
            gte_CompMatrix(view, local, transform);
            gte_SetRotMatrix(transform);
            gte_SetTransMatrix(transform);
            gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
            gte_rtpt();
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & GTE_CLIP_FLAGS)) {
                gte_stopz(&opz);
                if (opz > 0 || age[i] > 0) {
                    gte_avsz3();
                    setlen(out, 7);
                    gte_stotz(&otz);
                    addPrim(&ot[otz >> (14 - shift)], out);
                    gte_stsxy3(&out->x0, &out->x1, &out->x2);
                    PRIM_WORD(out->u0) = face.ft3->uv0;
                    PRIM_HALF(out->u1) = face.ft3->uv1;
                    PRIM_HALF(out->u2) = face.ft3->uv2;
                    out->tpage = tpage;
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s16 grey = face.ft3->grey;
                        PRIM_WORD(out->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
                    } else {
                        s16 grey = desc->color;
                        PRIM_WORD(out->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
                    }
                    out++;
                }
            }
        }
        offsets++;
        face.ft3++;
    }
    return out;
}

void* MagicAddRingFaces(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, SVECTOR* offsets, s16* age,
                        BattleModelSub* bone) {
    return AddFaces(desc, ot, shift, prim, offsets, age, &bone->m, 1);
}

void* MagicAddSuperNovaFragments(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, SVECTOR* offsets, s16* age,
                                 MATRIX* view) {
    return AddFaces(desc, ot, shift, prim, offsets, age, view, 0);
}
