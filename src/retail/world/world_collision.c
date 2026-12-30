//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_chunk.h"
#include "world_stream.h"
#include "world_terrain.h"
#include "world_track.h"
#include "world_zolom.h"

#define WRAP_DISTANCE(distance, size)                                                                                  \
    if ((distance) > (size) / 2) {                                                                                     \
        (distance) -= (size);                                                                                          \
    } else if ((distance) < -(size) / 2) {                                                                             \
        (distance) += (size);                                                                                          \
    }

// 0: apart, 1: they touch, 2: they touch, but the first one's last step brought it no nearer
s32 WorldActorsCollide(WorldActor* actor, WorldActor* other) {
    s32 result;
    s32 dx;
    s32 dz;
    s32 distance;
    s32 distanceZ;
    s32 total;

    result = 0;
    if (actor && other && actor != other && !(actor->flags & ACTOR_FLIES) && !(other->flags & ACTOR_FLIES) &&
        actor->model < NUM_COLLIDING_MODELS && other->model < NUM_COLLIDING_MODELS && other->model != MODEL_FLAG &&
        other->model != MODEL_FLAG + 1 && other->model != MODEL_FLAG + 2) {
        dx = other->pos.vx - actor->pos.vx;
        WRAP_DISTANCE(dx, WORLD_WIDTH);
        dz = other->pos.vz - actor->pos.vz;
        WRAP_DISTANCE(dz, WORLD_HEIGHT);
        distance = ABS(dx);
        if (distance < 0x400) {
            distanceZ = ABS(dz);
            if (distanceZ < 0x400) {
                total = distance + distanceZ;
                dx = (dx + 0x400) >> 8;
                dz = (dz + 0x400) >> 8;
                if (dx < 8U && dz < 8U) {
                    result = ((g_WorldModelShapes[actor->model][dz] >> dx) & 1) ||
                             ((g_WorldModelShapes[other->model][7 - dz] >> (7 - dx)) & 1);
                    if (result) {
                        dx = other->pos.vx - actor->previous.vx;
                        WRAP_DISTANCE(dx, WORLD_WIDTH);
                        dz = other->pos.vz - actor->previous.vz;
                        WRAP_DISTANCE(dz, WORLD_HEIGHT);
                        if (total >= ABS(dx) + ABS(dz)) {
                            result = 2;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// Always looks at the active actor, not at the parameter. The search ends at the first one that touches it,
// even if that one is not returned because the actor moves away from it
WorldActor* FindCollidingActor(WorldActor* actor) {
    WorldActor* other;
    s32 result;

    result = 0;
    other = NULL;
    if (g_WorldActiveActor != NULL) {
        if (g_WorldActiveActor->model != MODEL_SUBMARINE || WorldGetMapId() != WORLD_MAP_OVERWORLD) {
            other = g_WorldActors;
            while (other != NULL) {
                result = WorldActorsCollide(g_WorldActiveActor, other);
                if (result != 0) {
                    break;
                }
                other = other->next;
            }
            if (other != NULL) {
                g_WorldActiveActor->collide = other;
            }
        }
    }
    return result < 2 ? other : NULL;
}

WorldActor* WorldActorCollide(void) {
    WorldActor* actor;

    actor = FindCollidingActor(g_WorldActiveActor);
    if (actor) {
        WorldActorStepBack();
    }
    return actor;
}

// Never called
WorldActor* WorldGetActiveEntityCollidingActor(void) {
    return g_WorldActiveActor != NULL ? g_WorldActiveActor->collide : NULL;
}

void WorldPlayerShow(void) {
    if (g_WorldPlayer != NULL) {
        g_WorldPlayer->flags |= ACTOR_VISIBLE;
    }
}

void WorldActorsUpdateInChunk(WorldChunk* chunk) {
    SVECTOR inChunk;
    s16 chunkX;
    s16 chunkZ;
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        if (actor != g_WorldPlayer) {
            WorldExtractLoopCoordsTopBottomParts(&actor->pos, &inChunk, &chunkX, &chunkZ);
            if ((chunkX == chunk->x) && (chunkZ == chunk->z)) {
                WorldFindTriangle(chunk, &inChunk, actor->triangles, &actor->ground, 0, &actor->walkmesh, actor->model);
                if (!(actor->flags & ACTOR_FLIES)) {
                    actor->pos.vy = actor->ground + WorldGetModelYOffset(actor->walkmesh, actor->model);
                }
                actor->flags |= ACTOR_VISIBLE;
            }
        }
    }

    UpdateZolomGroundHeight(chunk);
    WorldTrackEnterChunk(chunk);
}
