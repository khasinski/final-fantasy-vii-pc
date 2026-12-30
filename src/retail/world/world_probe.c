//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_movement.h"
#include "world_probe.h"

#define MAX_STEP_HEIGHT 200 // when getting off a chocobo

// Fills the places inside a chunk, up to the first direction when that one is free.
// Returns the first one that waits for another chunk
WorldProbe* WorldProbeChunk(WorldChunk* chunk, WorldProbe (*probes)[NUM_PLACES], s16 chunkX, s16 chunkZ) {
    VECTOR player;
    WorldProbe* waiting;
    s32 model;
    WorldStoredTriangle* triangles;
    WorldProbe* probe;
    s32 i;
    s32 isFree;

    waiting = NULL;
    WorldGetPosFromPcEntity(&player);
    triangles = WorldPlayerGetTriangles();
    model = WorldGetModelIdFromActiveEntity();
    i = 0;
    if (WorldGetEnterState() == ENTER_LEAVES && WorldIsPlayerOnChocobo()) {
        do {
            for (probe = probes[i]; probe < &probes[i][NUM_PLACES]; probe++) {
                if (probe->state == PROBE_WAITING) {
                    if (probe->chunkX == chunkX && probe->chunkZ == chunkZ) {
                        probe->chunk = chunk;
                        probe->height = player.vy;
                        if (WorldFindTriangle(chunk, &probe->inChunk, triangles, &probe->height, &probe->triangle,
                                              &probe->ground, model)) {
                            if (DISTANCE(probe->height, player.vy) < MAX_STEP_HEIGHT) {
                                probe->state = PROBE_FREE;
                            } else {
                                probe->state = PROBE_BLOCKED;
                            }
                        } else {
                            probe->state = PROBE_BLOCKED;
                        }
                    } else if (waiting == NULL) {
                        waiting = probe;
                    }
                }
            }
            isFree = IS_ALL_FREE(probes[i]);
            if (i == 0 && isFree) {
                break;
            }
        } while (++i < NUM_DIRECTIONS);
    } else {
        do {
            for (probe = probes[i]; probe < &probes[i][NUM_PLACES]; probe++) {
                if (probe->state == PROBE_WAITING) {
                    if (probe->chunkX == chunkX && probe->chunkZ == chunkZ) {
                        probe->chunk = chunk;
                        probe->height = player.vy;
                        if (WorldFindTriangle(chunk, &probe->inChunk, triangles, &probe->height, &probe->triangle,
                                              &probe->ground, model)) {
                            probe->state = PROBE_FREE;
                        } else {
                            probe->state = PROBE_BLOCKED;
                        }
                    } else if (waiting == NULL) {
                        waiting = probe;
                    }
                }
            }
            isFree = IS_ALL_FREE(probes[i]);
            if (i == 0 && isFree) {
                break;
            }
        } while (++i < NUM_DIRECTIONS);
    }
    return waiting;
}
