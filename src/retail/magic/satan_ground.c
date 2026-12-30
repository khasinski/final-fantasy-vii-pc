//! PSYQ=3.3 CC1=2.6.3
#include "satan_ground.h"
#include "spad_stack.h"
#include <inline_c.h>

static void* AddFacesFT3(GroundWork* work, u8* pool, u16* list, s32 depth) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    POLY_FT3* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 count = *list;
    s32 flags = work->flags;
    s32 grey;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            PRIM_HALF(prim->u2) = face->uv2;
            gte_stopz(&work->opz);
            if (work->opz > 0 || (flags & GROUND_BOTH_SIDES)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                gte_stotz(&work->otz);
                grey = face->grey;
                if (flags & GROUND_FADE_TO_GREY) {
                    gte_SetFarColor(grey, grey, grey);
                } else {
                    work->grey = (grey << 16) | (grey << 8) | grey;
                }
                gte_ldrgb(&work->grey);
                gte_lddp(depth);
                gte_dpcs();
                gte_strgb(&prim->r0);
                setcode(prim, PRIM_POLY_FT3);
                addPrim(&work->ot[work->otz >> shift], prim);
                prim++;
            }
        }
    }
    work->prim = prim;
    return face;
}

static void* AddFacesFT4(GroundWork* work, u8* pool, u16* list, s32 depth) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 2);
    s32 i;
    POLY_FT4* prim = work->prim;
    s32 shift = 14 - work->otLen;
    s32 count = *(s32*)list; // the whole word, needed by the compiler; the upper half is 0
    s32 flags = work->flags;
    s32 grey;

    for (i = 0; i < count; i++, face++) {
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        work->vertices[3] = *MODEL_VERTEX(pool, (u16)face->v3);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 9);
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            PRIM_HALF(prim->u2) = face->uv2;
            PRIM_HALF(prim->u3) = face->uv3;
            gte_stopz(&work->opz);
            if (work->opz > 0 || (flags & GROUND_BOTH_SIDES)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&work->vertices[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&work->otz);
                if (work->otz > 0) {
                    grey = face->grey;
                    if (flags & GROUND_FADE_TO_GREY) {
                        gte_SetFarColor(grey, grey, grey);
                    } else {
                        work->grey = (grey << 16) | (grey << 8) | grey;
                    }
                    gte_ldrgb(&work->grey);
                    gte_lddp(depth);
                    gte_dpcs();
                    gte_strgb(&prim->r0);
                    setcode(prim, PRIM_POLY_FT4);
                    addPrim(&work->ot[work->otz >> shift], prim);
                    prim++;
                }
            }
        }
    }
    work->prim = prim;
    return face;
}

void* MagicAddGround(GroundWork* work, s32 depth) {
    u8* pool = MODEL_POOL(work->model);
    void* list = pool + *work->model;

    work->tpage = *(u32*)list & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    list = AddFacesFT3(work, pool, list, depth);
    AddFacesFT4(work, pool, list, depth);
    ResetSpadStack();
    return work->prim;
}
