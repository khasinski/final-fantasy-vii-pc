//! PSYQ=3.3 CC1=2.6.3

#include "vahamut0.h"
#include "model_prims.h"
#include <inline_o.h>

// One vertex of the morphed model: the base shape plus its delta times weight (4096 = all of it).
static inline void BlendVertex(SVECTOR* out, SVECTOR* base, SVECTOR* delta, s32 weight) {
    out->vx = base->vx + ((delta->vx * weight) >> 12);
    out->vy = base->vy + ((delta->vy * weight) >> 12);
    out->vz = base->vz + ((delta->vz * weight) >> 12);
}

// Draws a model whose vertices are moved by a second pool of deltas. The rest is as in model_prims_lit.c, but it also
// draws the gouraud faces and knows MODEL_SEMI_TRANS.
void* MagicAddMorphedPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, u8* deltas, s32 weight) {
    ModelPrimPtr prim;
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
    SVECTOR* d0;
    SVECTOR* d1;
    SVECTOR* d2;
    SVECTOR* v3;
    SVECTOR* d3;
    u16 tpage;

    prim.next = buffer;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        d0 = MODEL_VERTEX(deltas, face.ft3->v0);
        d1 = MODEL_VERTEX(deltas, face.ft3->v1);
        d2 = MODEL_VERTEX(deltas, face.ft3->v2);
        BlendVertex(&g_MagicMorphWork[0], v0, d0, weight);
        BlendVertex(&g_MagicMorphWork[1], v1, d1, weight);
        BlendVertex(&g_MagicMorphWork[2], v2, d2, weight);
        gte_ldv3(&g_MagicMorphWork[0], &g_MagicMorphWork[1], &g_MagicMorphWork[2]);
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
        d0 = MODEL_VERTEX(deltas, face.ft4->v0);
        d1 = MODEL_VERTEX(deltas, face.ft4->v1);
        d2 = MODEL_VERTEX(deltas, face.ft4->v2);
        BlendVertex(&g_MagicMorphWork[0], v0, d0, weight);
        BlendVertex(&g_MagicMorphWork[1], v1, d1, weight);
        BlendVertex(&g_MagicMorphWork[2], v2, d2, weight);
        gte_ldv3(&g_MagicMorphWork[0], &g_MagicMorphWork[1], &g_MagicMorphWork[2]);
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
                v3 = MODEL_VERTEX(pool, face.ft4->v3);
                d3 = MODEL_VERTEX(deltas, face.ft4->v3);
                BlendVertex(&g_MagicMorphWork[3], v3, d3, weight);
                gte_ldv0(&g_MagicMorphWork[3]);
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
        d0 = MODEL_VERTEX(deltas, face.g3->v0);
        d1 = MODEL_VERTEX(deltas, face.g3->v1);
        d2 = MODEL_VERTEX(deltas, face.g3->v2);
        BlendVertex(&g_MagicMorphWork[0], v0, d0, weight);
        BlendVertex(&g_MagicMorphWork[1], v1, d1, weight);
        BlendVertex(&g_MagicMorphWork[2], v2, d2, weight);
        gte_ldv3(&g_MagicMorphWork[0], &g_MagicMorphWork[1], &g_MagicMorphWork[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz > 0) {
                gte_avsz3();
                setlen(prim.g3, 6);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.g3->x0, &prim.g3->x1, &prim.g3->x2);
                PRIM_WORD(prim.g3->r0) = face.g3->rgb0;
                PRIM_WORD(prim.g3->r1) = face.g3->rgb1;
                PRIM_WORD(prim.g3->r2) = face.g3->rgb2;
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
        d0 = MODEL_VERTEX(deltas, face.g4->v0);
        d1 = MODEL_VERTEX(deltas, face.g4->v1);
        d2 = MODEL_VERTEX(deltas, face.g4->v2);
        BlendVertex(&g_MagicMorphWork[0], v0, d0, weight);
        BlendVertex(&g_MagicMorphWork[1], v1, d1, weight);
        BlendVertex(&g_MagicMorphWork[2], v2, d2, weight);
        gte_ldv3(&g_MagicMorphWork[0], &g_MagicMorphWork[1], &g_MagicMorphWork[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz >= 0) {
                gte_stsxy3(&prim.g4->x0, &prim.g4->x1, &prim.g4->x2);
                v3 = MODEL_VERTEX(pool, face.g4->v3);
                d3 = MODEL_VERTEX(deltas, face.g4->v3);
                BlendVertex(&g_MagicMorphWork[3], v3, d3, weight);
                gte_ldv0(&g_MagicMorphWork[3]);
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
