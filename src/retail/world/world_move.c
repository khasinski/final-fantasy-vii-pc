//! PSYQ=3.3 CC1=2.6.3
// Moves the player and the camera, and draws the ground around them.
#include "world_actor.h"
#include "world_camera.h"
#include "world_math.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_terrain.h"
#include "world_track.h"
#include <main/cd.h>
#include "world_probe.h"
#include <inline_o.h>

#define NUM_SIDES 2
#define NUM_PROBES (NUM_DIRECTIONS * NUM_PLACES) // of one side
#define MAX_WAITING 10
#define PROBE_START(probe, angle)                                                                                      \
    WorldExtractLoopCoordsTopBottomParts(&(probe)->position, &(probe)->inChunk, &(probe)->chunkX, &(probe)->chunkZ);      \
    (probe)->state = PROBE_WAITING;                                                                                    \
    (probe)->height = 0;                                                                                               \
    (probe)->triangle = NULL;                                                                                          \
    (probe)->turn = angle
#define SAME_CHUNK(a, b) ((a)->chunkX == (b)->chunkX && (a)->chunkZ == (b)->chunkZ)
#define LOOK_AHEAD 8192
#define MAX_WAITING_BLOCKS 3
#define MAX_WAITING_FRAMES 300

void WorldPlayerMove(VECTOR* start, VECTOR* player, VECTOR* end, s16 angle);

// Sets the place to which the move leads after a turn, and its four neighbours
void WorldSetMapPosAndNeighbors(WorldProbe* probes, SVECTOR* moved, SVECTOR* turn, s32 distance) {
    MATRIX m;
    VECTOR position;

    RotMatrix(turn, &m);
    SetRotMatrix(&m);
    gte_ldv0(moved);
    gte_rt();
    gte_stlvnl(&position);

    probes[0].position = position;
    PROBE_START(&probes[0], turn->vy);

    probes[1].position = position;
    probes[1].position.vx -= distance;
    PROBE_START(&probes[1], turn->vy);

    probes[2].position = position;
    probes[2].position.vx += distance;
    PROBE_START(&probes[2], turn->vy);

    probes[3].position = position;
    probes[3].position.vz -= distance;
    PROBE_START(&probes[3], turn->vy);

    probes[4].position = position;
    probes[4].position.vz += distance;
    PROBE_START(&probes[4], turn->vy);
}

// Moves the player to the first free place, with the smallest turn, and draws the ground around the player
void WorldPlayerMove(VECTOR* start, VECTOR* player, VECTOR* end, s16 angle) {
    WorldProbe probes[NUM_SIDES][NUM_DIRECTIONS][NUM_PLACES];
    WorldProbe* waiting[MAX_WAITING];
    SVECTOR moved;
    SVECTOR turn;
    SVECTOR origin;
    SVECTOR playerInChunk;
    SVECTOR centerInChunk;
    VECTOR center;
    MATRIX m;
    s32 visible[5][5];
    s16 chunkX;
    s16 chunkZ;
    s16 x;
    s16 z;
    s16 dx;
    s16 dz;
    VECTOR* position;
    WorldChunk* first;
    WorldChunk* last;
    WorldChunk* chunk;
    WorldChunk* previous;
    WorldProbe* probe;
    WorldProbe* found;
    WorldProbe** next;
    WorldProbe** lastWaiting;
    WorldProbe** other;
    s32 distance;
    s32 step;
    s32 shift;

    position = NULL;
    first = NULL;
    last = NULL;
    moved.vy = 0;
    g_WorldPlayerReady = 0;
    distance = end->vx - start->vx;
    if (distance < -WORLD_WIDTH / 2) {
        distance += WORLD_WIDTH;
    } else if (distance >= WORLD_WIDTH / 2) {
        distance -= WORLD_WIDTH;
    }
    moved.vx = distance;
    distance = end->vz - start->vz;
    if (distance < -WORLD_HEIGHT / 2) {
        distance += WORLD_HEIGHT;
    } else if (distance >= WORLD_HEIGHT / 2) {
        distance -= WORLD_HEIGHT;
    }
    moved.vz = distance;
    TransMatrix(&m, start);
    turn.vx = turn.vz = 0;
    WorldExtractLoopCoordsTopBottomParts(player, &playerInChunk, &chunkX, &chunkZ);
    WorldCameraFollow(player, 0);
    WorldGetCameraTarget(&center);
    WorldExtractLoopCoordsTopBottomParts(&center, &centerInChunk, &x, &z);
    if (x - chunkX > CHUNK_COLUMNS / 2) {
        x -= CHUNK_COLUMNS;
    } else if (x - chunkX < -CHUNK_COLUMNS / 2) {
        x += CHUNK_COLUMNS;
    }
    if (z - chunkZ > CHUNK_ROWS / 2) {
        z -= CHUNK_ROWS;
    } else if (z - chunkZ < -CHUNK_ROWS / 2) {
        z += CHUNK_ROWS;
    }
    if (x > chunkX) {
        centerInChunk.vx += CHUNK_SIZE;
    } else if (x < chunkX) {
        centerInChunk.vx -= CHUNK_SIZE;
    }
    if (z > chunkZ) {
        centerInChunk.vz += CHUNK_SIZE;
    } else if (z < chunkZ) {
        centerInChunk.vz -= CHUNK_SIZE;
    }

    turn.vy = 0;
    SetTransMatrix(&m);
    distance = 200;
    if (WorldGetModelIdFromPcEntity() == MODEL_TINY_BRONCO) {
        distance = 350;
    }
    shift = 0;
    if (g_WorldPlayerStep == STEP_FORWARD || g_WorldBridgeBlocked) {
        shift = 1;
    }
    step = (0x500 << shift) >> 3;
    for (probe = probes[0][0]; probe < probes[1][0]; probe += NUM_PLACES) {
        WorldSetMapPosAndNeighbors(probe, &moved, &turn, distance);
        turn.vy += step;
    }
    turn.vy = 0;
    for (probe = probes[1][0]; probe < probes[2][0]; probe += NUM_PLACES) {
        WorldSetMapPosAndNeighbors(probe, &moved, &turn, distance);
        turn.vy -= step;
    }

    waiting[0] = probes[0][0];
    lastWaiting = &waiting[1];
    next = waiting;
    while (next < lastWaiting) {
        x = (*next)->chunkX;
        z = (*next)->chunkZ;
        previous = NULL;
        if (next == waiting) {
            WorldPlayerShow();
        }
        next++;
        for (chunk = g_WorldChunks; chunk != NULL; previous = chunk, chunk = chunk->next) {
            if (chunk->x == x && chunk->z == z) {
                break;
            }
        }
        if (chunk == NULL) {
            WorldPlayerHide();
            goto notLoaded; // without it the end of the loop needs one more test
        }
        if (previous != NULL) {
            previous->next = chunk->next;
        } else {
            g_WorldChunks = chunk->next;
        }
        chunk->next = NULL;
        if (first == NULL) {
            first = chunk;
            last = first;
        }
        if (last == NULL) {
            WorldDebugError(17);
        }
        last->next = chunk;
        last = chunk;
        WorldGetChunkOffset(chunk, chunkX, chunkZ, &dx, &dz);
        origin.vx = (dx << CHUNK_SHIFT) - centerInChunk.vx;
        origin.vy = -centerInChunk.vy;
        origin.vz = (dz << CHUNK_SHIFT) - centerInChunk.vz;
        WorldSetTranslationVectorInViewSpace(&origin);
        WorldTransformVertices(chunk->vertices, WorldGetFogDistance());
        ReadRotMatrix(&m);
        if (next == &waiting[1]) {
            WorldBridgeSwing(chunkX, chunkZ);
        }

        found = WorldProbeChunk(chunk, probes[g_WorldProbeSide], x, z);
        if (found != NULL) {
            for (other = next; other < lastWaiting; other++) {
                if (SAME_CHUNK(*other, found)) {
                    break;
                }
            }
            if (other >= lastWaiting) {
                if (lastWaiting < &waiting[MAX_WAITING]) {
                    *lastWaiting++ = found;
                } else {
                    WorldDebugError(20);
                }
            }
        }
        found = WorldProbeChunk(chunk, probes[!g_WorldProbeSide], x, z);
        if (found != NULL) {
            for (other = next; other < lastWaiting; other++) {
                if (SAME_CHUNK(*other, found)) {
                    break;
                }
            }
            if (other >= lastWaiting) {
                if (lastWaiting < &waiting[MAX_WAITING]) {
                    *lastWaiting++ = found;
                } else {
                    WorldDebugError(21);
                }
            }
        }
        for (probe = probes[0][0]; probe < probes[2][0]; probe += NUM_PLACES) {
            for (found = probe; found < probe + NUM_PLACES; found++) {
                if (found->chunkX == x && found->chunkZ == z && found->state == PROBE_WAITING) {
                    found->state = PROBE_SKIPPED;
                }
            }
        }

        SetRotMatrix(&m);
        WorldActorsUpdateInChunk(chunk);
        WorldSetTranslationVectorInViewSpace(&origin);
        WorldProjectVertices();
        WorldDrawTriangles(chunk->triangles, &chunk->triangles[chunk->numTriangles], chunk->normals,
                           WorldAllocPrims(chunk->numTriangles));
    }

    for (probe = probes[g_WorldProbeSide][0]; probe < probes[g_WorldProbeSide][0] + NUM_PROBES; probe += NUM_PLACES) {
        if (IS_ALL_FREE(probe)) {
            break;
        }
    }
    if (probe < probes[g_WorldProbeSide][0] + NUM_PROBES) {
        g_WorldPlayerPosition = probe->position;
        g_WorldPlayerPosition.vy = probe->height;
        WorldSetPcEntityTerrainData(probe->ground);
        WorldPlayerSetPosition(&g_WorldPlayerPosition);
        position = &g_WorldPlayerPosition;
        if (g_WorldTrackRestart) {
            g_WorldTrackRestart = 0;
            WorldTrackFind(probe->chunk, probe->triangle);
        }
        g_WorldPlayerChunk = probe->chunk;
        g_WorldPlayerTriangle = probe->triangle;
        g_WorldPlayerDrawnTriangle = probe->triangle;
        WorldActorBlendTurn(probe->turn);
    } else if (g_WorldProbeFrames >= 8) {
        // Nothing free on this side: try the other one, but do not change the side again within 8 frames
        for (probe = *probes[!g_WorldProbeSide]; probe < probes[!g_WorldProbeSide][0] + NUM_PROBES;
             probe += NUM_PLACES) {
            if (IS_ALL_FREE(probe)) {
                break;
            }
        }
        if (probe < probes[!g_WorldProbeSide][0] + NUM_PROBES) {
            g_WorldPlayerPosition = probe->position;
            g_WorldPlayerPosition.vy = probe->height;
            WorldSetPcEntityTerrainData(probe->ground);
            WorldPlayerSetPosition(&g_WorldPlayerPosition);
            position = &g_WorldPlayerPosition;
            if (g_WorldTrackRestart) {
                g_WorldTrackRestart = 0;
                WorldTrackFind(probe->chunk, probe->triangle);
            }
            g_WorldPlayerChunk = probe->chunk;
            g_WorldPlayerTriangle = probe->triangle;
            g_WorldPlayerDrawnTriangle = probe->triangle;
            WorldActorBlendTurn(probe->turn);
            g_WorldProbeFrames = 0;
            g_WorldProbeSide = !g_WorldProbeSide;
        }
    }
    g_WorldPlayerReady = 1;
    if (position != NULL) {
        if (g_WorldPlayerStep) {
            g_WorldPlayerStep = STEP_NONE;
        }
    } else if (g_WorldPlayerStep == STEP_REQUESTED) {
        g_WorldPlayerStep = STEP_FORWARD;
    }
    g_WorldBridgeBlocked -= g_WorldBridgeBlocked > 0;

notLoaded:
    if (position == NULL) {
        WorldPlayerStepBack();
        if (WorldGetPcEntityTerrainId() == TERRAIN_ROPE_BRIDGE) {
            g_WorldBridgeBlocked = 5;
        }
    }
    g_WorldProbeFrames++;

    WorldExtractLoopCoordsTopBottomParts(player, &playerInChunk, &x, &z);
    WorldFindVisibleChunks(player, angle, visible);
    previous = NULL;
    chunk = g_WorldChunks;
    while (chunk != NULL) {
        if (WorldGetChunkOffset(chunk, x, z, &dx, &dz) && visible[dz + 2][dx + 2]) {
            origin.vx = (dx << CHUNK_SHIFT) - centerInChunk.vx;
            origin.vy = -centerInChunk.vy;
            origin.vz = (dz << CHUNK_SHIFT) - centerInChunk.vz;
            WorldSetTranslationVectorInViewSpace(&origin);
            WorldTransformVertices(chunk->vertices, WorldGetFogDistance());
            WorldActorsUpdateInChunk(chunk);
            WorldSetTranslationVectorInViewSpace(&origin);
            WorldProjectVertices();
            WorldDrawTriangles(chunk->triangles, &chunk->triangles[chunk->numTriangles], chunk->normals,
                               WorldAllocPrims(chunk->numTriangles));
            if (previous != NULL) {
                previous->next = chunk->next;
            } else {
                g_WorldChunks = chunk->next;
            }
            chunk->next = NULL;
            if (first == NULL) {
                first = chunk;
                last = first;
            }
            if (last == NULL) {
                WorldDebugError(19);
            }
            last->next = chunk;
            last = chunk;
            if (previous != NULL) {
                chunk = previous->next;
            } else {
                chunk = g_WorldChunks;
            }
        } else {
            previous = chunk;
            chunk = chunk->next;
        }
    }
    if (first != NULL && last != NULL) {
        last->next = g_WorldChunks;
        g_WorldChunks = first;
    }
}

s32 WorldBridgeIsBlocked(void) { return g_WorldBridgeBlocked; }

void WorldBridgeSetBlocked(s32 frames) { g_WorldBridgeBlocked = frames; }

void WorldPlayerMoved(void) {}

void WorldMapLoadingInit(void) {
    WorldInitLoadMapFileStruct();
    InitChunkNodePool();
    InitChunkPool();
    g_WorldTrackRestart = 0;
    g_WorldPlayerReady = 0;
    g_WorldPlayerChunk = NULL;
    g_WorldPlayerTriangle = NULL;
    g_WorldMapLoadingOn = 1;
    g_WorldPlayerStep = STEP_NONE;
    g_WorldPlayerStepDistance = 0;
    g_WorldBridgeBlocked = 0;
}

void WorldAbortMapLoadingWrapper(void) { WorldAbortMapLoading(); }

// Stops the loading and gives up the block which is being read, unless it has already arrived
void WorldAbortMapLoading(void) {
    WorldBlock* block;
    WorldBlock* previous;
    WorldBlock* head;

    g_WorldMapLoadingOn = 0;
    if (g_WorldLoadingBlock >= 0) {
        if (g_WorldBlockTimer >= g_WorldFrameSteps * BLOCK_PAUSE) {
            previous = NULL;
            SystemCdromAbortLoading();
            block = g_WorldWaitingBlocks;
            while (block != NULL) {
                if (block == &g_WorldBlocks[g_WorldLoadingBlock]) {
                    break;
                }
                previous = block;
                block = block->next;
            }
            if (block == NULL) {
                WorldDebugError(13);
            }
            if (previous != NULL) {
                previous->next = block->next;
            } else {
                g_WorldWaitingBlocks = block->next;
            }
            head = g_WorldFreeBlocks;
            g_WorldFreeBlocks = block;
            g_WorldBlockTimer = 0;
            g_WorldLoadingBlock = -1;
            block->next = head;
        }
    }
}

void WorldResumeMapLoading(void) { g_WorldMapLoadingOn = 1; }

// Never called
s32 WorldIsMapLoadingOn(void) { return g_WorldMapLoadingOn; }

void WorldUpdateStreamingAndPlayer(s16 angle, s32 isDrawn) {
    VECTOR position;
    VECTOR moved;
    VECTOR previous;
    SVECTOR offset;
    VECTOR ahead;
    s16 chunkX;
    s16 chunkZ;
#if defined(RETAIL_USA) || defined(RETAIL_JP)
    s32 frames;
#endif

    WorldSetPcEntityAsActiveEntity();
    WorldGetPosFromPcEntity(&position);
    WorldGetPos2FromPcEntity(&previous);
    if (g_WorldMapLoadingOn != 0) {
        offset.vx = offset.vy = 0;
        offset.vz = -LOOK_AHEAD;
        WorldRotateVectorByYAngle(&offset, -angle);
        ahead.vx = offset.vx + position.vx;
        ahead.vy = position.vy;
        ahead.vz = offset.vz + position.vz;
        if (ahead.vx < 0) {
            ahead.vx += WORLD_WIDTH;
        } else if (ahead.vx > WORLD_WIDTH - 1) {
            ahead.vx -= WORLD_WIDTH;
        }
        if (ahead.vz < 0) {
            ahead.vz += WORLD_HEIGHT;
        } else if (ahead.vz > WORLD_HEIGHT - 1) {
            ahead.vz -= WORLD_HEIGHT;
        }
        WorldQueueBlocksAroundPos(&ahead);
        WorldRequestVisibleChunks(&position, angle);
        WorldExtractLoopCoordsTopBottomParts(&ahead, NULL, &chunkX, &chunkZ);
        WorldLoadClosestMapFileBlock(chunkX, chunkZ);
        UpdateRegionLoad();
        WorldChunksFill();
#if defined(RETAIL_USA) || defined(RETAIL_JP)
        // The screen fades and the player waits when too many blocks have been missing for so many frames
        frames = g_WorldWaitingFrames;
        g_WorldWaitingFrames = (WorldGetNumberOfMapToLoad() >= MAX_WAITING_BLOCKS) ? g_WorldWaitingFrames + 1 : 0;
        if (frames < MAX_WAITING_FRAMES) {
            if (g_WorldWaitingFrames >= MAX_WAITING_FRAMES) {
                WorldWaitForBlocks(WAIT_START);
            }
        } else if (g_WorldWaitingFrames == 0) {
            WorldWaitForBlocks(WAIT_END);
        }
#else
        g_WorldWaitingFrames = (WorldGetNumberOfMapToLoad() >= MAX_WAITING_BLOCKS) ? g_WorldWaitingFrames + 1 : 0;
#endif
    }
    if (WorldGetEnterState() == ENTER_LEAVES) {
        WorldMovePcEntityByDistance(0);
    } else if (g_WorldPlayerStep == STEP_FORWARD) {
        WorldMovePcEntityByDistance(g_WorldPlayerStepDistance);
    }
    WorldGetPosFromPcEntity(&moved);
    g_WorldCenterDistance = 5500;
    g_WorldPaletteDistance = (WorldGetMapId() == WORLD_MAP_UNDERWATER) ? 16000 : 0;
    if (isDrawn != 0) {
        WorldPlayerMove(&previous, &position, &moved, angle);
    }
    if (WorldInputHasNoDelay() != 0) {
        WorldPlayerMoved();
    }
}

void WorldTrackRequestRestart(void) { g_WorldTrackRestart = 1; }

s32 WorldPlayerIsReady(void) { return g_WorldPlayerReady; }

s32 IsChunkLoaded(s16 x, s16 z) {
    WorldChunk* chunk;

    chunk = g_WorldChunks;
    while (chunk != NULL) {
        if (chunk->x == x && chunk->z == z) {
            break;
        }
        chunk = chunk->next;
    }
    return chunk != NULL;
}
