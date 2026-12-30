//! PSYQ=3.3 CC1=2.6.3
#include "model_flat.h"
#include "spad_stack.h"
#include <inline_c.h>

// Draws a model as it is: textured faces semi-transparent in their own colours, gouraud faces solid
// in their own colours. Faces that look away are left out.
#define FLAT_VERTEX(n, offset) work->vertices[n] = *MODEL_VERTEX(pool, (u16)(offset))
#define FLAT_ADD(prim) addPrim(&work->ot[work->otz >> shift], prim)

static void* AddFacesFT3(ModelFlatWork* work, u8* pool, u16* list) {
    u32 rgb = MODEL_GREY(PRIM_POLY_FT3 | PRIM_TRANS, 0x80);
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 faces = work->faces;
    POLY_FT3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, faces++, face++) {
        FLAT_VERTEX(0, face->v0);
        FLAT_VERTEX(1, face->v1);
        FLAT_VERTEX(2, face->v2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        PRIM_WORD(prim->r0) = rgb;
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_nclip();
        PRIM_HALF(prim->u2) = face->uv2;
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            FLAT_ADD(prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

static void* AddFacesFT4(ModelFlatWork* work, u8* pool, u16* list) {
    u32 rgb = MODEL_GREY(PRIM_POLY_FT4 | PRIM_TRANS, 0x80);
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 faces = work->faces;
    POLY_FT4* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, faces++, face++) {
        FLAT_VERTEX(0, face->v0);
        FLAT_VERTEX(1, face->v1);
        FLAT_VERTEX(2, face->v2);
        FLAT_VERTEX(3, face->v3);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 9);
        PRIM_WORD(prim->r0) = rgb;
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
            FLAT_ADD(prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

static void* AddFacesG3(ModelFlatWork* work, u8* pool, s32* list) {
    ModelFaceG3* face = (ModelFaceG3*)(list + 1);
    s32 faces = work->faces;
    POLY_G3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, faces++, face++) {
        FLAT_VERTEX(0, face->v0);
        FLAT_VERTEX(1, face->v1);
        FLAT_VERTEX(2, face->v2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        PRIM_WORD(prim->r0) = face->rgb0;
        PRIM_WORD(prim->r1) = face->rgb1;
        PRIM_WORD(prim->r2) = face->rgb2;
        setPolyG3(prim);
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&work->otz);
            FLAT_ADD(prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

static void* AddFacesG4(ModelFlatWork* work, u8* pool, u16* list) {
    ModelFaceG4* face = (ModelFaceG4*)(list + 2);
    s32 faces = work->faces;
    POLY_G4* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, faces++, face++) {
        FLAT_VERTEX(0, face->v0);
        FLAT_VERTEX(1, face->v1);
        FLAT_VERTEX(2, face->v2);
        FLAT_VERTEX(3, face->v3);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        PRIM_WORD(prim->r0) = face->rgb0;
        PRIM_WORD(prim->r1) = face->rgb1;
        PRIM_WORD(prim->r2) = face->rgb2;
        PRIM_WORD(prim->r3) = face->rgb3;
        setPolyG4(prim);
        gte_nclip();
        gte_stopz(&work->opz);
        if (work->opz > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&work->vertices[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&work->otz);
            FLAT_ADD(prim);
            prim++;
        }
    }
    work->faces = faces;
    work->prim = prim;
    return face;
}

void* MagicAddFlatModel(ModelFlatWork* work) {
    s32* model = work->model;
    u8* pool = MODEL_POOL(model);
    void* list = pool + *model;

    work->tpage = *(u32*)list & 0xFFFF0000; // the word holds the number of faces and the page
    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    list = AddFacesFT3(work, pool, list);
    list = AddFacesFT4(work, pool, list);
    list = AddFacesG3(work, pool, list);
    AddFacesG4(work, pool, list);
    ResetSpadStack();
    return work->prim;
}
