//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"
#include "effect_prims.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

void* MagicAddTexturedTriangles(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    MagicTexturedTriangle* face = (MagicTexturedTriangle*)(list + 1);
    s32 i;
    POLY_FT3* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 grey;
    s32 count = (u16)*list;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
        work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
        work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            grey = (u8)face->shade;
            work->grey = (grey << 16) | (grey << 8) | grey;
            gte_ldrgb(&work->grey);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, (face->shade >> 8) | PRIM_POLY_FT3);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddTexturedQuads(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    MagicTexturedQuad* face = (MagicTexturedQuad*)(list + 1);
    s32 i;
    POLY_FT4* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 grey;
    s32 count = (u16)*list;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
        work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
        work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
        work->vertices[3] = *MODEL_VERTEX(vertices, face->vertices[3]);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 9);
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        PRIM_HALF(prim->u3) = face->uv3;
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&work->otz);
            grey = (u8)face->shade;
            work->grey = (grey << 16) | (grey << 8) | grey;
            gte_ldrgb(&work->grey);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, (face->shade >> 8) | PRIM_POLY_FT4);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddShadedTriangles(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    MagicShadedTriangle* face = (MagicShadedTriangle*)(list + 1);
    s32 i;
    POLY_G3* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 count = *list;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
        work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
        work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->colors[0], &face->colors[1], &face->colors[2]);
            gte_lddp(depth);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setlen(prim, 6);
            setcode(prim, (face->colors[0] >> 24) | PRIM_POLY_G3);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddShadedQuads(MagicIceWork* work, u8* vertices, s32* list, s32 depth) {
    MagicShadedQuad* face = (MagicShadedQuad*)(list + 1);
    s32 i;
    POLY_G4* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 count = (u16)*list;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(vertices, face->vertices[0]);
        work->vertices[1] = *MODEL_VERTEX(vertices, face->vertices[1]);
        work->vertices[2] = *MODEL_VERTEX(vertices, face->vertices[2]);
        work->vertices[3] = *MODEL_VERTEX(vertices, face->vertices[3]);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->colors[0], &face->colors[1], &face->colors[2]);
            gte_lddp(depth);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            gte_ldrgb(&face->colors[3]);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r3);
            setlen(prim, 8);
            setcode(prim, (face->colors[0] >> 24) | PRIM_POLY_G4);
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddIce(MagicIceWork* work, s32 depth) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    work->tpage = *list & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    list = MagicAddTexturedTriangles(work, vertices, list, depth);
    list = MagicAddTexturedQuads(work, vertices, list, depth);
    list = MagicAddShadedTriangles(work, vertices, list, depth);
    MagicAddShadedQuads(work, vertices, list, depth);
    ResetSpadStack();
    return work->prim;
}
