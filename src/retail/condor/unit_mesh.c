//! PSYQ=3.3
#include "colors.h"

// The meshes are built from the shapes in the stage file.

static inline void CondorCopyVerts(SVECTOR* out, CondorFileVec* verts, CondorShapeTri* shape) {
    CondorFileVec* vert;

    vert = &verts[shape->v0];
    CondorCopyFileVec(&out[0], vert);
    vert = &verts[shape->v1];
    CondorCopyFileVec(&out[1], vert);
    vert = &verts[shape->v2];
    CondorCopyFileVec(&out[2], vert);
}

// Builds one of the see-through meshes, by CondorFxMeshId.
void CondorBuildFxMesh(CondorUnit* unit, s16 mesh) {
    CondorFxTri* tri;
    CondorShapeTri* shape;
    CondorFileVec* verts;
    POLY_GT3* poly;
    u16* data; // 4-byte shape header: u8 triCount, u8 pad, u16 vertsOffset (stepping u16* matches cc1)
    s32 offset;
    u8* start;
    CondorShapeFile* file;
    s32 count;
    s32 i;

    tri = g_CondorFxMeshes[mesh].tris;
    file = (CondorShapeFile*)CONDOR_FILE;
    data = &file->halves[(&file->frames[unit->frame])[file->kinds[unit->type] >> 2] >> 1];
    start = (u8*)data;
    count = *(u8*)data;
    data++;
    offset = *data;
    data++;
    shape = (CondorShapeTri*)data;
    verts = (CondorFileVec*)(start + offset);
    g_CondorFxShapes[mesh].tris = tri;
    g_CondorFxMeshes[mesh].triCount = count;
    g_CondorFxShapes[mesh].count = count;
    for (i = 0; i < count; i++) {
        if (mesh == CONDOR_FX_DYING) {
            poly = &tri->polys[g_CondorBufIdx];
            poly->r0 = poly->r1 = poly->r2 = unit->deadTimer;
            poly->g0 = poly->b0 = poly->g1 = poly->b1 = poly->g2 = poly->b2 = 0;
        } else {
            tri->polys[0].r0 = tri->polys[0].r1 = tri->polys[0].r2 = 0x40;
            tri->polys[0].g0 = tri->polys[0].b0 = tri->polys[0].g1 = tri->polys[0].b1 = tri->polys[0].g2 =
                tri->polys[0].b2 = 0;
            tri->polys[1].r0 = tri->polys[1].r1 = tri->polys[1].r2 = 0x40;
            tri->polys[1].g0 = tri->polys[1].b0 = tri->polys[1].g1 = tri->polys[1].b1 = tri->polys[1].g2 =
                tri->polys[1].b2 = 0;
        }
        CondorCopyVerts(tri->verts, verts, shape);
        tri++;
        shape++;
    }
}

// Builds the mesh of a unit for its frame. The other buffer gets the colors from the queue.
void CondorShowUnitFrame(CondorUnit* unit) {
    CondorUnitTri* tri;
    CondorShapeTri* shape;
    CondorFileVec* verts;
    POLY_G3* poly;
    u16* data; // 4-byte shape header: u8 triCount, u8 pad, u16 vertsOffset
    s32 offset;
    u8* start;
    CondorShapeFile* file;
    s32 count;
    s32 i;
    s32 index;

    index = unit->slot;
    file = (CondorShapeFile*)CONDOR_FILE;
    data = &file->halves[(&file->frames[unit->frame])[file->kinds[unit->type] >> 2] >> 1];
    tri = g_CondorUnitMeshes[index].tris;
    start = (u8*)data;
    count = *(u8*)data;
    data++;
    offset = *data;
    data++;
    shape = (CondorShapeTri*)data;
    verts = (CondorFileVec*)(start + offset);
    g_CondorColorQueue[g_CondorColorQueueCount].tris = tri;
    g_CondorUnitMeshes[index].triCount = count;
    g_CondorColorQueue[g_CondorColorQueueCount].shape = shape;
    g_CondorColorQueue[g_CondorColorQueueCount].count = count;
    if (g_CondorBlueTint != 0) {
        g_CondorColorQueue[g_CondorColorQueueCount].count = count | CONDOR_IS_BLUE;
    }
    g_CondorColorQueueCount++;
    for (i = 0; i < count; i++) {
        poly = &tri->polys[g_CondorBufIdx];
        if (g_CondorBlueTint == 0) {
            CondorCopyColors(poly, shape);
        } else {
            CondorCopyBlueColors(poly, shape);
        }
        CondorCopyVerts(tri->verts, verts, shape);
        tri++;
        shape++;
    }
}
