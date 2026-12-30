#ifndef RETAIL_MAGIC_GLOW_QUADS_H
#define RETAIL_MAGIC_GLOW_QUADS_H

#include <common.h>
#include <libgpu.h>
#include <inline_c.h>

// The work area holds other data between the fields used here, by overlay.
#ifndef GLOW_PAD20_SIZE
#define GLOW_PAD20_SIZE 8
#define GLOW_PAD_VERTICES_SIZE 104
#define GLOW_PAD_SHADED_SIZE 132
#endif

typedef struct {
    u16 v[4]; // byte offsets into the vertex list
    struct {
        u8 level; // 0 leaves the corner black, 128 shows the full colour
        u8 pad[3];
    } corner[4];
} GlowFace;

typedef struct {
    s32 count;
    GlowFace faces[1];
} GlowFaceList;

typedef struct {
    s32* model; // byte size of the vertices, vertices, then the faces
    OT_TYPE* ot;
    s32 shift;
    POLY_G4* prim;
    s32 tpage; // the texture page of the model, in the upper half. Only written.
    s32 area;
    s32 pad18;
    s32 otz;
    u8 pad20[GLOW_PAD20_SIZE];
    SVECTOR v[4];
    u8 padVertices[GLOW_PAD_VERTICES_SIZE];
    CVECTOR shaded;
    u8 padShaded[GLOW_PAD_SHADED_SIZE];
    CVECTOR color;
    CVECTOR farColor;
} GlowWork;

void* MagicAddGlowQuads(GlowWork* work, u8* vertices, GlowFaceList* list, s32 fade);
void* MagicAddGlowModel(GlowWork* work, s32 fade);

#endif
