//! PSYQ=3.3 CC1=2.6.3

#include "model_prims.h"
#ifdef MODEL_PRIMS_OLD_GTE
#include <inline_o.h>
#else
#include <inline_c.h>
#endif

// The plain variant: always culls back faces, has no depth cue and never makes a face translucent. The textured faces
// keep the colours of the texture unless MODEL_DEPTH_CUE selects the grey level in the model.
static inline void* AddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, ModelPrimPtr prim) {
    s32 flag;
    s32 opz;
    s32 otz;
    s32 i;
    s32 count;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz > 0) {
                gte_avsz3();
                setlen(prim.ft3, 7);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.ft3->x0, &prim.ft3->x1, &prim.ft3->x2);
                PRIM_WORD(prim.ft3->u0) = face.ft3->uv0;
                PRIM_HALF(prim.ft3->u1) = face.ft3->uv1;
                PRIM_HALF(prim.ft3->u2) = face.ft3->uv2;
                prim.ft3->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    u32 grey = face.ft3->grey;
                    PRIM_WORD(prim.ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
                } else {
                    PRIM_WORD(prim.ft3->r0) = FT3_GREY;
                }
                prim.ft3++;
            }
        }
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft4->v0);
        v1 = MODEL_VERTEX(pool, face.ft4->v1);
        v2 = MODEL_VERTEX(pool, face.ft4->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz >= 0) {
                gte_stsxy3(&prim.ft4->x0, &prim.ft4->x1, &prim.ft4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.ft4->v3));
                gte_rtps();
                gte_stsxy(&prim.ft4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.ft4, 9);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                PRIM_WORD(prim.ft4->u0) = face.ft4->uv0;
                PRIM_HALF(prim.ft4->u1) = face.ft4->uv1;
                PRIM_HALF(prim.ft4->u2) = face.ft4->uv2;
                PRIM_HALF(prim.ft4->u3) = face.ft4->uv3;
                prim.ft4->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    u32 grey = face.ft4->grey;
                    PRIM_WORD(prim.ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, grey);
                } else {
                    PRIM_WORD(prim.ft4->r0) = FT4_GREY;
                }
                prim.ft4++;
            }
        }
        face.ft4++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.g3->v0);
        v1 = MODEL_VERTEX(pool, face.g3->v1);
        v2 = MODEL_VERTEX(pool, face.g3->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz >= 0) {
                gte_avsz3();
                setlen(prim.g3, 6);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.g3->x0, &prim.g3->x1, &prim.g3->x2);
                PRIM_WORD(prim.g3->r0) = face.g3->rgb0;
                PRIM_WORD(prim.g3->r1) = face.g3->rgb1;
                PRIM_WORD(prim.g3->r2) = face.g3->rgb2;
                prim.g3++;
            }
        }
        face.g3++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.g4->v0);
        v1 = MODEL_VERTEX(pool, face.g4->v1);
        v2 = MODEL_VERTEX(pool, face.g4->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz >= 0) {
                gte_stsxy3(&prim.g4->x0, &prim.g4->x1, &prim.g4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.g4->v3));
                gte_rtps();
                gte_stsxy(&prim.g4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.g4, 8);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                PRIM_WORD(prim.g4->r0) = face.g4->rgb0;
                PRIM_WORD(prim.g4->r1) = face.g4->rgb1;
                PRIM_WORD(prim.g4->r2) = face.g4->rgb2;
                PRIM_WORD(prim.g4->r3) = face.g4->rgb3;
                prim.g4++;
            }
        }
        face.g4++;
    }
    return prim.next;
}

void* MagicAddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddModelPrims(desc, ot, shift, prim);
}
