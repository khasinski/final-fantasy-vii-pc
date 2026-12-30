//! PSYQ=3.3 CC1=2.6.3

#include "glow_quads.h"
#include "model_prims.h"
#include "effect_prims.h"

// The corner fades from black to the colour by its own level, then to the far colour.
#define GLOW_CORNER(field, n)                                                                                          \
    if (face->corner[n].level != 0) {                                                                                  \
        depth = 4096 - face->corner[n].level * 32;                                                                     \
        SetFarColor(0, 0, 0);                                                                                          \
        gte_ldrgb(&work->color);                                                                                       \
        gte_lddp(depth);                                                                                               \
        gte_dpcs();                                                                                                    \
        gte_strgb(&work->shaded);                                                                                      \
        SetFarColor(work->farColor.r, work->farColor.g, work->farColor.b);                                             \
        gte_ldrgb(&work->shaded);                                                                                      \
        gte_lddp(fade);                                                                                                \
        gte_dpcs();                                                                                                    \
        gte_strgb(&prim->field);                                                                                       \
    } else {                                                                                                           \
        PRIM_WORD(prim->field) = 0;                                                                                    \
    }

// Draws a list of semi-transparent shaded quads, visible from both sides. Returns
// what follows the list.
void* MagicAddGlowQuads(GlowWork* work, u8* vertices, GlowFaceList* list, s32 fade) {
    s32 count = list->count;
    s32 i;
    s32 shift = 14 - work->shift;
    GlowFace* face = list->faces;
    POLY_G4* prim = work->prim;
    s32 depth;

    for (i = 0; i < count; i++, face++) {
        work->v[0] = *MODEL_VERTEX(vertices, face->v[0]);
        work->v[1] = *MODEL_VERTEX(vertices, face->v[1]);
        work->v[2] = *MODEL_VERTEX(vertices, face->v[2]);
        work->v[3] = *MODEL_VERTEX(vertices, face->v[3]);
        gte_ldv3(&work->v[0], &work->v[1], &work->v[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->area);
        if (work->area != 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&work->v[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&work->otz);
            GLOW_CORNER(r0, 0);
            GLOW_CORNER(r1, 1);
            GLOW_CORNER(r2, 2);
            GLOW_CORNER(r3, 3);
            setlen(prim, 8);
            prim->code = PRIM_POLY_G4 | PRIM_TRANS;
            addPrim(&work->ot[work->otz >> shift], prim);
            prim++;
        }
    }
    work->prim = prim;
    return face;
}
