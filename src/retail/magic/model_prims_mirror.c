//! PSYQ=3.6 CC1=2.6.3

#include "model_prims.h"
#include <inline_o.h>

#define MIRROR_V_MAX 0xFE

// Mirrors the texture of the flat faces upside down.
// An original bug: without MODEL_DEPTH_CUE the triangles use grey although it is not set yet. They get what is left on
// the stack; only the quads after them take the grey level from desc->color.
void* MagicAddMirroredPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer) {
    s32 flag;
    s32 opz;
    s32 otz;
    u32 grey;
    s32 i;
    s32 count;
    ModelFacePtr face;
    POLY_FT3* ft3;
    POLY_FT4* ft4;
    POLY_G3* g3;
    POLY_G4* g4;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    u16 tpage;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    ft3 = buffer;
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
                setlen(ft3, 7);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], ft3);
                gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
                PRIM_WORD(ft3->u0) = face.ft3->uv0;
                PRIM_HALF(ft3->u1) = face.ft3->uv1;
                PRIM_HALF(ft3->u2) = face.ft3->uv2;
                ft3->tpage = tpage;
                ft3->v0 = MIRROR_V_MAX - ft3->v0;
                ft3->v1 = MIRROR_V_MAX - ft3->v1;
                ft3->v2 = MIRROR_V_MAX - ft3->v2;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    grey = face.ft3->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT3, grey);
                    if (desc->color) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&ft3->r0);
                        ft3->code = PRIM_POLY_FT3;
                    } else {
                        PRIM_WORD(ft3->r0) = grey;
                    }
                } else {
                    PRIM_WORD(ft3->r0) = MODEL_GREY(PRIM_POLY_FT3, grey);
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    ft3->code |= PRIM_TRANS;
                }
                ft3++;
            }
        }
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    ft4 = (POLY_FT4*)ft3;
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
                gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.ft4->v3));
                gte_rtps();
                gte_stsxy(&ft4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(ft4, 9);
                addPrim(&ot[otz >> (14 - shift)], ft4);
                PRIM_WORD(ft4->u0) = face.ft4->uv0;
                PRIM_HALF(ft4->u1) = face.ft4->uv1;
                PRIM_HALF(ft4->u2) = face.ft4->uv2;
                PRIM_HALF(ft4->u3) = face.ft4->uv3;
                ft4->tpage = tpage;
                ft4->v0 = MIRROR_V_MAX - ft4->v0;
                ft4->v1 = MIRROR_V_MAX - ft4->v1;
                ft4->v2 = MIRROR_V_MAX - ft4->v2;
                ft4->v3 = MIRROR_V_MAX - ft4->v3;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    grey = face.ft4->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT4, grey);
                    if (desc->color) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&ft4->r0);
                        ft4->code = PRIM_POLY_FT4;
                    } else {
                        PRIM_WORD(ft4->r0) = grey;
                    }
                } else {
                    grey = (u8)desc->color;
                    PRIM_WORD(ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, grey);
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    ft4->code |= PRIM_TRANS;
                }
                ft4++;
            }
        }
        face.ft4++;
    }

    count = *face.list;
    face.list += 2;
    g3 = (POLY_G3*)ft4;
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
                setlen(g3, 6);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], g3);
                gte_stsxy3(&g3->x0, &g3->x1, &g3->x2);
                if (desc->color) {
                    gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&g3->r0, &g3->r1, &g3->r2);
                } else {
                    PRIM_WORD(g3->r0) = face.g3->rgb0;
                    PRIM_WORD(g3->r1) = face.g3->rgb1;
                    PRIM_WORD(g3->r2) = face.g3->rgb2;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    g3->code |= PRIM_TRANS;
                }
                g3++;
            }
        }
        face.g3++;
    }

    count = *face.list;
    face.list += 2;
    g4 = (POLY_G4*)g3;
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
                gte_stsxy3(&g4->x0, &g4->x1, &g4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.g4->v3));
                gte_rtps();
                gte_stsxy(&g4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(g4, 8);
                addPrim(&ot[otz >> (14 - shift)], g4);
                if (desc->color) {
                    gte_ldrgb3(&face.g4->rgb0, &face.g4->rgb1, &face.g4->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&g4->r0, &g4->r1, &g4->r2);
                    gte_ldrgb(&face.g4->rgb3);
                    gte_lddp(desc->color);
                    gte_dpcs();
                    gte_strgb(&g4->r3);
                } else {
                    PRIM_WORD(g4->r0) = face.g4->rgb0;
                    PRIM_WORD(g4->r1) = face.g4->rgb1;
                    PRIM_WORD(g4->r2) = face.g4->rgb2;
                    PRIM_WORD(g4->r3) = face.g4->rgb3;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    g4->code |= PRIM_TRANS;
                }
                g4++;
            }
        }
        face.g4++;
    }
    return g4;
}
