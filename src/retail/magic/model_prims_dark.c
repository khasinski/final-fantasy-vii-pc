//! PSYQ=3.3 CC1=2.6.3

#include "model_prims.h"
#include <inline_o.h>

// The variant for bodies that darken: the gouraud faces are subtracted from what is behind them, the textured ones are
// opaque. It ignores the flags of the descriptor and always culls back faces.
#define MODEL_DARKEN 0xE1000240  // draw mode: subtract
#define MODEL_LIGHTEN 0xE1000220 // draw mode: add, as everything else expects
#define MODEL_TPAGE_XY_MASK 0x1F // 5-bit texture page X/Y only (narrower than MODEL_TPAGE_MASK)
#define SET_DRAW_MODE(mode, value)                                                                                     \
    setlen((mode), 2);                                                                                      \
    (mode)->code[0] = (value);                                                                                         \
    (mode)->code[1] = 0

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
    DR_MODE* mode;
    POLY_G3* triangle;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_XY_MASK);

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
                PRIM_WORD(prim.ft3->r0) = FT3_GREY;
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
                PRIM_WORD(prim.ft4->r0) = FT4_GREY;
                prim.ft4++;
            }
        }
        face.ft4++;
    }

    count = *face.list;
    face.list += 2;
    triangle = prim.g3;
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
                gte_stotz(&otz);
                mode = (DR_MODE*)triangle;
                SET_DRAW_MODE(mode, MODEL_DARKEN);
                triangle = (POLY_G3*)(mode + 1);
                addPrim(&ot[otz >> (14 - shift)], mode);
                setlen(triangle, 6);
                addPrim(mode, triangle);
                gte_stsxy3(&triangle->x0, &triangle->x1, &triangle->x2);
                if (desc->color > 0) {
                    gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&triangle->r0, &triangle->r1, &triangle->r2);
                    triangle->code = PRIM_POLY_G3 | PRIM_TRANS;
                } else {
                    PRIM_WORD(triangle->r0) = face.g3->rgb0 | (PRIM_TRANS << 24);
                    PRIM_WORD(triangle->r1) = face.g3->rgb1;
                    PRIM_WORD(triangle->r2) = face.g3->rgb2;
                }
                mode = (DR_MODE*)(triangle + 1);
                SET_DRAW_MODE(mode, MODEL_LIGHTEN);
                addPrim(triangle, mode);
                triangle = (POLY_G3*)(mode + 1);
            }
        }
        face.g3++;
    }
    prim.g3 = triangle;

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
                mode = prim.next;
                SET_DRAW_MODE(mode, MODEL_DARKEN);
                prim.next = mode + 1;
                gte_stsxy3(&prim.g4->x0, &prim.g4->x1, &prim.g4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.g4->v3));
                gte_rtps();
                gte_stsxy(&prim.g4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.g4, 8);
                addPrim(&ot[otz >> (14 - shift)], mode);
                addPrim(mode, prim.next);
                if (desc->color > 0) {
                    gte_ldrgb3(&face.g4->rgb0, &face.g4->rgb1, &face.g4->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&prim.g4->r0, &prim.g4->r1, &prim.g4->r2);
                    gte_ldrgb(&face.g4->rgb3);
                    gte_lddp(desc->color);
                    gte_dpcs();
                    gte_strgb(&prim.g4->r3);
                    prim.g4->code = PRIM_POLY_G4 | PRIM_TRANS;
                } else {
                    PRIM_WORD(prim.g4->r0) = face.g4->rgb0 | (PRIM_TRANS << 24);
                    PRIM_WORD(prim.g4->r1) = face.g4->rgb1;
                    PRIM_WORD(prim.g4->r2) = face.g4->rgb2;
                    PRIM_WORD(prim.g4->r3) = face.g4->rgb3;
                }
                mode = (DR_MODE*)(prim.g4 + 1);
                SET_DRAW_MODE(mode, MODEL_LIGHTEN);
                addPrim(prim.next, mode);
                prim.next = mode + 1;
            }
        }
        face.g4++;
    }
    return prim.next;
}

void* MagicAddDarkModel(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddModelPrims(desc, ot, shift, prim);
}
