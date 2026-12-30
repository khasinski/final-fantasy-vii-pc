// Drawing routines of the roller coaster, handwritten assembly in the original.
#include "jet_private.h"
#include "../ride_draw.h"

#define TRACK_MAX_OTZ 4000 // triangles of the background and the track

// Texture of the track, 32 x 32 texels from the corner of the page
#define TRACK_CLUT 0x7801
#define TRACK_TPAGE 0x2C
#define TRACK_GREY 0x808080
#define FT4_GPU_CODE 0x2C

// Screen positions of the eight points of a hit box. JetObject only sets the first six.
void JetProjectBox(SVECTOR* points, u32* screen) {
    JetProject3Points(&points[0], &screen[0]);
    JetProject3Points(&points[3], &screen[3]);
    RideProject3Points(&points[6], &screen[6]); // there is no ninth position
}

void JetProject3Points(SVECTOR* points, u32* screen) {
    RideProject3Points(points, screen);
    GteSwc2(14, &screen[2]);
}

// Models of the scene and the cart.
POLY_G3* JetDrawModelTris(RideModelDrawArgs* args) { return RideDrawModelTris(args, 0); }

// Models of the display, with the small ordering table.
POLY_G3* JetDrawModelTrisUI(RideModelDrawArgs* args) { return RideDrawModelTris(args, 4); }

// One triangle of the background.
POLY_G3* JetDrawTriangle(RideTriangle* triangle, POLY_G3* prim, OT_TYPE* ot, RideTriangle* sameTriangle) {
    u32 cues[3];

    if (RideProjectTriangle(triangle, cues) >= 0) {
        s32 otz;

        gte_avsz3();
        otz = Psyz_GteDataRead(7);
        if (otz > 0 && otz <= TRACK_MAX_OTZ) {
            RideSetTriangle(prim, triangle, cues);
            addPrim(&ot[otz], prim);
            prim++;
        }
    }
    return prim;
}

// One piece of the track between left[0], right[1], left[8] and right[9]: a grey that fades with the depth of the
// fourth corner. Both sides are drawn. The first three corners give the slot.
POLY_FT4* JetDrawTrackQuad(SVECTOR* left, POLY_FT4* prim, OT_TYPE* ot, SVECTOR* right) {
    s32 otz;

    gte_ldv3(&left[0], &right[1], &left[8]);
    gte_rtpt();
    gte_avsz3();
    otz = Psyz_GteDataRead(7);
    if (otz > 0 && otz <= TRACK_MAX_OTZ) {
        GteSwc2(12, &prim->x0);
        GteSwc2(13, &prim->x1);
        GteSwc2(14, &prim->x2);
        gte_ldv0(&right[9]);
        gte_rtps();
        GteSwc2(14, &prim->x3);
        Psyz_GteDataWrite(6, TRACK_GREY);
        gte_dpcs();
        GteSwc2(22, &prim->r0);
        prim->code = FT4_GPU_CODE;
        setUV4(prim, 0, 0, 31, 0, 0, 31, 31, 31);
        prim->clut = TRACK_CLUT;
        prim->tpage = TRACK_TPAGE;
        addPrim(&ot[otz], prim);
        prim++;
    }
    return prim;
}
