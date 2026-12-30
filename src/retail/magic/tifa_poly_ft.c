//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

// The faces of model_prims.h, but the offsets of the vertices are unsigned here: with the types from there the code
// differs.
typedef struct {
    u16 v0;
    u16 v1;
    u16 v2;
    u8 grey;
    u8 attr;
    u32 uv0; // with the clut
    u16 uv1;
    u16 uv2;
} TifaFT3Face;

typedef struct {
    u16 count;
    u16 tpage;
    TifaFT3Face faces[1];
} TifaFT3List;

typedef struct {
    u16 v0;
    u16 v1;
    u16 v2;
    u16 v3;
    u32 uv0; // with the clut
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u8 grey;
    u8 attr;
} TifaFT4Face;

typedef struct {
    s32 count;
    TifaFT4Face faces[1];
} TifaFT4List;

// Both add the faces of a list and return its end, where the next list begins.
void* MagicAddFT3ModelPrims(TifaDrawCtx* ctx, u8* vertices, TifaFT3List* list, s32 depthCue) {
    POLY_FT3* prim = ctx->prim;
    TifaFT3Face* face = list->faces;
    s32 count = list->count;
    s32 shift = 14 - ctx->otShift;
    s32 flags = ctx->flags;
    u32 grey;
    s32 i;

    for (i = 0; i < count; i++, face++) {
        gte_ldv3(vertices + face->v0, vertices + face->v1, vertices + face->v2);
        gte_rtpt();
        setlen(prim, 7);
        PRIM_WORD(prim->u1) = face->uv1 | ctx->tpageFlags;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_stflg(&ctx->flag);
        if (!(ctx->flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            PRIM_HALF(prim->u2) = face->uv2;
            gte_stopz(&ctx->opz);
            if (ctx->opz > 0 || (flags & DRAW_BOTH_SIDES)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                gte_stotz(&ctx->otz);
                grey = face->grey;
                if (flags & DRAW_FADE_TO_GREY) {
                    gte_SetFarColor(grey, grey, grey);
                } else {
                    ctx->color = (grey << 16) | (grey << 8) | grey;
                }
                gte_ldrgb(&ctx->color);
                gte_lddp(depthCue);
                gte_dpcs();
                gte_strgb(&prim->r0);
                setcode(prim, PRIM_POLY_FT3);
                addPrim(&ctx->ot[ctx->otz >> shift], prim);
                prim++;
            }
        }
    }
    ctx->prim = prim;
    return face;
}

void* MagicAddFT4ModelPrims(TifaDrawCtx* ctx, u8* vertices, TifaFT4List* list, s32 depthCue) {
    POLY_FT4* prim = ctx->prim;
    TifaFT4Face* face = list->faces;
    s32 count = list->count;
    s32 shift = 14 - ctx->otShift;
    s32 flags = ctx->flags;
    u32 grey;
    s32 i;

    for (i = 0; i < count; i++, face++) {
        gte_ldv3(vertices + face->v0, vertices + face->v1, vertices + face->v2);
        gte_rtpt();
        ctx->origin = *MODEL_VERTEX(vertices, face->v3);
        setlen(prim, 9);
        PRIM_WORD(prim->u1) = face->uv1 | ctx->tpageFlags;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_stflg(&ctx->flag);
        if (!(ctx->flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            PRIM_HALF(prim->u2) = face->uv2;
            PRIM_HALF(prim->u3) = face->uv3;
            gte_stopz(&ctx->opz);
            if (ctx->opz > 0 || (flags & DRAW_BOTH_SIDES)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&ctx->origin);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&ctx->otz);
                grey = face->grey;
                if (flags & DRAW_FADE_TO_GREY) {
                    gte_SetFarColor(grey, grey, grey);
                } else {
                    ctx->color = (grey << 16) | (grey << 8) | grey;
                }
                gte_ldrgb(&ctx->color);
                gte_lddp(depthCue);
                gte_dpcs();
                gte_strgb(&prim->r0);
                setcode(prim, PRIM_POLY_FT4);
                addPrim(&ctx->ot[ctx->otz >> shift], prim);
                prim++;
            }
        }
    }
    ctx->prim = prim;
    return face;
}

// Draws the textured faces of ctx->model with the matrix that is set.
void* MagicDrawTexturedModel(TifaDrawCtx* ctx, s32 depthCue) {
    u8* verts = MODEL_POOL(ctx->model);
    s32* list = (s32*)(verts + ctx->model[0]);

    ctx->tpageFlags = list[0] & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    list = MagicAddFT3ModelPrims(ctx, verts, (TifaFT3List*)list, depthCue);
    MagicAddFT4ModelPrims(ctx, verts, (TifaFT4List*)list, depthCue);
    ResetSpadStack();
    return ctx->prim;
}
