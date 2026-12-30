//! PSYQ=3.3 CC1=2.6.3

#include "model_prims.h"
#include <inline_o.h>

// Moves the texture and the palette of the flat faces by the descriptor's offsets.
// An original bug: without MODEL_DEPTH_CUE the triangles use grey although it is not set yet. They get what is left on
// the stack; only the quads after them take the grey level from desc->color.
static inline void* AddModelPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, ModelPrimPtr prim) {
    s32 flag;
    s32 opz;
    s32 otz;
    u32 grey;
    s32 i;
    s32 count;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;
    u32 uvOffset;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage + (*face.list++ & MODEL_TPAGE_MASK);

    uvOffset = (desc->clut << 16) | (s16)desc->uvOffset; // (s16) matches lh codegen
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
                PRIM_WORD(prim.ft3->u0) = face.ft3->uv0 + uvOffset;
                PRIM_HALF(prim.ft3->u1) = face.ft3->uv1 + uvOffset;
                PRIM_HALF(prim.ft3->u2) = face.ft3->uv2 + uvOffset;
                prim.ft3->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    grey = face.ft3->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT3, grey);
                    if (desc->color) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&prim.ft3->r0);
                        prim.ft3->code = PRIM_POLY_FT3;
                    } else {
                        PRIM_WORD(prim.ft3->r0) = grey;
                    }
                } else {
                    PRIM_WORD(prim.ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.ft3->code |= PRIM_TRANS;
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
                PRIM_WORD(prim.ft4->u0) = face.ft4->uv0 + uvOffset;
                PRIM_HALF(prim.ft4->u1) = face.ft4->uv1 + uvOffset;
                PRIM_HALF(prim.ft4->u2) = face.ft4->uv2 + uvOffset;
                PRIM_HALF(prim.ft4->u3) = face.ft4->uv3 + uvOffset;
                prim.ft4->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    grey = face.ft4->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT4, grey);
                    if (desc->color) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&prim.ft4->r0);
                        prim.ft4->code = PRIM_POLY_FT4;
                    } else {
                        PRIM_WORD(prim.ft4->r0) = grey;
                    }
                } else {
                    grey = (u8)desc->color;
                    PRIM_WORD(prim.ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, grey);
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.ft4->code |= PRIM_TRANS;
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
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz >= 0) {
                gte_avsz3();
                setlen(prim.g3, 6);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.g3->x0, &prim.g3->x1, &prim.g3->x2);
                if (desc->color) {
                    gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&prim.g3->r0, &prim.g3->r1, &prim.g3->r2);
                } else {
                    PRIM_WORD(prim.g3->r0) = face.g3->rgb0;
                    PRIM_WORD(prim.g3->r1) = face.g3->rgb1;
                    PRIM_WORD(prim.g3->r2) = face.g3->rgb2;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.g3->code |= PRIM_TRANS;
                }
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
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz >= 0) {
                gte_stsxy3(&prim.g4->x0, &prim.g4->x1, &prim.g4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.g4->v3));
                gte_rtps();
                gte_stsxy(&prim.g4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.g4, 8);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                if (desc->color) {
                    gte_ldrgb3(&face.g4->rgb0, &face.g4->rgb1, &face.g4->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&prim.g4->r0, &prim.g4->r1, &prim.g4->r2);
                    gte_ldrgb(&face.g4->rgb3);
                    gte_lddp(desc->color);
                    gte_dpcs();
                    gte_strgb(&prim.g4->r3);
                } else {
                    PRIM_WORD(prim.g4->r0) = face.g4->rgb0;
                    PRIM_WORD(prim.g4->r1) = face.g4->rgb1;
                    PRIM_WORD(prim.g4->r2) = face.g4->rgb2;
                    PRIM_WORD(prim.g4->r3) = face.g4->rgb3;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.g4->code |= PRIM_TRANS;
                }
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
