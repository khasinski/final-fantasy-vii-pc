#ifndef RIDE_DRAW_H
#define RIDE_DRAW_H

// Projection routines shared by HIGHWAY and JET, handwritten assembly in the original (project.inc).
#include <host/gte.h>
#include "ride.h"

#define MODEL_MAX_OTZ 4096

// Projects the triangle and returns its area, negative when it is seen from behind. cues: depth-cueing factors of the
// vertices; RTPT would keep only the last one.
static inline s32 RideProjectTriangle(RideTriangle* tri, u32* cues) {
    gte_ldv0(&tri->v0);
    gte_rtps();
    cues[0] = Psyz_GteDataRead(8);
    gte_ldv0(&tri->v1);
    gte_rtps();
    cues[1] = Psyz_GteDataRead(8);
    gte_ldv0(&tri->v2);
    gte_rtps();
    cues[2] = Psyz_GteDataRead(8);
    gte_nclip();
    return Psyz_GteDataRead(24);
}

static inline void RideCueColor(const CVECTOR* color, u32 cue, void* result) {
    Psyz_GteDataWrite(8, cue);
    GteLwc2(6, color);
    gte_dpcs();
    GteSwc2(22, result);
}

// Fills the packet with the projected triangle and its depth-cued colours.
static inline void RideSetTriangle(POLY_G3* prim, RideTriangle* tri, const u32* cues) {
    GteSwc2(12, &prim->x0);
    GteSwc2(13, &prim->x1);
    GteSwc2(14, &prim->x2);
    RideCueColor(&tri->c2, cues[2], &prim->r2);
    RideCueColor(&tri->c1, cues[1], &prim->r1);
    RideCueColor(&tri->c0, cues[0], &prim->r0); // its top byte is the code of the packet
}

// Draws the triangles of a model, each in the slot of its average depth / 2^otShift. Returns the next free packet.
static inline POLY_G3* RideDrawModelTris(RideModelDrawArgs* args, s32 otShift) {
    RideTriangle* tri = args->tris;
    POLY_G3* prim = args->prim;
    s32 count = args->model->triCount;

    do {
        u32 cues[3];

        if (RideProjectTriangle(tri, cues) >= 0) {
            s32 otz;

            gte_avsz3();
            otz = Psyz_GteDataRead(7) >> otShift;
            if (otz > 0 && otz <= MODEL_MAX_OTZ) {
                RideSetTriangle(prim, tri, cues);
                addPrim(&args->ot[otz], prim);
                prim++;
            }
        }
        tri++;
    } while (--count != 0);
    return prim;
}

static inline void RideProject3Points(SVECTOR* points, u32* screen) {
    gte_ldv3(&points[0], &points[1], &points[2]);
    gte_rtpt();
    GteSwc2(12, &screen[0]);
    GteSwc2(13, &screen[1]);
}

#endif
