//! PSYQ=3.6 CC1=2.6.3
#include "siva.h"
#include "model_prims.h"
#include "effect_prims.h"
#include <inline_o.h>

#define VERTEX(offset) MODEL_VERTEX(pool, offset)

extern LooseFaceWork* g_MagicShardWork; // in the scratchpad

// Draws a block of ice, without the faces that look away. Like MagicAddShards, it links the primitives behind the
// entry that the wanted one points to.
void* MagicAddIce(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 otz;
    s32* model = desc->model;
    u8* pool = MODEL_POOL(model);
    IceFacePtr face;
    POLY_FT3* ft3 = prim;
    POLY_FT4* ft4;
    SVECTOR *v0, *v1, *v2;
    s32 count;
    s32 i;

    face.list = (s16*)(pool + *model);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = VERTEX(face.triangle->v0);
        v1 = VERTEX(face.triangle->v1);
        v2 = VERTEX(face.triangle->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz > 0) {
                gte_avsz3();
                setlen(ft3, 7);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - otLen)], ft3);
                gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
                ft3->tpage = face.triangle->tpage;
                PRIM_WORD(ft3->r0) = face.triangle->color;
                PRIM_WORD(ft3->u0) = face.triangle->uv0;
                PRIM_HALF(ft3->u1) = face.triangle->uv1;
                PRIM_HALF(ft3->u2) = face.triangle->uv2;
                ft3++;
            }
        }
        face.triangle++;
    }
    count = *face.list;
    face.list += 2;
    ft4 = (POLY_FT4*)ft3;
    for (i = 0; i < count; i++) {
        v0 = VERTEX(face.quad->v0);
        v1 = VERTEX(face.quad->v1);
        v2 = VERTEX(face.quad->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_stopz(&opz);
            if (opz >= 0) {
                gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
                gte_ldv0(VERTEX(face.quad->v3));
                gte_rtps();
                gte_stsxy(&ft4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(ft4, 9);
                addPrim(&ot[otz >> (14 - otLen)], ft4);
                PRIM_WORD(ft4->r0) = face.quad->color;
                PRIM_WORD(ft4->u0) = face.quad->uv0;
                PRIM_HALF(ft4->u1) = face.quad->uv1;
                PRIM_HALF(ft4->u2) = face.quad->uv2;
                PRIM_HALF(ft4->u3) = face.quad->uv3;
                ft4->tpage = face.quad->tpage;
                ft4++;
            }
        }
        face.quad++;
    }
    return ft4;
}

// Draws the triangles of a block of ice, each with a matrix of its own, and leaves out the faces with four corners.
void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim, MATRIX* matrix) {
    s32 flag;
    s32 otz;
    s32* model = desc->model;
    u8* pool = MODEL_POOL(model);
    IceFacePtr face;
    POLY_FT3* poly = prim;
    SVECTOR *v0, *v1, *v2;
    s32 count;
    s32 i;

    face.list = (s16*)(pool + *model);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = VERTEX(face.triangle->v0);
        v1 = VERTEX(face.triangle->v1);
        v2 = VERTEX(face.triangle->v2);
        CENTER_FACE(g_MagicShardWork, v0, v1, v2);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        matrix++;
        gte_ldv3(&g_MagicShardWork->corners[0], &g_MagicShardWork->corners[1], &g_MagicShardWork->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(poly, 7);
            gte_stotz(&otz);
            addPrim(&ot[otz >> (14 - otLen)], poly);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->tpage = face.triangle->tpage | BLEND_ADD;
            gte_ldrgb(&face.triangle->color);
            gte_lddp(desc->color);
            gte_dpcs();
            gte_strgb(&poly->r0);
            poly->code = PRIM_POLY_FT3 | PRIM_TRANS;
            PRIM_WORD(poly->u0) = face.triangle->uv0;
            PRIM_HALF(poly->u1) = face.triangle->uv1;
            PRIM_HALF(poly->u2) = face.triangle->uv2;
            poly++;
        }
        face.triangle++;
    }
    return poly;
}
