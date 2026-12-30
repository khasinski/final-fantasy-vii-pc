//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include "model_prims.h"

extern s32* g_SuperNovaModel;

// The first vertex of each triangle determines the direction of its fragment.
void MagicSetSuperNovaFaceVelocities(s32* model, s16 divisor) {
    u8* pool;
    ModelFaceFT3* faces;
    SVECTOR* vertex;
    s16 count;
    s16 i;

    g_SuperNovaModel = model;
    pool = MODEL_POOL(model);
    faces = (ModelFaceFT3*)(pool + *model);
    count = *(s16*)faces;
    faces = (ModelFaceFT3*)((s16*)faces + 2);
    for (i = 0; i < count; i++) {
        vertex = MODEL_VERTEX(pool, faces[i].v0);
        g_SuperNovaFaceVelocity[i].vx = vertex->vx / divisor;
        g_SuperNovaFaceVelocity[i].vy = vertex->vy / divisor;
        g_SuperNovaFaceVelocity[i].vz = vertex->vz / divisor;
    }
}

void MagicDampSuperNovaFaces(void) {
    s16 i;

    for (i = 0; i < g_SuperNovaFaceCount; i++) {
        if (g_SuperNovaFaceAge[i] > 0) {
            g_SuperNovaFaceOffset[i].vx += g_SuperNovaFaceVelocity[i].vx;
            g_SuperNovaFaceOffset[i].vy += g_SuperNovaFaceVelocity[i].vy;
            g_SuperNovaFaceOffset[i].vz += g_SuperNovaFaceVelocity[i].vz;
            g_SuperNovaFaceVelocity[i].vx -= g_SuperNovaFaceVelocity[i].vx / 10;
            g_SuperNovaFaceVelocity[i].vy -= g_SuperNovaFaceVelocity[i].vy / 10;
            g_SuperNovaFaceVelocity[i].vz -= g_SuperNovaFaceVelocity[i].vz / 10;
            g_SuperNovaFaceAge[i]++;
        }
    }
}
