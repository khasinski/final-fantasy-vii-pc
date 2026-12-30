//! PSYQ=3.3 CC1=2.6.3
#include "model_cue.h"
#include "spad_stack.h"
#include <inline_c.h>

// Draws a model with every face blended towards the far colour by the same depth. Each face is
// semi-transparent, and the ones that look away are left out.
#define CUE_VERTEX(n, offset) work->vertices[n] = *MODEL_VERTEX(pool, (u16)(offset))
#define CUE_ADD(prim) addPrim(&work->ot[work->otz >> shift], prim)

static void* AddFacesFT3(ModelCueWork* work, u8* pool, u16* list, s32 depth) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    POLY_FT3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, face++) {
        CUE_VERTEX(0, face->v0);
        CUE_VERTEX(1, face->v1);
        CUE_VERTEX(2, face->v2);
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
            work->grey = MODEL_GREY(0, face->grey);
            gte_ldrgb(&work->grey);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, PRIM_POLY_FT3 | PRIM_TRANS);
            CUE_ADD(prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

static void* AddFacesFT4(ModelCueWork* work, u8* pool, u16* list, s32 depth) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    POLY_FT4* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, face++) {
        CUE_VERTEX(0, face->v0);
        CUE_VERTEX(1, face->v1);
        CUE_VERTEX(2, face->v2);
        CUE_VERTEX(3, face->v3);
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
            work->grey = MODEL_GREY(0, face->grey);
            gte_ldrgb(&work->grey);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, PRIM_POLY_FT4 | PRIM_TRANS);
            CUE_ADD(prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

static void* AddFacesG3(ModelCueWork* work, u8* pool, s32* list, s32 depth) {
    ModelFaceG3* face = (ModelFaceG3*)(list + 1);
    POLY_G3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; face++, i++) {
        CUE_VERTEX(0, face->v0);
        CUE_VERTEX(1, face->v1);
        CUE_VERTEX(2, face->v2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        PRIM_WORD(prim->r0) = face->rgb0;
        PRIM_WORD(prim->r1) = face->rgb1;
        PRIM_WORD(prim->r2) = face->rgb2;
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->rgb0, &face->rgb1, &face->rgb2);
            gte_lddp(depth);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            setlen(prim, 6);
            setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
            CUE_ADD(prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

static void* AddFacesG4(ModelCueWork* work, u8* pool, u16* list, s32 depth) {
    ModelFaceG4* face = (ModelFaceG4*)(list + 2);
    POLY_G4* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; face++, i++) {
        CUE_VERTEX(0, face->v0);
        CUE_VERTEX(1, face->v1);
        CUE_VERTEX(2, face->v2);
        CUE_VERTEX(3, face->v3);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        PRIM_WORD(prim->r0) = face->rgb0;
        PRIM_WORD(prim->r1) = face->rgb1;
        PRIM_WORD(prim->r2) = face->rgb2;
        PRIM_WORD(prim->r3) = face->rgb3;
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&work->otz);
            gte_ldrgb3(&face->rgb0, &face->rgb1, &face->rgb2);
            gte_lddp(depth);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            gte_ldrgb(&face->rgb3);
            gte_lddp(depth);
            gte_dpcs();
            gte_strgb(&prim->r3);
            setlen(prim, 8);
            setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
            CUE_ADD(prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddCuedModel(ModelCueWork* work, s32 depth) {
    s32* model = work->model;
    u8* pool = MODEL_POOL(model);
    void* list = pool + *model;

    work->tpage = *(u32*)list & 0xFFFF0000; // the word holds the number of faces and the page
    work->unused = 0;
    SetSpadStack(SPAD_STACK);
    list = AddFacesFT3(work, pool, list, depth);
    list = AddFacesFT4(work, pool, list, depth);
    list = AddFacesG3(work, pool, list, depth);
    AddFacesG4(work, pool, list, depth);
    ResetSpadStack();
    return work->prim;
}
