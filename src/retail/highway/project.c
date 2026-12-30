// Drawing routines of the motorcycle game, handwritten assembly in the original. Four more of them were never called:
// HighwayDrawBackdropGT3, HighwayDrawDepthGT3, HighwayProject3Points and HighwayCopyQuadUVs.
#include "highway_private.h"
#include "../ride_draw.h"

#define FT3_COLOR 0x26808080 // half-transparent, with a neutral grey

// Models in the scene.
POLY_G3* HighwayDrawModelTris(RideModelDrawArgs* args) { return RideDrawModelTris(args, 0); }

// The triangles of the backdrop keep their colours and all go to the slot in args->ot.
POLY_G3* HighwayDrawBackdropTris(RideModelDrawArgs* args) {
    RideTriangle* tri = args->tris;
    POLY_G3* prim = args->prim;
    s32 count = args->model->triCount;

    do {
        u32 cues[3];

        if (RideProjectTriangle(tri, cues) >= 0) {
            GteSwc2(12, &prim->x0);
            GteSwc2(13, &prim->x1);
            GteSwc2(14, &prim->x2);
            GteStoreW(&prim->r0, GteLoadW(&tri->c0));
            GteStoreW(&prim->r1, GteLoadW(&tri->c1));
            GteStoreW(&prim->r2, GteLoadW(&tri->c2));
            addPrim(args->ot, prim);
            prim++;
        }
        tri++;
    } while (--count != 0);
    return prim;
}

static s32 ProjectTexturedTriangle(RideTexturedTriangle* triangle) {
    gte_ldv3(&triangle->v0, &triangle->v1, &triangle->v2);
    gte_rtpt();
    gte_nclip();
    return Psyz_GteDataRead(24);
}

static POLY_FT3* AddTexturedTriangle(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot) {
    GteSwc2(12, &prim->x0);
    GteSwc2(13, &prim->x1);
    GteSwc2(14, &prim->x2);
    GteStoreW(&prim->r0, FT3_COLOR);
    GteStoreW(&prim->u0, triangle->uv0Clut);
    GteStoreW(&prim->u1, triangle->uv1TPage);
    GteStoreW(&prim->u2, triangle->uv2);
    addPrim(ot, prim);
    return prim + 1;
}

// One textured triangle of the backdrop in the slot ot, unless it is seen from behind.
POLY_FT3* HighwayDrawBackdropFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot) {
    return ProjectTexturedTriangle(triangle) < 0 ? prim : AddTexturedTriangle(triangle, prim, ot);
}

// One textured triangle in the slot of its average depth. There is no limit for the depth.
POLY_FT3* HighwayDrawDepthFT3(RideTexturedTriangle* triangle, POLY_FT3* prim, OT_TYPE* ot) {
    s32 otz;

    if (ProjectTexturedTriangle(triangle) < 0) {
        return prim;
    }
    gte_avsz3();
    otz = Psyz_GteDataRead(7);
    return otz > 0 ? AddTexturedTriangle(triangle, prim, &ot[otz]) : prim;
}
