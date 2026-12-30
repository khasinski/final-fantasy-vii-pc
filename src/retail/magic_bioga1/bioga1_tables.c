//! PSYQ=3.3 CC1=2.6.3
// The list of the shapes of the poison sphere of the effect bioga1, behind the shapes and in front of the blobs.
#include "../magic/effect_data.h"
#include "../magic/bioga1.h"

extern SVECTOR g_Bioga1SphereShape1[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape2[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape3[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape4[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape5[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape6[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape7[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape8[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape9[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape10[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape11[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape12[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape13[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape14[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape15[SPHERE_VERTEX_COUNT];
extern SVECTOR g_Bioga1SphereShape16[SPHERE_VERTEX_COUNT];

// One for each frame, again from the first after the last.
SVECTOR* g_MagicSphereFrames[16] = {
    g_Bioga1SphereShape1, g_Bioga1SphereShape2, g_Bioga1SphereShape3, g_Bioga1SphereShape4,
    g_Bioga1SphereShape5, g_Bioga1SphereShape6, g_Bioga1SphereShape7, g_Bioga1SphereShape8,
    g_Bioga1SphereShape9, g_Bioga1SphereShape10, g_Bioga1SphereShape11, g_Bioga1SphereShape12,
    g_Bioga1SphereShape13, g_Bioga1SphereShape14, g_Bioga1SphereShape15, g_Bioga1SphereShape16,
};
