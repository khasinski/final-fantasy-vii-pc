//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include "model_prims.h"

#define FACES_PER_FRAME 64

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR origin;
    s16 pad[10];
} HOST_SLOT SuperNovaSort;

extern SuperNovaSort g_BattleEffectSlots[];
extern s32* g_SuperNovaModel;

void MagicSortSuperNovaFaces(void) {
    SuperNovaSort* effect = CURRENT_EFFECT;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* center;
    VECTOR* delta;
    u8* pool;
    ModelFaceFT3* faces;
    SVECTOR* first;
    s16 i;
    s16 j;
    s16 start;
    s16 end;
    s16 closest;
    u32 best;
    u32 distance;

    if (!effect->frame) {
        for (i = 0; i < g_SuperNovaFaceCount; i++) {
            SVECTOR* pos = &g_SuperNovaFaceOffset[i];
            SVECTOR* velocity = &g_SuperNovaFaceVelocity[i];
            g_SuperNovaFaceAge[i] = 0;
            velocity->vx = velocity->vy = velocity->vz = 0;
            pos->vx = pos->vy = pos->vz = 0;
        }
        effect->frame++;
        return;
    }
    second = (SVECTOR*)PSX_SCRATCHPAD(0x008);
    third = (SVECTOR*)PSX_SCRATCHPAD(0x010);
    center = (SVECTOR*)PSX_SCRATCHPAD(0x018);
    delta = (VECTOR*)PSX_SCRATCHPAD(0x020);
    pool = MODEL_POOL(g_SuperNovaModel);
    faces = (ModelFaceFT3*)(pool + *g_SuperNovaModel);
    faces = (ModelFaceFT3*)((s16*)faces + 2); // skip the face count and texture page
    start = (effect->frame - 1) * FACES_PER_FRAME;
    end = start + FACES_PER_FRAME;
    end = end > g_SuperNovaFaceCount ? g_SuperNovaFaceCount : end;
    for (i = start; i < end; i++) {
        best = -1;
        for (j = 0; j < g_SuperNovaFaceCount; j++) {
            if (!g_SuperNovaFaceAge[j]) {
                // Only the first vertex comes from this face. The other two terms
                // are whatever was left in scratchpad at offsets 8 and 16.
                first = MODEL_VERTEX(pool, faces[j].v0);
                center->vx = (first->vx + second->vx + third->vx) / 3;
                center->vy = (first->vy + second->vy + third->vy) / 3;
                center->vz = (first->vz + second->vz + third->vz) / 3;
                delta->vx = center->vx - effect->origin.vx;
                delta->vy = center->vy - effect->origin.vy;
                delta->vz = center->vz - effect->origin.vz;
                distance = (u32)delta->vx * delta->vx + (u32)delta->vy * delta->vy + (u32)delta->vz * delta->vz;
                if (distance < best) {
                    best = distance;
                    closest = j;
                }
            }
        }
        g_SuperNovaFaceOrder[i] = closest;
        g_SuperNovaFaceAge[closest] = 1;
    }
    effect->frame++;
    if (i == g_SuperNovaFaceCount) {
        for (i = 0; i < g_SuperNovaFaceCount; i++) {
            g_SuperNovaFaceAge[i] = 0;
        }
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStartSuperNovaSort(s32* model, SVECTOR* origin) {
    SuperNovaSort* effect;
    u8* bytes = (u8*)model;
    g_SuperNovaModel = model;
    g_SuperNovaFaceCount = *(s16*)(bytes + *model + 4);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicSortSuperNovaFaces)];
    effect->origin.vx = origin->vx;
    effect->origin.vy = origin->vy;
    effect->origin.vz = origin->vz;
}
