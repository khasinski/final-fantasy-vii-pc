//! PSYQ=3.3 CC1=2.6.3
// The Midgar Zolom: its way through the marsh, its sprites and the bite.
#include "world_actor.h"
#include "world_chunk.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_script.h"
#include "world_stream.h"
#include "world_zolom.h"

#define SEGMENT_SIZE 15 // from the first to the last texel of a picture

#define STEP 100
#define MAP_X 0x34000 // corner of the marsh
#define MAP_Z 0x20000

#define MARSH_MIDDLE_X 0x36000
#define MARSH_MIDDLE_Z 0x23A97

// The first segment is the end of the tail, the last one is the head. Four pictures for the tail
// and four for the head; the segments between them all have the first one of the head
void WorldZolomInit(void) {
    s32 i;
    s32 j;
    POLY_FT4* prim;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < NUM_SEGMENTS; j++) {
            prim = &g_WorldZolomPrims[i][j];
            prim->r0 = prim->g0 = prim->b0 = 128;
            setPolyFT4(prim);
            prim->clut = j < 4 ? getClut(64, 488 - j) : j >= 8 ? getClut(64, 492 - j) : getClut(64, 484);
            prim->tpage = getTPage(0, 0, 960, 0);
            prim->u2 = j < 4 ? (7 - j) * 16 : j >= 8 ? (11 - j) * 16 : 48;
            prim->v0 = prim->v1 = 224;
            prim->u2 = prim->u0 = prim->u2; // the second store is in the original
            prim->v2 = prim->v3 = prim->v0 + SEGMENT_SIZE;
            prim->u1 = prim->u3 = prim->u0 + SEGMENT_SIZE;
        }
    }
    g_WorldZolomTurnFrames = g_WorldZolomTurn = 0;
    g_WorldZolomHit = g_WorldZolomActive = g_WorldZolomSide = 0;
    for (i = NUM_STORED_TRIANGLES - 1; i >= 0; i--) {
        g_WorldZolomTriangles[i].tri = NULL;
    }
}

// Behind the marsh, on the side away from the player
void WorldZolomReset(void) {
    VECTOR position;
    WorldZolomPoint* point;

    WorldGetPosFromPcEntity(&position);
    if (position.vz <= MARSH_MIDDLE_Z) {
        for (point = g_WorldZolomTrail; point < &g_WorldZolomTrail[TRAIL_SIZE]; point++) {
            point->x = 8200;
            point->z = 25400;
            point->height = 0;
            point->angle = 0;
        }
    } else {
        for (point = g_WorldZolomTrail; point < &g_WorldZolomTrail[TRAIL_SIZE]; point++) {
            point->x = 7500;
            point->z = 4600;
            point->height = 0;
            point->angle = 0;
        }
    }
    g_WorldZolomAngle = FULL_TURN / 4;
    g_WorldZolomHead = g_WorldZolomTrail;
}

void WorldZolomStart(void) {
    if (g_WorldZolomActive == 0) {
        WorldZolomReset();
        g_WorldZolomActive = 1;
    }
}

s32 WorldZolomIsNear(void) {
    VECTOR position;

    WorldGetPosFromPcEntity(&position);
    return g_WorldZolomActive != 0 && position.vx - 0x30000 < 0x10000U && position.vz - 0x1C000 < 0x10000U;
}

s32 WorldZolomGetSide(void) { return g_WorldZolomSide; }

// Moves the head one step. It turns towards a player in the marsh, on foot or on a chocobo, otherwise it wanders
void WorldZolomMove(void) {
    SVECTOR step;
    VECTOR player;
    WorldZolomPoint* next;
    s16 turn;
    s16 distance;
    s16 other;

    step.vx = step.vy = 0;
    step.vz = STEP;
    WorldRotateVectorByYAngle(&step, g_WorldZolomAngle);
    next = g_WorldZolomHead + 1;
    if (next >= &g_WorldZolomTrail[TRAIL_SIZE]) {
        next = g_WorldZolomTrail;
    }
    next->x = g_WorldZolomHead->x + step.vx;
    next->z = g_WorldZolomHead->z + step.vz;
    next->angle = g_WorldZolomAngle;
    if ((WorldIsPcEntityModelInMask(CHARACTER_MASK) || WorldIsPlayerOnChocobo()) &&
        WorldGetPcEntityTerrainId() == TERRAIN_MARSH) {
        WorldGetPosFromPcEntity(&player);
        player.vx -= MAP_X;
        player.vz -= MAP_Z;
        distance = DISTANCE(next->x, player.vx) + DISTANCE(next->z, player.vz);
        turn = distance > 300 ? 300000 / distance : 0;

        step.vx = step.vy = 0;
        step.vz = STEP;
        WorldRotateVectorByYAngle(&step, turn + g_WorldZolomAngle);
        other = DISTANCE(g_WorldZolomHead->x + step.vx, player.vx) + DISTANCE(g_WorldZolomHead->z + step.vz, player.vz);
        if (other < distance) {
            next->x = g_WorldZolomHead->x + step.vx;
            next->z = g_WorldZolomHead->z + step.vz;
            next->angle = turn + g_WorldZolomAngle;
        }

        step.vx = step.vy = 0;
        step.vz = STEP;
        WorldRotateVectorByYAngle(&step, g_WorldZolomAngle - turn);
        other = DISTANCE(g_WorldZolomHead->x + step.vx, player.vx) + DISTANCE(g_WorldZolomHead->z + step.vz, player.vz);
        if (other < distance) {
            next->x = g_WorldZolomHead->x + step.vx;
            next->z = g_WorldZolomHead->z + step.vz;
            next->angle = g_WorldZolomAngle - turn;
        }
        g_WorldZolomAngle = next->angle;
    } else if (g_WorldZolomTurnFrames-- <= 0) {
        g_WorldZolomTurnFrames = (WorldRandom() + 64) >> 2;
        g_WorldZolomTurn = (WorldRandom() - 128) >> 2;
    }
    g_WorldZolomHead = next;
    g_WorldZolomAngle += g_WorldZolomTurn;
    if (g_WorldZolomAngle < 0) {
        g_WorldZolomAngle += FULL_TURN;
    } else if (g_WorldZolomAngle >= FULL_TURN) {
        g_WorldZolomAngle -= FULL_TURN;
    }
}

void WorldDrawZolomSegments(void) {
    s32 buffer;
    VECTOR camera;
    WorldZolomPoint* point;
    POLY_FT4* prim;
    s32 origin;
    s32 distance;

    buffer = WorldGetCurrRenderBufferId();
    WorldGetCameraTarget(&camera);
    point = g_WorldZolomHead - 1;
    if (point < g_WorldZolomTrail) {
        point = &g_WorldZolomTrail[TRAIL_SIZE - 1];
    }
    for (prim = g_WorldZolomPrims[buffer]; prim < &g_WorldZolomPrims[buffer][NUM_SEGMENTS]; prim++) {
        point += 4;
        if (point >= &g_WorldZolomTrail[TRAIL_SIZE]) {
            point -= TRAIL_SIZE;
        }
        if (IsChunkLoaded((point->x >> CHUNK_SHIFT) + (MAP_X >> CHUNK_SHIFT),
                          (point->z >> CHUNK_SHIFT) + (MAP_Z >> CHUNK_SHIFT))) {
            origin = camera.vx - MAP_X;
            distance = point->x - origin;
            if (distance >= -DRAW_DISTANCE && distance <= DRAW_DISTANCE) {
                GROUND_X(prim) = distance;
                origin = camera.vz - MAP_Z;
                distance = point->z - origin;
                if (distance >= -DRAW_DISTANCE && distance <= DRAW_DISTANCE) {
                    GROUND_Z(prim) = distance;
                    WorldDrawGroundQuad(300, 300,
                                        point->height - WorldGetHorizonCurveDrop(GROUND_X(prim), GROUND_Z(prim)) * 4,
                                        point->angle + HALF_TURN, prim, 0);
                }
            }
        }
    }
}

void UpdateZolomGroundHeight(WorldChunk* chunk) {
    VECTOR position;
    SVECTOR inChunk;
    s16 chunkX;
    s16 chunkZ;
    s32 hit;

    if (WorldZolomIsNear() == 0) {
        return;
    }
    position.vx = g_WorldZolomHead->x + MAP_X;
    position.vz = g_WorldZolomHead->z + MAP_Z;
    WorldExtractLoopCoordsTopBottomParts(&position, &inChunk, &chunkX, &chunkZ);
    if (chunkX == chunk->x && chunkZ == chunk->z) {
        hit = WorldFindTriangle(chunk, &inChunk, g_WorldZolomTriangles, &g_WorldZolomHead->height, NULL, NULL,
                                MODEL_ZOLOM);
        g_WorldZolomHit = hit;
        if (hit == 0) {
            g_WorldZolomHead->height = 0;
        }
    }
}

void WorldUpdateZolom(void) {
    VECTOR position;
    s32 terrain;
    s32 model;

    WorldGetPosFromPcEntity(&position);
    if (WorldZolomIsNear()) {
        if (g_WorldZolomHit == 0) { // outside the marsh, it goes back
            g_WorldZolomHead->x = (g_WorldZolomHead->x * 63 + 10000) >> 6;
            g_WorldZolomHead->z = (g_WorldZolomHead->z * 63 + 15000) >> 6;
            g_WorldZolomAngle = g_WorldZolomHead->angle + HALF_TURN;
        }
        g_WorldZolomHit = 0;
        if (DISTANCE(position.vx - g_WorldZolomHead->x, MAP_X) + DISTANCE(position.vz - g_WorldZolomHead->z, MAP_Z) >
                200 ||
            (!WorldIsPcEntityModelInMask(CHARACTER_MASK) && !WorldIsPlayerOnChocobo())) {
            WorldZolomMove();
        } else {
            WorldStartEvent(EVENT_ZOLOM_BITES);
            g_WorldZolomActive = 0;
        }
        WorldDrawZolomSegments();
    }
    terrain = TERRAIN(WorldGetPcEntityTerrainId());
    model = WorldGetModelIdFromPcEntity();
    if (model != g_WorldPlayerModel) {
        terrain = g_WorldPlayerTerrain;
    }
    g_WorldPlayerModel = model;
    if (terrain == TERRAIN_MARSH && g_WorldPlayerTerrain == TERRAIN_GRASS) {
        g_WorldZolomSide = position.vx > MARSH_MIDDLE_X;
    }
    g_WorldPlayerTerrain = terrain;
}
