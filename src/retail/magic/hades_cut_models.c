//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>

// Two renderers for models of textured faces that show only a part of the model.
#define CUT_VERTEX(n, offset) ctx->v[n] = *MODEL_VERTEX(pool, offset)
#define CUT_UV(n, word) PRIM_HALF(ctx->uv[n]) = (word)

// The upper half of uv0: `uv0 >> 16` gives other code.
#define FACE_CLUT(face) (((u16*)&(face)->uv0)[1])

// Sends the prim of a face whose first three corners are in the GTE.
#define CUT_ADD_FT3(prim)                                                                                              \
    if (!(ctx->flag & GTE_CLIP_FLAGS)) {                                                                               \
        gte_nclip();                                                                                                   \
        gte_stopz(&ctx->opz);                                                                                          \
        if (ctx->opz > 0) {                                                                                            \
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);                                                               \
            gte_avsz3();                                                                                               \
            gte_stotz(&ctx->otz);                                                                                      \
            addPrim(&ctx->ot[ctx->otz >> shift], prim);                                                                \
            prim++;                                                                                                    \
        }                                                                                                              \
    }

#define CUT_ADD_FT4(prim)                                                                                              \
    if (!(ctx->flag & GTE_CLIP_FLAGS)) {                                                                               \
        gte_nclip();                                                                                                   \
        gte_stopz(&ctx->opz);                                                                                          \
        if (ctx->opz > 0) {                                                                                            \
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);                                                               \
            gte_ldv0(&ctx->v[3]);                                                                                      \
            gte_rtps();                                                                                                \
            gte_stsxy(&prim->x3);                                                                                      \
            gte_avsz4();                                                                                               \
            gte_stotz(&ctx->otz);                                                                                      \
            addPrim(&ctx->ot[ctx->otz >> shift], prim);                                                                \
            prim++;                                                                                                    \
        }                                                                                                              \
    }

// Leaves out the triangles whose first corner is at or below the height `floor` (y points down).
static void* AddTrianglesAbove(HadesDrawCtx* ctx, u8* pool, u16* list, s32 floor) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    POLY_FT3* prim = ctx->prim;
    s32 count = *list;
    s32 shift = 14 - ctx->otShift;

    for (i = 0; i < count; face++) {
        CUT_VERTEX(0, (u16)face->v0);
        i++;
        if (ctx->v[0].vy < floor) {
            CUT_VERTEX(1, (u16)face->v1);
            CUT_VERTEX(2, (u16)face->v2);
            gte_ldv3(&ctx->v[0], &ctx->v[1], &ctx->v[2]);
            gte_rtpt();
            PRIM_WORD(prim->r0) = (face->grey << 16) | (face->grey << 8) | face->grey;
            prim->tpage = ctx->tpage;
            prim->clut = FACE_CLUT(face);
            PRIM_HALF(prim->u0) = face->uv0;
            PRIM_HALF(prim->u1) = face->uv1;
            PRIM_HALF(prim->u2) = face->uv2;
            setPolyFT3(prim);
            gte_stflg(&ctx->flag);
            CUT_ADD_FT3(prim);
        }
    }
    ctx->prim = prim;
    return face;
}

// Cuts the quads at the height `floor`: corners 0 and 1 are one level of the model, 2 and 3 the other.
static void* AddQuadsAbove(HadesDrawCtx* ctx, u8* pool, s32* list, s32 floor) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 1);
    s32 i;
    POLY_FT4* prim = ctx->prim;
    s32 count = *list;
    s32 shift = 14 - ctx->otShift;
    s32 y0;
    s32 y2;
    s32 below;
    s32 value; // the grey, and a difference while cutting: one variable, as the registers show

    for (i = 0; i < count; i++, face++) {
        CUT_VERTEX(0, (u16)face->v0);
        CUT_VERTEX(1, (u16)face->v1);
        CUT_VERTEX(2, (u16)face->v2);
        CUT_VERTEX(3, (u16)face->v3);
        y0 = ctx->v[0].vy;
        y2 = ctx->v[2].vy;
        below = y0 >= floor;
        if (y2 >= floor) {
            below |= 2;
        }
        if (below != 3) {
            CUT_UV(0, face->uv0);
            CUT_UV(1, face->uv1);
            CUT_UV(2, face->uv2);
            CUT_UV(3, face->uv3);
            if (below == 1) {
                value = (floor - y2) * (ctx->uv[0].v - ctx->uv[2].v) / (y0 - y2);
                ctx->uv[0].v = ctx->uv[2].v + value;
                value = (floor - y2) * (ctx->uv[1].v - ctx->uv[3].v) / (y0 - y2);
                ctx->uv[1].v = ctx->uv[3].v + value;
                ctx->v[0].vy = ctx->v[1].vy = floor + 1;
            } else if (below == 2) {
                value = (floor - y0) * (ctx->uv[2].v - ctx->uv[0].v) / (y2 - y0);
                ctx->uv[2].v = ctx->uv[0].v + value;
                value = (floor - y0) * (ctx->uv[3].v - ctx->uv[1].v) / (y2 - y0);
                ctx->uv[3].v = ctx->uv[1].v + value;
                ctx->v[2].vy = ctx->v[3].vy = floor + 1;
            }
            gte_ldv3(&ctx->v[0], &ctx->v[1], &ctx->v[2]);
            gte_rtpt();
            value = face->grey;
            PRIM_WORD(prim->r0) = (value << 16) | (value << 8) | value;
            prim->tpage = ctx->tpage;
            prim->clut = FACE_CLUT(face);
            PRIM_HALF(prim->u0) = PRIM_HALF(ctx->uv[0]);
            PRIM_HALF(prim->u1) = PRIM_HALF(ctx->uv[1]);
            PRIM_HALF(prim->u2) = PRIM_HALF(ctx->uv[2]);
            PRIM_HALF(prim->u3) = PRIM_HALF(ctx->uv[3]);
            setPolyFT4(prim);
            gte_stflg(&ctx->flag);
            CUT_ADD_FT4(prim);
        }
    }
    ctx->prim = prim;
    return face;
}

// Draws the part of a model above the height `floor`.
void* MagicDrawPillarModel(HadesDrawCtx* ctx, s32 floor) {
    s32* model = ctx->model;
    u8* pool = MODEL_POOL(model);
    u16* list = (u16*)(pool + *model);

    ctx->tpage = list[1];
    SetSpadStack(SPAD_STACK);
    list = AddTrianglesAbove(ctx, pool, list, floor);
    AddQuadsAbove(ctx, pool, (s32*)list, floor);
    ResetSpadStack();
    return ctx->prim;
}

// The triangles are sectors with the centre in corner 2. They are cut at the distance `reach` from it.
static void* AddSectors(HadesDrawCtx* ctx, u8* pool, u16* list, s32 reach) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    s32 i;
    POLY_FT3* prim = ctx->prim;
    s32 count = *list;
    s32 shift = 14 - ctx->otShift;
    s32 length0;
    s32 length1;
    s32 x0, z0, x1, z1;
    s32 value; // the grey, and a difference while cutting: one variable, as the registers show

    for (i = 0; i < count; face++) {
        CUT_VERTEX(0, (u16)face->v0);
        CUT_VERTEX(1, (u16)face->v1);
        CUT_VERTEX(2, (u16)face->v2);
        CUT_UV(0, face->uv0);
        CUT_UV(1, face->uv1);
        CUT_UV(2, face->uv2);
        ctx->ray0.vx = ctx->v[0].vx - ctx->v[2].vx;
        ctx->ray0.vy = 0;
        ctx->ray0.vz = ctx->v[0].vz - ctx->v[2].vz;
        length0 = SquareRoot0(VectorNormal(&ctx->ray0, &ctx->ray0));
        ctx->ray1.vx = ctx->v[1].vx - ctx->v[2].vx;
        ctx->ray1.vy = 0;
        ctx->ray1.vz = ctx->v[1].vz - ctx->v[2].vz;
        length1 = SquareRoot0(VectorNormal(&ctx->ray1, &ctx->ray1));
        if (reach < length0) {
            x0 = reach * ctx->ray0.vx;
            z0 = reach * ctx->ray0.vz;
            x1 = reach * ctx->ray1.vx;
            z1 = reach * ctx->ray1.vz;
            ctx->v[0].vx = ctx->v[2].vx + (x0 >> 12);
            ctx->v[0].vz = ctx->v[2].vz + (z0 >> 12);
            ctx->v[1].vx = ctx->v[2].vx + (x1 >> 12);
            ctx->v[1].vz = ctx->v[2].vz + (z1 >> 12);
            value = reach * (ctx->uv[0].u - ctx->uv[2].u) / length0;
            ctx->uv[0].u = ctx->uv[2].u + value;
            value = reach * (ctx->uv[0].v - ctx->uv[2].v) / length0;
            ctx->uv[0].v = ctx->uv[2].v + value;
            value = reach * (ctx->uv[1].u - ctx->uv[2].u) / length1;
            ctx->uv[1].u = ctx->uv[2].u + value;
            value = reach * (ctx->uv[1].v - ctx->uv[2].v) / length1;
            ctx->uv[1].v = ctx->uv[2].v + value;
        }
        gte_ldv3(&ctx->v[0], &ctx->v[1], &ctx->v[2]);
        gte_rtpt();
        value = face->grey;
        PRIM_WORD(prim->r0) = (value << 16) | (value << 8) | value;
        prim->tpage = ctx->tpage;
        prim->clut = FACE_CLUT(face);
        PRIM_HALF(prim->u0) = PRIM_HALF(ctx->uv[0]);
        PRIM_HALF(prim->u1) = PRIM_HALF(ctx->uv[1]);
        PRIM_HALF(prim->u2) = PRIM_HALF(ctx->uv[2]);
        setPolyFT3(prim);
        gte_stflg(&ctx->flag);
        i++;
        CUT_ADD_FT3(prim);
    }
    ctx->prim = prim;
    return face;
}

// The original passes `reach`, but the function does not use it.
static void* AddQuads(HadesDrawCtx* ctx, u8* pool, s32* list, s32 reach) {
    ModelFaceFT4* face = (ModelFaceFT4*)(list + 1);
    s32 i;
    POLY_FT4* prim = ctx->prim;
    s32 count = *list;
    s32 shift = 14 - ctx->otShift;

    for (i = 0; i < count; face++) {
        CUT_VERTEX(0, (u16)face->v0);
        CUT_VERTEX(1, (u16)face->v1);
        CUT_VERTEX(2, (u16)face->v2);
        CUT_VERTEX(3, (u16)face->v3);
        gte_ldv3(&ctx->v[0], &ctx->v[1], &ctx->v[2]);
        gte_rtpt();
        PRIM_WORD(prim->r0) = (face->grey << 16) | (face->grey << 8) | face->grey;
        prim->tpage = ctx->tpage;
        prim->clut = FACE_CLUT(face);
        PRIM_HALF(prim->u0) = face->uv0;
        PRIM_HALF(prim->u1) = face->uv1;
        PRIM_HALF(prim->u2) = face->uv2;
        PRIM_HALF(prim->u3) = face->uv3;
        setPolyFT4(prim);
        gte_stflg(&ctx->flag);
        i++;
        CUT_ADD_FT4(prim);
    }
    ctx->prim = prim;
    return face;
}

// Draws the top of a disc up to the distance `reach` from its centre. The quads, its rim, are always drawn whole.
void* MagicDrawDiscModel(HadesDrawCtx* ctx, s32 reach) {
    s32* model = ctx->model;
    u8* pool = MODEL_POOL(model);
    u16* list = (u16*)(pool + *model);

    ctx->tpage = list[1];
    SetSpadStack(SPAD_STACK);
    list = AddSectors(ctx, pool, list, reach);
    AddQuads(ctx, pool, (s32*)list, reach);
    ResetSpadStack();
    return ctx->prim;
}
