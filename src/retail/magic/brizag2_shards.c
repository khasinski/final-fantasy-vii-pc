//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"
#include "model_prims.h"
#include "spad_stack.h"

// The sum of the corners of a face, for its center
#define SET_VERTEX(i)                                                                                                  \
    vertex = MODEL_VERTEX(vertices, face->vertices[i]);                                                                \
    x = vertex->vx;                                                                                                    \
    y = vertex->vy;                                                                                                    \
    z = vertex->vz

#define ADD_VERTEX(i)                                                                                                  \
    vertex = MODEL_VERTEX(vertices, face->vertices[i]);                                                                \
    x += vertex->vx;                                                                                                   \
    y += vertex->vy;                                                                                                   \
    z += vertex->vz

// Starts it from there: it turns in a random way and flies off from the center of the burst.
#define INIT_SHARD()                                                                                                   \
    shard->center.vx = x;                                                                                              \
    shard->center.vy = y;                                                                                              \
    shard->center.vz = z;                                                                                              \
    shard->angles.vx = shard->angles.vy = shard->angles.vz = shard->angles.pad = 0;                                    \
    random = rand();                                                                                                   \
    shard->spin.vx = (random & 7) * 16;                                                                                \
    shard->spin.vz = (random * 2) & 0x70;                                                                              \
    if (random & 0x800) {                                                                                              \
        shard->spin.vx *= -1;                                                                                          \
    }                                                                                                                  \
    if (random & 0x204080) {                                                                                           \
        shard->spin.vz *= -1;                                                                                          \
    }                                                                                                                  \
    shard->offset.vx = shard->offset.vy = shard->offset.vz = 0;                                                        \
    work->direction.vx = x - work->center.vx;                                                                          \
    work->direction.vy = y - work->center.vy;                                                                          \
    work->direction.vz = z - work->center.vz;                                                                          \
    speed = VectorNormal(&work->direction, &work->direction) >> 12;                                                    \
    speed += rand() % 160 + 132;                                                                                       \
    shard->velocity[0] = (speed * work->direction.vx) >> 12;                                                           \
    shard->velocity[1] = (speed * work->direction.vy) >> 12;                                                           \
    shard->velocity[2] = (speed * work->direction.vz) >> 12;                                                           \
    shard->gravity = rand() % 100 + 72

void* MagicInitTexturedTriangles(MagicIceWork* work, u8* vertices, s32* list) {
    s32 count = (u16)*list;
    MagicTexturedTriangle* face = (MagicTexturedTriangle*)(list + 1);
    MagicShard* shard = work->shards;
    SVECTOR* vertex;
    s32 i;
    s32 random;
    s32 speed;
    s32 x;
    s32 y;
    s32 z;

    for (i = 0; i < count; i++, face++, shard++) {
        SET_VERTEX(0);
        ADD_VERTEX(1);
        ADD_VERTEX(2);
        x /= 3;
        y /= 3;
        z /= 3;
        INIT_SHARD();
    }
    work->shards = shard;
    return face;
}

void* MagicInitTexturedQuads(MagicIceWork* work, u8* vertices, s32* list) {
    s32 count = (u16)*list;
    MagicTexturedQuad* face = (MagicTexturedQuad*)(list + 1);
    MagicShard* shard = work->shards;
    SVECTOR* vertex;
    s32 i;
    s32 random;
    s32 speed;
    s32 x;
    s32 y;
    s32 z;

    for (i = 0; i < count; i++, face++, shard++) {
        SET_VERTEX(0);
        ADD_VERTEX(1);
        ADD_VERTEX(2);
        ADD_VERTEX(3);
        x /= 4;
        y /= 4;
        z /= 4;
        INIT_SHARD();
    }
    work->shards = shard;
    return face;
}

void* MagicInitShadedTriangles(MagicIceWork* work, u8* vertices, s32* list) {
    s32 count = (u16)*list;
    MagicShadedTriangle* face = (MagicShadedTriangle*)(list + 1);
    MagicShard* shard = work->shards;
    SVECTOR* vertex;
    s32 i;
    s32 random;
    s32 speed;
    s32 x;
    s32 y;
    s32 z;

    for (i = 0; i < count; i++, face++, shard++) {
        SET_VERTEX(0);
        ADD_VERTEX(1);
        ADD_VERTEX(2);
        x /= 3;
        y /= 3;
        z /= 3;
        INIT_SHARD();
    }
    work->shards = shard;
    return face;
}

void* MagicInitShadedQuads(MagicIceWork* work, u8* vertices, s32* list) {
    s32 count = (u16)*list;
    MagicShadedQuad* face = (MagicShadedQuad*)(list + 1);
    MagicShard* shard = work->shards;
    SVECTOR* vertex;
    s32 i;
    s32 random;
    s32 speed;
    s32 x;
    s32 y;
    s32 z;

    for (i = 0; i < count; i++, face++, shard++) {
        SET_VERTEX(0);
        ADD_VERTEX(1);
        ADD_VERTEX(2);
        ADD_VERTEX(3);
        x /= 4;
        y /= 4;
        z /= 4;
        INIT_SHARD();
    }
    work->shards = shard;
    return face;
}

// One shard for every face of a model.
void MagicInitShards(MagicIceWork* work) {
    s32* model = work->model;
    u8* vertices = MODEL_POOL(model);
    s32* list = (s32*)(vertices + *model);

    SetSpadStack(SPAD_STACK);
    list = MagicInitTexturedTriangles(work, vertices, list);
    list = MagicInitTexturedQuads(work, vertices, list);
    list = MagicInitShadedTriangles(work, vertices, list);
    MagicInitShadedQuads(work, vertices, list);
    ResetSpadStack();
}
