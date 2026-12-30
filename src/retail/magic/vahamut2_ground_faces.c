//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"
#include "model_prims.h"
#include <inline_o.h>

extern Vahamut2FaceWork* g_MagicFaceWork;

// Moves a corner of the face so that the face turns around its middle.
#define SET_CORNER(n, corner)                                                                                          \
    g_MagicFaceWork->corners[n].vx = corner->vx - g_MagicFaceWork->middle.vx;                                          \
    g_MagicFaceWork->corners[n].vy = corner->vy - g_MagicFaceWork->middle.vy;                                          \
    g_MagicFaceWork->corners[n].vz = corner->vz - g_MagicFaceWork->middle.vz

// Draws the textured faces of a model, each with its own matrix.
void* MagicAddGroundFaces(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* matrix) {
    ModelPrimPtr prim;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;
    SVECTOR* v3;
    s32 count;
    s32 i;
    u16 tpage;
    u32 grey;

    SetFarColor(0, 0, 0);
    prim.next = buffer;
    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    count = *face.list++;
    tpage = desc->tpage | (*face.list++ & MODEL_TPAGE_MASK);

    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft3->v0);
        v1 = MODEL_VERTEX(pool, face.ft3->v1);
        v2 = MODEL_VERTEX(pool, face.ft3->v2);
        g_MagicFaceWork->middle.vx = (v0->vx + v1->vx + v2->vx) / 3;
        g_MagicFaceWork->middle.vy = (v0->vy + v1->vy + v2->vy) / 3;
        g_MagicFaceWork->middle.vz = (v0->vz + v1->vz + v2->vz) / 3;
        SET_CORNER(0, v0);
        SET_CORNER(1, v1);
        SET_CORNER(2, v2);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        matrix++;
        gte_ldv3(&g_MagicFaceWork->corners[0], &g_MagicFaceWork->corners[1], &g_MagicFaceWork->corners[2]);
        gte_rtpt();
        gte_stflg(&g_MagicFaceWork->flag);
        if (!(g_MagicFaceWork->flag & GTE_CLIP_FLAGS)) {
            gte_avsz3();
            setlen(prim.ft3, 7);
            gte_stotz(&g_MagicFaceWork->otz);
            addPrim(&ot[g_MagicFaceWork->otz >> (14 - shift)], prim.next);
            gte_stsxy3(&prim.ft3->x0, &prim.ft3->x1, &prim.ft3->x2);
            prim.ft3->tpage = tpage;
            grey = face.ft3->grey;
            grey = grey | (grey << 8) | (grey << 16);
            PRIM_WORD(prim.ft3->r0) = grey | (PRIM_POLY_FT3 << 24);
            PRIM_WORD(prim.ft3->u0) = face.ft3->uv0;
            PRIM_HALF(prim.ft3->u1) = face.ft3->uv1;
            PRIM_HALF(prim.ft3->u2) = face.ft3->uv2;
            prim.ft3++;
        }
        face.ft3++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.ft4->v0);
        v1 = MODEL_VERTEX(pool, face.ft4->v1);
        v2 = MODEL_VERTEX(pool, face.ft4->v2);
        v3 = MODEL_VERTEX(pool, face.ft4->v3);
        g_MagicFaceWork->middle.vx = (v0->vx + v1->vx + v2->vx + v3->vx) / 4;
        g_MagicFaceWork->middle.vy = (v0->vy + v1->vy + v2->vy + v3->vy) / 4;
        g_MagicFaceWork->middle.vz = (v0->vz + v1->vz + v2->vz + v3->vz) / 4;
        SET_CORNER(0, v0);
        SET_CORNER(1, v1);
        SET_CORNER(2, v2);
        SET_CORNER(3, v3);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        matrix++;
        gte_ldv3(&g_MagicFaceWork->corners[0], &g_MagicFaceWork->corners[1], &g_MagicFaceWork->corners[2]);
        gte_rtpt();
        gte_stflg(&g_MagicFaceWork->flag);
        if (!(g_MagicFaceWork->flag & GTE_CLIP_FLAGS)) {
            gte_stsxy3(&prim.ft4->x0, &prim.ft4->x1, &prim.ft4->x2);
            gte_ldv0(&g_MagicFaceWork->corners[3]);
            gte_rtps();
            setlen(prim.ft4, 9);
            prim.ft4->tpage = tpage;
            grey = face.ft4->grey;
            grey = grey | (grey << 8) | (grey << 16);
            PRIM_WORD(prim.ft4->r0) = grey | (PRIM_POLY_FT4 << 24);
            PRIM_WORD(prim.ft4->u0) = face.ft4->uv0;
            PRIM_HALF(prim.ft4->u1) = face.ft4->uv1;
            PRIM_HALF(prim.ft4->u2) = face.ft4->uv2;
            PRIM_HALF(prim.ft4->u3) = face.ft4->uv3;
            gte_stsxy(&prim.ft4->x3);
            gte_avsz4();
            gte_stotz(&g_MagicFaceWork->otz);
            addPrim(&ot[g_MagicFaceWork->otz >> (14 - shift)], prim.next);
            prim.ft4++;
        }
        face.ft4++;
    }
    return prim.next;
}
