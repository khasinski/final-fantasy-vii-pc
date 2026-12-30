//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"
#include "model_prims.h"
#include "effect_data.h"
#include <inline_o.h>

#define TUNNEL_TPAGE PAGE(1, 768, 0)

#define FLIP_V(poly, field) (poly)->field = ~((poly)->field + 2)

// Corners of the current face, in the scratchpad.
extern SVECTOR* g_MagicScrollCorners;

static inline void ScrollCorner(SVECTOR* out, SVECTOR* in, s32 offset) {
    out->vx = in->vx;
    out->vy = in->vy + offset;
    out->vz = in->vz;
}

// Adds the textured quads of a model that is moved up or down. Those that reach under the ground go behind the scene,
// the others in front of it. With flip the texture is upside down.
static inline void* AddScrolledModel(ModelRenderDesc* desc, ModelPrimPtr prim, s32 offset, s32 flip) {
    s32 flag;
    s32 opz;
    u32 grey;
    u16 tpage;
    s32 i;
    s32 count;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    OT_TYPE* ot;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    face.list++; // no triangles
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft4->v0);
        v1 = MODEL_VERTEX(pool, face.ft4->v1);
        v2 = MODEL_VERTEX(pool, face.ft4->v2);
        ScrollCorner(&g_MagicScrollCorners[0], v0, offset);
        ScrollCorner(&g_MagicScrollCorners[1], v1, offset);
        ScrollCorner(&g_MagicScrollCorners[2], v2, offset);
        gte_ldv3(&g_MagicScrollCorners[0], &g_MagicScrollCorners[1], &g_MagicScrollCorners[2]);
        gte_rtpt();
        if (g_MagicScrollCorners[0].vy > 0 || g_MagicScrollCorners[1].vy > 0 || g_MagicScrollCorners[2].vy > 0) {
            ot = g_CurrentDb->otShadow;
        } else {
            ot = &g_CurrentDb->otFront[1];
        }
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz >= 0) {
                gte_stsxy3(&prim.ft4->x0, &prim.ft4->x1, &prim.ft4->x2);
                g_MagicScrollCorners[3].vx = MODEL_VERTEX(pool, face.ft4->v3)->vx;
                g_MagicScrollCorners[3].vy = MODEL_VERTEX(pool, face.ft4->v3)->vy + offset;
                g_MagicScrollCorners[3].vz = MODEL_VERTEX(pool, face.ft4->v3)->vz;
                gte_ldv0(&g_MagicScrollCorners[3]);
                gte_rtps();
                gte_stsxy(&prim.ft4->x3);
                setlen(prim.ft4, 9);
                addPrim(ot, prim.next);
                PRIM_WORD(prim.ft4->u0) = face.ft4->uv0;
                PRIM_HALF(prim.ft4->u1) = face.ft4->uv1;
                PRIM_HALF(prim.ft4->u2) = face.ft4->uv2;
                PRIM_HALF(prim.ft4->u3) = face.ft4->uv3;
                if (flip) {
                    FLIP_V(prim.ft4, v0);
                    FLIP_V(prim.ft4, v1);
                    FLIP_V(prim.ft4, v2);
                    FLIP_V(prim.ft4, v3);
                }
                prim.ft4->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    grey = face.ft4->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT4, grey);
                    if (desc->color != 0) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->color);
                        gte_dpcs();
                        gte_strgb(&prim.ft4->r0);
                        prim.ft4->code = PRIM_POLY_FT4;
                    } else {
                        PRIM_WORD(prim.ft4->r0) = grey;
                    }
                } else {
                    grey = (u8)desc->color;
                    PRIM_WORD(prim.ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, grey);
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.ft4->code |= PRIM_TRANS;
                }
                prim.ft4++;
            }
        }
        face.ft4++;
    }
    return prim.next;
}

// The original passes `unused` and `shift`, but the function does not use them.
void* MagicAddScrolledModel(ModelRenderDesc* desc, OT_TYPE* unused, s32 shift, void* buffer, s32 offset, s32 flip) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddScrolledModel(desc, prim, offset, flip);
}

typedef union {
    void* next;
    POLY_F3* f3;
} ShardPtr;

extern LooseFaceWork* g_MagicShardWork; // in the scratchpad

// Adds the textured triangles of a model as plain ones that turn around their own centres: each has a matrix and
// a color of its own.
static inline void* AddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, ShardPtr prim, MATRIX* matrix, u32* color) {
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

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        CENTER_FACE(g_MagicShardWork, v0, v1, v2);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        matrix++;
        gte_ldv3(&g_MagicShardWork->corners[0], &g_MagicShardWork->corners[1], &g_MagicShardWork->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz > 0) {
                gte_avsz3();
                setlen(prim.f3, 4);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.f3->x0, &prim.f3->x1, &prim.f3->x2);
                PRIM_WORD(prim.f3->r0) = *color;
                prim.f3++;
            }
        }
        color++;
        face.ft3++;
    }
    return prim.next;
}

void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* matrix, u32* color) {
    ShardPtr prim;

    prim.next = buffer;
    return AddShards(desc, ot, shift, prim, matrix, color);
}

// Work of the shifted model, in the scratchpad.
typedef struct {
    SVECTOR corners[4];
    DVECTOR screen[4];
} KnightShiftWork;

extern KnightShiftWork* g_MagicShiftWork;

#define ALL_CORNERS(axis, test)                                                                                        \
    (g_MagicShiftWork->screen[0].axis test && g_MagicShiftWork->screen[1].axis test &&                                 \
     g_MagicShiftWork->screen[2].axis test && g_MagicShiftWork->screen[3].axis test)

static inline void ShiftCorner(SVECTOR* out, SVECTOR* in, s16 offset) {
    out->vx = in->vx;
    out->vy = in->vy;
    out->vz = offset + in->vz;
}

// Adds the textured quads of a model that is moved along z. They get TUNNEL_TPAGE instead of the page of the model and
// a u twice as large. Quads that lie wholly beyond one side of the view are left out.
static inline void* AddShiftedModel(MovedModelRenderDesc* desc, OT_TYPE* ot, s32 shift, ModelPrimPtr prim) {
    SVECTOR unused[4]; // the original reserves this space
    s32 flag;
    s32 opz;
    s32 otz;
    u32 grey;
    s32 i;
    s32 count;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    s16 offset;

    pool = MODEL_POOL(desc->base.model);
    face.list = (s16*)(pool + desc->base.model[0]);
    face.list += 2; // no triangles
    count = *face.list;
    face.list += 2;
    offset = desc->faceOffsets->vz;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft4->v0);
        v1 = MODEL_VERTEX(pool, face.ft4->v1);
        v2 = MODEL_VERTEX(pool, face.ft4->v2);
        ShiftCorner(&g_MagicShiftWork->corners[0], v0, offset);
        ShiftCorner(&g_MagicShiftWork->corners[1], v1, offset);
        ShiftCorner(&g_MagicShiftWork->corners[2], v2, offset);
        gte_ldv3(&g_MagicShiftWork->corners[0], &g_MagicShiftWork->corners[1], &g_MagicShiftWork->corners[2]);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->base.flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz >= 0) {
                gte_stsxy3(&g_MagicShiftWork->screen[0], &g_MagicShiftWork->screen[1], &g_MagicShiftWork->screen[2]);
                g_MagicShiftWork->corners[3].vx = MODEL_VERTEX(pool, face.ft4->v3)->vx;
                g_MagicShiftWork->corners[3].vy = MODEL_VERTEX(pool, face.ft4->v3)->vy;
                g_MagicShiftWork->corners[3].vz = offset + MODEL_VERTEX(pool, face.ft4->v3)->vz;
                gte_ldv0(&g_MagicShiftWork->corners[3]);
                gte_rtps();
                gte_stsxy(&g_MagicShiftWork->screen[3]);
                if (ALL_CORNERS(vx, < 0) || ALL_CORNERS(vx, > VIEW_WIDTH) || ALL_CORNERS(vy, < 0) ||
                    ALL_CORNERS(vy, > VIEW_HEIGHT)) {
                    face.ft4++;
                    continue;
                }
                PRIM_WORD(prim.ft4->x0) = PRIM_WORD(g_MagicShiftWork->screen[0]);
                PRIM_WORD(prim.ft4->x1) = PRIM_WORD(g_MagicShiftWork->screen[1]);
                PRIM_WORD(prim.ft4->x2) = PRIM_WORD(g_MagicShiftWork->screen[2]);
                PRIM_WORD(prim.ft4->x3) = PRIM_WORD(g_MagicShiftWork->screen[3]);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.ft4, 9);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                PRIM_WORD(prim.ft4->u0) = face.ft4->uv0;
                PRIM_HALF(prim.ft4->u1) = face.ft4->uv1;
                PRIM_HALF(prim.ft4->u2) = face.ft4->uv2;
                PRIM_HALF(prim.ft4->u3) = face.ft4->uv3;
                prim.ft4->u0 *= 2;
                prim.ft4->u1 *= 2;
                prim.ft4->u2 *= 2;
                prim.ft4->u3 *= 2;
                if (desc->base.flags & MODEL_FLIP_V) {
                    FLIP_V(prim.ft4, v0);
                    FLIP_V(prim.ft4, v1);
                    FLIP_V(prim.ft4, v2);
                    FLIP_V(prim.ft4, v3);
                }
                prim.ft4->tpage = TUNNEL_TPAGE;
                if (desc->base.flags & MODEL_DEPTH_CUE) {
                    grey = face.ft4->grey;
                    grey = MODEL_GREY(PRIM_POLY_FT4, grey);
                    if (desc->base.color != 0) {
                        gte_ldrgb(&grey);
                        gte_lddp(desc->base.color);
                        gte_dpcs();
                        gte_strgb(&prim.ft4->r0);
                        prim.ft4->code = PRIM_POLY_FT4;
                    } else {
                        PRIM_WORD(prim.ft4->r0) = grey;
                    }
                } else {
                    grey = (u8)desc->base.color;
                    PRIM_WORD(prim.ft4->r0) = MODEL_GREY(PRIM_POLY_FT4, grey);
                }
                if (desc->base.flags & MODEL_SEMI_TRANS) {
                    prim.ft4->code |= PRIM_TRANS;
                }
                prim.ft4++;
            }
        }
        face.ft4++;
    }
    return prim.next;
}

void* MagicAddShiftedModel(MovedModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer) {
    ModelPrimPtr prim;

    prim.next = buffer;
    return AddShiftedModel(desc, ot, shift, prim);
}
