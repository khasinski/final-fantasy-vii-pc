//! PSYQ=3.3 CC1=2.6.3

#include "riva.h"
#include "model_prims.h"

// Every face of the sphere flies off in the direction of its centre.
void MagicSetupBurst(void) {
    SVECTOR* verts;
    ModelFacePtr face;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 count;
    s32 i;
    s32 n;

    verts = MODEL_VERTICES(g_MagicSphereModel);
    face.list = (s16*)&verts[MODEL_VERTEX_COUNT(g_MagicSphereModel)];
    count = *face.list;
    face.list += 2;
    n = 0;
    for (i = 0; i < count; i++) {
        v0 = VERTEX_INDEX(face.ft3->v0);
        v1 = VERTEX_INDEX(face.ft3->v1);
        v2 = VERTEX_INDEX(face.ft3->v2);
        g_MagicFaceVelocities[n].vx = (verts[v0].vx + verts[v1].vx + verts[v2].vx) / 6;
        g_MagicFaceVelocities[n].vy = (verts[v0].vy + verts[v1].vy + verts[v2].vy) / 6;
        g_MagicFaceVelocities[n].vz = (verts[v0].vz + verts[v1].vz + verts[v2].vz) / 6;
        g_MagicFaceOffsets[n].vx = g_MagicFaceOffsets[n].vy = g_MagicFaceOffsets[n].vz = 0;
        face.ft3++;
        n++;
    }
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        v0 = VERTEX_INDEX(face.ft4->v0);
        v1 = VERTEX_INDEX(face.ft4->v1);
        v2 = VERTEX_INDEX(face.ft4->v2);
        v3 = VERTEX_INDEX(face.ft4->v3);
        face.ft4++;
        g_MagicFaceVelocities[n].vx = (verts[v0].vx + verts[v1].vx + verts[v2].vx + verts[v3].vx) / 8;
        g_MagicFaceVelocities[n].vy = (verts[v0].vy + verts[v1].vy + verts[v2].vy + verts[v3].vy) / 8;
        g_MagicFaceVelocities[n].vz = (verts[v0].vz + verts[v1].vz + verts[v2].vz + verts[v3].vz) / 8;
        g_MagicFaceOffsets[n].vx = g_MagicFaceOffsets[n].vy = g_MagicFaceOffsets[n].vz = 0;
        n++;
    }
    g_MagicFaceCount = n;
}
