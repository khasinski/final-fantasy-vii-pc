//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"
#include "model_prims.h"
#include "model_prims_scatter.h"

#define SHARD_BURST_LENGTH 2000

// Works out where the shards of the crystal fly when it bursts: along the normal of each face.
void MagicCalcShardBurst(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    u8* vertices = MODEL_POOL(g_MagicCrystalData);
    MagicShardPtr faces;
    SVECTOR* normal;
    s16 count;
    s32 i;
    s32 length;

    g_MagicShardBurst = (SVECTOR*)g_MagicTimData;
    normal = g_MagicShardBurst;
    faces.bytes = vertices + g_MagicCrystalData[0];
    count = *faces.count++;
    for (i = 0; i < count; i++) {
        SVECTOR* v0 = MODEL_VERTEX(vertices, faces.face->v0);
        SVECTOR* v1 = MODEL_VERTEX(vertices, faces.face->v1);
        SVECTOR* v2 = MODEL_VERTEX(vertices, faces.face->v2);

        g_MagicNormalWork->edges[0].vx = v2->vx - v1->vx;
        g_MagicNormalWork->edges[0].vy = v2->vy - v1->vy;
        g_MagicNormalWork->edges[0].vz = v2->vz - v1->vz;
        g_MagicNormalWork->edges[1].vx = v1->vx - v0->vx;
        g_MagicNormalWork->edges[1].vy = v1->vy - v0->vy;
        g_MagicNormalWork->edges[1].vz = v1->vz - v0->vz;
        OuterProduct0(&g_MagicNormalWork->edges[0], &g_MagicNormalWork->edges[1], &g_MagicNormalWork->normal);
        while (TOO_LONG_TO_NORMALIZE(g_MagicNormalWork->normal.vx) ||
               TOO_LONG_TO_NORMALIZE(g_MagicNormalWork->normal.vy) ||
               TOO_LONG_TO_NORMALIZE(g_MagicNormalWork->normal.vz)) {
            g_MagicNormalWork->normal.vx >>= 1;
            g_MagicNormalWork->normal.vy >>= 1;
            g_MagicNormalWork->normal.vz >>= 1;
        }
        VectorNormal(&g_MagicNormalWork->normal, &g_MagicNormalWork->normal);
        length = SHARD_BURST_LENGTH;
        normal->vx = (g_MagicNormalWork->normal.vx * length) >> 12;
        normal->vy = (g_MagicNormalWork->normal.vy * length) >> 12;
        normal->vz = (g_MagicNormalWork->normal.vz * length) >> 12;
        faces.face++;
        normal++;
    }
    slot->state = EFFECT_DONE;
}
