//! PSYQ=3.3 CC1=2.6.3
#include <host/enhancements.h>
#include "world_actor.h"
#include "world_chunk.h"
#include "world_render.h"
#include "world_stream.h"
#include "world_terrain.h"

#define HALF_VIEW 0x380 // angle
#define MAX_WAITING_CHUNKS 16

WorldChunk* AllocChunk(void);

// Marks the chunks around a position that are inside the angle of view. The nearest nine always are
void WorldFindVisibleChunks(VECTOR* position, s32 angle, s32 (*visible)[5]) {
    MATRIX m;
    SVECTOR forward = {0, 0, 0xF000, 0};
    SVECTOR rotation = {0, 0, 0, 0};
    VECTOR offset;
    VECTOR chunk;
    VECTOR leftSide;
    VECTOR rightSide;
    VECTOR left;
    VECTOR right;
    VECTOR origin = {0, 0, 0, 0};
    s32 flag;
    s16 x;
    s16 z;

    TransMatrix(&m, &origin);
    SetTransMatrix(&m);
    {
        s32 halfView = HostWidescreen() ? HALF_VIEW + HALF_VIEW / 3 : HALF_VIEW;
        rotation.vy = -angle + halfView;
        RotMatrix(&rotation, &m);
        SetRotMatrix(&m);
        RotTrans(&forward, &left, &flag);
        rotation.vy = -angle - halfView;
        RotMatrix(&rotation, &m);
        SetRotMatrix(&m);
        RotTrans(&forward, &right, &flag);
    }
    offset.vx = (position->vx & (CHUNK_SIZE - 1)) - CHUNK_SIZE / 2;
    offset.vy = 0;
    offset.vz = (position->vz & (CHUNK_SIZE - 1)) - CHUNK_SIZE / 2;
    chunk.vy = 0;
    for (z = -2; z < 3; z++) {
        for (x = -2; x < 3; x++) {
            if (ABS(x) < 2 && ABS(z) < 2) {
                visible[z + 2][x + 2] = 1;
            } else {
                chunk.vx = x * CHUNK_SIZE - offset.vx;
                chunk.vz = z * CHUNK_SIZE - offset.vz;
                OuterProduct12(&left, &chunk, &leftSide);
                OuterProduct12(&right, &chunk, &rightSide);
                visible[z + 2][x + 2] = leftSide.vy < 0 && rightSide.vy > 0;
            }
        }
    }
}

// Gets the way from x, z to the chunk, around the world. Returns whether they are at most two chunks apart
s32 WorldGetChunkOffset(WorldChunk* chunk, s16 x, s16 z, s16* dx, s16* dz) {
    s32 nearby;
    s32 distanceZ;

    *dx = (u16)chunk->x - x;
    if (*dx > CHUNK_COLUMNS / 2) {
        *dx -= CHUNK_COLUMNS;
    } else if (*dx < -CHUNK_COLUMNS / 2) {
        *dx += CHUNK_COLUMNS;
    }
    *dz = (u16)chunk->z - z;
    if (*dz > CHUNK_ROWS / 2) {
        *dz -= CHUNK_ROWS;
    } else if (*dz < -CHUNK_ROWS / 2) {
        *dz += CHUNK_ROWS;
    }
    nearby = 0;
    if (abs(*dx) < 3) {
        distanceZ = abs(*dz);
        nearby = distanceZ < 3;
    }
    return nearby;
}

// Asks for the ground which the camera sees and which is neither loaded nor waiting
void WorldRequestVisibleChunks(VECTOR* position, s16 angle) {
    s32 visible[5][5];
    s16 chunkX;
    s16 chunkZ;
    s16 x;
    s16 z;
    WorldChunk* chunk;
    WorldBlock* request;
    s16 cx;
    s16 cz;
    s16 blockId;

    if (ExpireChunks() < MAX_WAITING_CHUNKS) {
        WorldExtractLoopCoordsTopBottomParts(position, NULL, &chunkX, &chunkZ);
        WorldFindVisibleChunks(position, angle, visible);
        for (chunk = g_WorldChunks; chunk != NULL; chunk = chunk->next) {
            if (WorldGetChunkOffset(chunk, chunkX, chunkZ, &x, &z) != 0) {
                visible[z + 2][x + 2] = 0;
            }
        }
        for (chunk = g_WorldWaitingChunks; chunk != NULL; chunk = chunk->next) {
            if (WorldGetChunkOffset(chunk, chunkX, chunkZ, &x, &z) != 0) {
                visible[z + 2][x + 2] = 0;
            }
        }
        for (z = 0; z < 5; z++) {
            for (x = 0; x < 5; x++) {
                if (visible[z][x] != 0) {
                    cx = (x + (u16)chunkX) - 2;
                    if (cx < 0) {
                        cx = (x + (u16)chunkX) - 2 + CHUNK_COLUMNS;
                    } else if (cx >= CHUNK_COLUMNS) {
                        cx = (x + (u16)chunkX) - 2 - CHUNK_COLUMNS;
                    }
                    cz = ((u16)z + (u16)chunkZ) - 2;
                    if (cz < 0) {
                        cz = ((u16)z + (u16)chunkZ) - 2 + CHUNK_ROWS;
                    } else if (cz >= CHUNK_ROWS) {
                        cz = ((u16)z + (u16)chunkZ) - 2 - CHUNK_ROWS;
                    }
                    chunk = AllocChunk();
                    if (chunk != NULL) {
                        blockId = (cz >> 2) * BLOCK_COLUMNS + (cx >> 2);
                        chunk->z = cz;
                        chunk->x = cx;
                        if (WorldGetElementWithBlockIdAndSetItFirst(blockId) != NULL) {
                            WorldRequestChunk(chunk);
                        } else if (IsRegionLoading(blockId) == 0) {
                            if (g_WorldFreeBlockRequests == NULL) {
                                WorldDebugError(15);
                            }
                            request = g_WorldFreeBlockRequests;
                            request->id = blockId;
                            g_WorldFreeBlockRequests = request->next;
                            WorldAssignRegionToNode(request);
                        }
                    }
                }
            }
        }
    }
}

// Moves a free chunk, or the one that has not been drawn for the longest time, to the waiting ones
WorldChunk* AllocChunk(void) {
    WorldChunk* chunk;
    WorldChunk* previous;
    WorldChunk* head;

    chunk = NULL;
    if (g_WorldFreeChunks != NULL) {
        chunk = g_WorldFreeChunks;
        g_WorldFreeChunks = chunk->next;
    } else if (g_WorldChunks != NULL) {
        chunk = g_WorldChunks;
        previous = NULL;
        while (chunk->next != NULL) {
            previous = chunk;
            chunk = chunk->next;
        }
        if (previous != NULL) {
            previous->next = NULL;
        } else {
            g_WorldChunks = NULL;
        }
        WorldActorsForgetChunk(chunk->x, chunk->z);
    }
    if (chunk != NULL) {
        head = g_WorldWaitingChunks;
        g_WorldWaitingChunks = chunk;
        chunk->age = 0;
        chunk->next = head;
    }
    return chunk;
}

void WorldExtractLoopCoordsTopBottomParts(VECTOR* position, SVECTOR* inChunk, s16* chunkX, s16* chunkZ) {
    if (chunkX != NULL) {
        *chunkX = position->vx >> CHUNK_SHIFT;
        if (*chunkX < 0) {
            *chunkX += CHUNK_COLUMNS;
        } else if (*chunkX >= CHUNK_COLUMNS) {
            *chunkX -= CHUNK_COLUMNS;
        }
    }
    if (chunkZ != NULL) {
        *chunkZ = position->vz >> CHUNK_SHIFT;
        if (*chunkZ < 0) {
            *chunkZ += CHUNK_ROWS;
        } else if (*chunkZ >= CHUNK_ROWS) {
            *chunkZ -= CHUNK_ROWS;
        }
    }
    if (inChunk != NULL) {
        inChunk->vx = position->vx & (CHUNK_SIZE - 1);
        inChunk->vy = 0;
        inChunk->vz = position->vz & (CHUNK_SIZE - 1);
    }
}

void WorldLoopCoordsAroundWorld(VECTOR* position) {
    if (position != NULL) {
        if (position->vx > WORLD_WIDTH - 1) {
            position->vx -= WORLD_WIDTH;
        } else if (position->vx < 0) {
            position->vx += WORLD_WIDTH;
        }
        if (position->vz > WORLD_HEIGHT - 1) {
            position->vz -= WORLD_HEIGHT;
        } else if (position->vz < 0) {
            position->vz += WORLD_HEIGHT;
        }
    }
}

// The camera follows the player: at once (mode -1), slowly until it has caught up (1), or as before (0)
void WorldCameraFollow(VECTOR* position, s32 mode) {
    if (WorldGetControlMode() != CONTROL_CAMERA_FIXED) {
        if (mode < 0) {
            g_WorldCameraMoving = 0;
        } else if (g_WorldChunksFilled != 0) {
            g_WorldCameraMoving |= mode;
        }
        if (g_WorldCameraMoving != 0) {
            if (position->vx - g_WorldCameraTarget.vx > WORLD_WIDTH / 2) {
                g_WorldCameraTarget.vx += WORLD_WIDTH;
            } else if (position->vx - g_WorldCameraTarget.vx < -WORLD_WIDTH / 2) {
                g_WorldCameraTarget.vx -= WORLD_WIDTH;
            }
            if (position->vz - g_WorldCameraTarget.vz > WORLD_HEIGHT / 2) {
                g_WorldCameraTarget.vz += WORLD_HEIGHT;
            } else if (position->vz - g_WorldCameraTarget.vz < -WORLD_HEIGHT / 2) {
                g_WorldCameraTarget.vz -= WORLD_HEIGHT;
            }
            g_WorldCameraTarget.vx = ((g_WorldCameraTarget.vx * 3) + position->vx) >> 2;
            g_WorldCameraTarget.vz = ((g_WorldCameraTarget.vz * 3) + position->vz) >> 2;
            WorldLoopCoordsAroundWorld(&g_WorldCameraTarget);
            g_WorldCameraMoving =
                DISTANCE(position->vx, g_WorldCameraTarget.vx) + DISTANCE(position->vz, g_WorldCameraTarget.vz) > 10;
            return;
        }
        g_WorldCameraTarget = *position;
    }
}

void WorldGetCameraTarget(VECTOR* position) {
    if (position != NULL) {
        *position = g_WorldCameraTarget;
    }
}

// Never called
void WorldGetCameraTargetInChunk(SVECTOR* inChunk) {
    if (inChunk != NULL) {
        WorldExtractLoopCoordsTopBottomParts(&g_WorldCameraTarget, inChunk, NULL, NULL);
    }
}

// Never called
void WorldSetCameraTranslation(SVECTOR* position) {
    if (WorldGetControlMode() != CONTROL_CAMERA_FIXED) {
        WorldSetTranslationVectorInViewSpace(position);
    }
}
