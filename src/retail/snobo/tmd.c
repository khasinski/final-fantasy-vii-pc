//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "prims.h"
#include "tmd.h"
#include <inline_o.h>

typedef struct {
    /* 0x00 */ u32 pad00;
    /* 0x04 */ u32 rgb0;
    /* 0x08 */ u32 rgb1;
    /* 0x0C */ u32 rgb2;
    /* 0x10 */ u16 v0;
    /* 0x12 */ u16 v1;
    /* 0x14 */ u16 v2;
    /* 0x16 */ u16 pad16;
} SnowTmdG3;

typedef struct {
    /* 0x00 */ u32 pad00;
    /* 0x04 */ u16 uv0;
    /* 0x06 */ u16 clut;
    /* 0x08 */ u32 uv1Tpage;
    /* 0x0C */ u32 uv2Pad;
    /* 0x10 */ u32 pad10;
    /* 0x14 */ u16 v0;
    /* 0x16 */ u16 v1;
    /* 0x18 */ u16 v2;
    /* 0x1A */ u16 pad1A;
} SnowTmdFt3;

#define SNOW_TMD_RELOCATED 0x80000000

// Takes the work area, the triangles in the format of the function and their number.
typedef void (*SnowTmdDrawFunc)();
extern SnowTmdDrawFunc g_SnowTmdDrawFuncs[];

void SnowDrawTmdObject(SnowTmdCtx* ctx);

// Turns the offsets from the table of objects into pointers, only once for a file.
void SnowRelocateTmd(SnowTmdHeader* model) {
    SnowTmdObj* obj;
    s32 count;
    u32 base;

    if (!(model->flags & SNOW_TMD_RELOCATED)) {
        obj = model->objs;
        base = HostWord(obj);
        for (count = model->count; --count != -1; ++obj) {
            obj->verts += base;
            obj->norms += base;
            obj->prims += base;
        }
        model->flags |= SNOW_TMD_RELOCATED;
    }
}

// Draws the models that wait in the queue and returns the next free place for primitives.
void* SnowDrawTmdQueue(SnowTmdHeader* tmdData, OT_TYPE* ot, void* primBuf) {
    SnowTmdCtx* ctx;
    SnowTmdQueueItem* item;
    s32 count;

    ctx = (SnowTmdCtx*)SNOW_SCRATCH;
    gte_SetFarColor(0xFF, 0xFF, 0xFF);
    item = g_SnowTmdQueue;
    count = g_SnowTmdQueueCount;
    ctx->tmdData = tmdData;
    ctx->ot = ot;
    ctx->prim = primBuf;

    while (--count != -1) {
        ctx->objIdx = item->objIdx;
        ctx->drawMode = item->drawMode;
        ctx->flags = item->flags;
        switch (item->xformMode) {
        case SNOW_XFORM_FULL:
            gte_SetRotMatrix(&item->mat);
        case SNOW_XFORM_MOVE:
            gte_SetTransMatrix(&item->mat);
            break;
        }
        SnowDrawTmdObject(ctx);
        item++;
    }

    g_SnowTmdQueueCount = 0;
    return ctx->prim;
}

// Transforms the vertices of a model and draws its triangles, all in the same way. A model with more vertices than the
// work area holds is left out.
void SnowDrawTmdObject(SnowTmdCtx* ctx) {
    SnowTmdHeader* hdr;
    SnowTmdObj* obj;
    SVECTOR* v;
    s32 nVerts;
    u32* xyDst;
    u32* zDst;

    xyDst = ctx->xy;
    zDst = ctx->z;
    // Moves the header itself: with an index into the objects this gives other code.
    hdr = (SnowTmdHeader*)((u8*)ctx->tmdData + ctx->objIdx * sizeof(SnowTmdObj));
    obj = &hdr->objs[0];
    nVerts = hdr->objs[0].nVerts;
    v = HostPtr(hdr->objs[0].verts);
    if (nVerts > SNOW_TMD_VERTICES) {
        return;
    }
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsxy3(&xyDst[0], &xyDst[1], &xyDst[2]);
    xyDst += 3;
    gte_stsz3c(zDst);
    while ((nVerts -= 3) > 0) {
        v += 3;
        zDst += 3;
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&xyDst[0], &xyDst[1], &xyDst[2]);
        xyDst += 3;
        gte_stsz3c(zDst);
    }
    // The original reads only the low half of the way of drawing.
    g_SnowTmdDrawFuncs[(u16)ctx->drawMode](ctx, HostPtr(obj->prims), obj->nPrims);
}

void SnowDrawTmdG3(SnowTmdCtx* ctx, SnowTmdG3* tmd, s32 count) {
    u32* xyBuf;
    u32* zBuf;
    SnowShadedTriangle* prim;

    xyBuf = ctx->xy;
    zBuf = ctx->z;
    prim = ctx->prim;

    while (--count != -1) {
        u32 v0 = tmd->v0;
        u32 v2 = tmd->v2;
        u32 v1 = tmd->v1;

        gte_ldsxy3(xyBuf[v0], xyBuf[v1], xyBuf[v2]);
        gte_nclip();
        gte_stopz(&ctx->otz);
        if (ctx->otz > 0) {
            gte_ldsz3(zBuf[v0], zBuf[v1], zBuf[v2]);
            gte_avsz3();
            gte_stotz(&ctx->otz);
            if ((u32)(ctx->otz - 1) < SNOW_OT_SIZE - 1) {
                SNOW_SET_TAG(prim, 6);
                prim->points[0].xy = xyBuf[v0];
                prim->points[1].xy = xyBuf[v1];
                prim->points[2].xy = xyBuf[v2];
                prim->points[0].colorCode = tmd->rgb0;
                prim->points[1].colorCode = tmd->rgb1;
                prim->points[2].colorCode = tmd->rgb2;
                addPrim(&ctx->ot[ctx->otz], prim);
                prim++;
            }
        }
        tmd++;
    }
    ctx->prim = prim;
}

void SnowDrawTmdG3Glow(SnowTmdCtx* ctx, SnowTmdG3* tmd, s32 count) {
    u32* xyBuf;
    u32* zBuf;
    SnowShadedTriangle* prim;
    u32 dpq;

    xyBuf = ctx->xy;
    zBuf = ctx->z;
    prim = ctx->prim;
    dpq = ctx->flags;

    while (--count != -1) {
        u32 v0 = tmd->v0;
        u32 v2 = tmd->v2;
        u32 v1 = tmd->v1;

        gte_ldsxy3(xyBuf[v0], xyBuf[v1], xyBuf[v2]);
        gte_nclip();
        gte_stopz(&ctx->otz);
        if (ctx->otz > 0) {
            gte_ldsz3(zBuf[v0], zBuf[v1], zBuf[v2]);
            gte_avsz3();
            gte_stotz(&ctx->otz);
            if ((u32)(ctx->otz - 1) < SNOW_OT_SIZE - 1) {
                SNOW_SET_TAG(prim, 6);
                prim->points[0].xy = xyBuf[v0];
                prim->points[1].xy = xyBuf[v1];
                prim->points[2].xy = xyBuf[v2];
                gte_ldrgb3(&tmd->rgb2, &tmd->rgb1, &tmd->rgb0);
                gte_lddp(dpq);
                gte_dpct();
                gte_strgb3(&prim->points[2].colorCode, &prim->points[1].colorCode, &prim->points[0].colorCode);
                addPrim(&ctx->ot[ctx->otz], prim);
                prim++;
            }
        }
        tmd++;
    }
    ctx->prim = prim;
}

void SnowDrawTmdFt3(SnowTmdCtx* ctx, SnowTmdFt3* tmd, s32 count) {
    u32* xyBuf;
    u32* zBuf;
    u32 clut;
    u32 rgbCode;
    SnowTexturedTriangle* prim;

    xyBuf = ctx->xy;
    zBuf = ctx->z;
    clut = ctx->flags << 16;
    rgbCode = (ctx->flags & 0xFFFF0000) | 0x25000000;
    if (clut == 0) {
        clut = tmd->clut << 16;
    }
    prim = ctx->prim;

    while (--count != -1) {
        u32 v0 = tmd->v0;
        u32 v2 = tmd->v2;
        u32 v1 = tmd->v1;

        gte_ldsxy3(xyBuf[v0], xyBuf[v1], xyBuf[v2]);
        gte_nclip();
        gte_stopz(&ctx->otz);
        if (ctx->otz > 0) {
            gte_ldsz3(zBuf[v0], zBuf[v1], zBuf[v2]);
            gte_avsz3();
            gte_stotz(&ctx->otz);
            if ((u32)(ctx->otz - 1) < SNOW_OT_SIZE - 1) {
                SNOW_SET_TAG(prim, 7);
                prim->colorCode = rgbCode;
                prim->points[0].xy = xyBuf[v0];
                prim->points[1].xy = xyBuf[v1];
                prim->points[2].xy = xyBuf[v2];
                prim->points[0].uv = tmd->uv0 | clut;
                prim->points[1].uv = tmd->uv1Tpage;
                prim->points[2].uv = tmd->uv2Pad;
                addPrim(&ctx->ot[ctx->otz], prim);
                prim++;
            }
        }
        tmd++;
    }
    ctx->prim = prim;
}

void SnowDrawTmdG3SemiTrans(SnowTmdCtx* ctx, SnowTmdG3* tmd, s32 count) {
    u32* xyBuf;
    u32* zBuf;
    u32 tpageCode;
    SnowShadedTriangle* prim;

    xyBuf = ctx->xy;
    zBuf = ctx->z;
    prim = ctx->prim;
    tpageCode = 0xE1000200 | ((ctx->flags & 3) << 5);

    while (--count != -1) {
        u32 v0 = tmd->v0;
        u32 v2 = tmd->v2;
        u32 v1 = tmd->v1;

        gte_ldsxy3(xyBuf[v0], xyBuf[v1], xyBuf[v2]);
        gte_nclip();
        gte_stopz(&ctx->otz);
        if (ctx->otz > 0) {
            gte_ldsz3(zBuf[v0], zBuf[v1], zBuf[v2]);
            gte_avsz3();
            gte_stotz(&ctx->otz);
            if ((u32)(ctx->otz - 1) < SNOW_OT_SIZE - 1) {
                SnowDrawMode* tp;

                SNOW_SET_TAG(prim, 6);
                prim->points[0].xy = xyBuf[v0];
                prim->points[1].xy = xyBuf[v1];
                prim->points[2].xy = xyBuf[v2];
                prim->points[0].colorCode = tmd->rgb0 | SNOW_SEMI_TRANS;
                prim->points[1].colorCode = tmd->rgb1;
                prim->points[2].colorCode = tmd->rgb2;
                addPrim(&ctx->ot[ctx->otz], prim);
                prim++;

                tp = (SnowDrawMode*)prim;
                SNOW_SET_TAG(tp, 1);
                tp->mode = tpageCode;
                addPrim(&ctx->ot[ctx->otz], tp);
                prim = (SnowShadedTriangle*)(tp + 1);
            }
        }
        tmd++;
    }
    ctx->prim = prim;
}

SnowTmdDrawFunc g_SnowTmdDrawFuncs[4] = {
    [SNOW_DRAW_G3] = SnowDrawTmdG3,
    [SNOW_DRAW_G3_GLOW] = SnowDrawTmdG3Glow,
    [SNOW_DRAW_FT3] = SnowDrawTmdFt3,
    [SNOW_DRAW_G3_SEMI_TRANS] = SnowDrawTmdG3SemiTrans,
};
