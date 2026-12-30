//! PSYQ=3.3 CC1=2.6.3

#include "model_prims.h"
#include <inline_o.h>

// Draws only the textured faces and never makes them translucent. With MODEL_DEPTH_CUE desc->color blends the grey
// level of a face into the far colour, without it desc->color is the grey level of the quads.
static inline void* AddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, ModelPrimPtr prim) {
    s32 flag;
    s32 opz;
    s32 otz;
    u32 rgb;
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
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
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
                    rgb = face.ft3->grey;
                    rgb = MODEL_GREY(PRIM_POLY_FT3, rgb);
                    if (desc->color != 0) {
                        gte_ldrgb(&rgb);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&prim.ft3->r0);
                        prim.ft3->code = PRIM_POLY_FT3;
                    } else {
                        PRIM_WORD(prim.ft3->r0) = rgb;
                    }
                } else {
                    // An original bug: rgb is not set, unlike below. It has what is left on the stack.
                    PRIM_WORD(prim.ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, rgb);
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
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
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
                    rgb = MODEL_GREY(PRIM_POLY_FT4, grey);
                    if (desc->color != 0) {
                        gte_ldrgb(&rgb);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&prim.ft4->r0);
                        prim.ft4->code = PRIM_POLY_FT4;
                    } else {
                        PRIM_WORD(prim.ft4->r0) = rgb;
                    }
                } else {
                    rgb = (u8)desc->color;
                    PRIM_WORD(prim.ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, rgb);
                }
                prim.ft4++;
            }
        }
        face.ft4++;
    }

    return prim.next;
}

void* MagicAddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddModelPrims(desc, ot, shift, prim);
}
