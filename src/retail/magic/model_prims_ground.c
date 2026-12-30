//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "model_prims.h"
#include <inline_o.h>

#define FLAT_VERTICES 510

typedef struct {
    VECTOR world;
    SVECTOR vertices[FLAT_VERTICES];
} FlatPool;

// Draws only the gouraud faces. What is below the ground is pushed up to it.
void* MagicAddGroundedPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, MATRIX* world, MATRIX* view) {
    FlatPool buffered;
    FlatPool* flat = &buffered;
    s32 flag;
    s32 opz;
    s32 otz;
    s32 i;
    s32 count;
    ModelPrimPtr prim;
    ModelFacePtr face;
    u8* pool;
    SVECTOR* v0;
    SVECTOR* v1;
    SVECTOR* v2;

    pool = MODEL_POOL(desc->model);
    face.list = (s16*)(pool + desc->model[0]);
    SetRotMatrix(world);
    SetTransMatrix(world);
    for (i = 0; i < MODEL_VERTEX_COUNT(desc->model); i++) {
        RotTrans((SVECTOR*)pool, &flat->world, &flag);
        pool += sizeof(SVECTOR);
        flat->vertices[i].vx = flat->world.vx;
        flat->vertices[i].vy = flat->world.vy > 0 ? 0 : flat->world.vy;
        flat->vertices[i].vz = flat->world.vz;
    }
    pool = (u8*)flat->vertices;
    face.list += 4; // skip the lists of the textured faces, which have to be empty
    SetRotMatrix(view);
    SetTransMatrix(view);
    count = *face.list;
    face.list += 2;
    prim.next = buffer;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.g3->v0);
        v1 = MODEL_VERTEX(pool, face.g3->v1);
        v2 = MODEL_VERTEX(pool, face.g3->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz > 0) {
                gte_avsz3();
                setlen(prim.g3, 6);
                gte_stotz(&otz);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                gte_stsxy3(&prim.g3->x0, &prim.g3->x1, &prim.g3->x2);
                if (desc->color) {
                    gte_ldrgb3(&face.g3->rgb0, &face.g3->rgb1, &face.g3->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&prim.g3->r0, &prim.g3->r1, &prim.g3->r2);
                } else {
                    PRIM_WORD(prim.g3->r0) = face.g3->rgb0;
                    PRIM_WORD(prim.g3->r1) = face.g3->rgb1;
                    PRIM_WORD(prim.g3->r2) = face.g3->rgb2;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.g3->code |= PRIM_TRANS;
                }
                prim.g3++;
            }
        }
        face.g3++;
    }

    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = MODEL_VERTEX(pool, face.g4->v0);
        v1 = MODEL_VERTEX(pool, face.g4->v1);
        v2 = MODEL_VERTEX(pool, face.g4->v2);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stflg(&flag);
        if (!(flag & GTE_CLIP_FLAGS)) {
            if (desc->flags & MODEL_NO_CULL) {
                opz = 1;
            } else {
                gte_nclip();
                gte_stopz(&opz);
            }
            if (opz > 0) {
                gte_stsxy3(&prim.g4->x0, &prim.g4->x1, &prim.g4->x2);
                gte_ldv0(MODEL_VERTEX(pool, face.g4->v3));
                gte_rtps();
                gte_stsxy(&prim.g4->x3);
                gte_avsz4();
                gte_stotz(&otz);
                setlen(prim.g4, 8);
                addPrim(&ot[otz >> (14 - shift)], prim.next);
                if (desc->color) {
                    gte_ldrgb3(&face.g4->rgb0, &face.g4->rgb1, &face.g4->rgb2);
                    gte_lddp(desc->color);
                    gte_dpct();
                    gte_strgb3(&prim.g4->r0, &prim.g4->r1, &prim.g4->r2);
                    gte_ldrgb(&face.g4->rgb3);
                    gte_lddp(desc->color);
                    gte_dpcs();
                    gte_strgb(&prim.g4->r3);
                } else {
                    PRIM_WORD(prim.g4->r0) = face.g4->rgb0;
                    PRIM_WORD(prim.g4->r1) = face.g4->rgb1;
                    PRIM_WORD(prim.g4->r2) = face.g4->rgb2;
                    PRIM_WORD(prim.g4->r3) = face.g4->rgb3;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim.g4->code |= PRIM_TRANS;
                }
                prim.g4++;
            }
        }
        face.g4++;
    }
    return prim.next;
}
