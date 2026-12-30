//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_chunk.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_script.h"
#include "world_state.h"
#include "world_terrain.h"
#include "world_track.h"

#define TRACK_SIZE 40
#define CRATER_X 0x3A681
#define CRATER_Z 0x2195F
#define WALK_SPEED 120
#define CHUNK_LOW 10 // vertices on the border of a chunk
#define CHUNK_HIGH 0x1FF7
#define CAN_CROSS(triangle)                                                                                            \
    (!((triangle)->flags & TRIANGLE_ON_TRACK) && SCRIPT((triangle)->ground) != SCRIPT_BLOCKED &&                       \
     IS_ONE_OF((triangle)->ground, TERRAINS_CHOCOBO))

enum { EDGE_01 = 1, EDGE_12 = 2, EDGE_20 = 4, EDGE_ALL = 7 };
enum { TRACK_OFF, TRACK_SEARCHING, TRACK_READY, TRACK_FAILED };
enum { BORDER_BLOCKED = -1, BORDER_NONE, BORDER_LEFT, BORDER_TOP, BORDER_RIGHT, BORDER_BOTTOM };
enum { MOVE_NEXT = 1, MOVE_FORWARD = 2, MOVE_PLACE = 4, MOVE_WALK = 8 };
enum { TRACK_EXTENDED, TRACK_BLOCKED, TRACK_NEXT_CHUNK, TRACK_COMPLETE, TRACK_IMPOSSIBLE };

s32 WorldTrackGetBestEdge(WorldTrackPoint* point);

// Distance between a position and the middle of an edge, along one axis
#define EDGE_DISTANCE(a, b, axis, chunkAxis)                                                                           \
    DISTANCE(position.axis - ((vertices[a].axis + vertices[b].axis) >> 1),                                             \
             g_WorldTrackCurrent->chunk->chunkAxis << CHUNK_SHIFT)

void WorldTrackInit(void) {
    g_WorldTrackEnd = 0;
    g_WorldTrackCurrent = 0;
    g_WorldTrackBorder = BORDER_NONE;
    g_WorldTrackChunksEnd = 0;
    g_WorldTrackLastTriangle = 0;
    g_WorldTrackEvent = TRACK_EVENT_NONE;
    g_WorldTrackState = TRACK_OFF;
    g_WorldTrackPositions[0] = g_WorldTrackPositions[1] = g_WorldTrackPositions[2] = NULL;
    g_WorldTrackRequested = 0;
}

void RegisterChunk(WorldChunk* chunk) {
    WorldChunk** slot;
    WorldTriangle* triangle;

    if (chunk == NULL) {
        return;
    }
    slot = g_WorldTrackChunks;
    while (slot < g_WorldTrackChunksEnd) {
        if (*slot == chunk) {
            break;
        }
        slot++;
    }
    if (slot < g_WorldTrackChunksEnd) {
        return;
    }
    if (g_WorldTrackChunksEnd >= &g_WorldTrackChunks[LEN(g_WorldTrackChunks)]) {
        WorldDebugError(71);
    }
    slot = g_WorldTrackChunksEnd;
    g_WorldTrackChunksEnd = slot + 1;
    *slot = chunk;
    for (triangle = chunk->triangles; triangle < &chunk->triangles[chunk->numTriangles]; triangle++) {
        triangle->flags &= ~TRIANGLE_ON_TRACK;
    }
}

// Continues the track through the edge between two vertices
s32 WorldTrackCrossEdge(u8 a, u8 b) {
    WorldTriangle* triangle;
    SVECTOR* vertices;
    s16 fromX;
    s16 fromZ;
    s16 toX;
    s16 toZ;
    s32 result;
    WorldTrackPoint* point;
    u8 edge;

    edge = 0;
    for (triangle = g_WorldTrackCurrent->chunk->triangles;
         triangle < &g_WorldTrackCurrent->chunk->triangles[g_WorldTrackCurrent->chunk->numTriangles] && !edge;
         triangle++) {
        if (triangle != g_WorldTrackCurrent->triangle) {
            if ((a == triangle->vertices[0] && b == triangle->vertices[1]) ||
                (a == triangle->vertices[1] && b == triangle->vertices[0])) {
                edge = EDGE_01;
            } else if ((a == triangle->vertices[1] && b == triangle->vertices[2]) ||
                       (a == triangle->vertices[2] && b == triangle->vertices[1])) {
                edge = EDGE_12;
            } else if ((a == triangle->vertices[2] && b == triangle->vertices[0]) ||
                       (a == triangle->vertices[0] && b == triangle->vertices[2])) {
                edge = EDGE_20;
            }
        }
    }
    triangle--;
    if (edge) {
        if (CAN_CROSS(triangle)) {
            triangle->flags |= TRIANGLE_ON_TRACK;
            point = g_WorldTrackCurrent++;
            result = TRACK_EXTENDED;
            if (g_WorldTrackCurrent < &g_WorldTrack[TRACK_SIZE]) {
                point[1].triangle = triangle;
                point[1].tried = edge;
                point[1].chunk = point->chunk;
            } else {
                result = TRACK_COMPLETE;
            }
        } else {
            result = TRACK_BLOCKED;
        }
    } else if (g_WorldTrackCurrent < &g_WorldTrack[TRACK_SIZE - 1]) {
        vertices = g_WorldTrackCurrent->chunk->vertices;
        fromX = vertices[a].vx;
        fromZ = vertices[a].vz;
        toX = vertices[b].vx;
        toZ = vertices[b].vz;
        g_WorldTrackNextX = g_WorldTrackCurrent->chunk->x;
        g_WorldTrackNextZ = g_WorldTrackCurrent->chunk->z;
        g_WorldTrackNextPosition.vy = 0;
        result = TRACK_NEXT_CHUNK;
        if (fromX < CHUNK_LOW && toX < CHUNK_LOW) {
            if (--g_WorldTrackNextX < 0) {
                g_WorldTrackNextX = CHUNK_COLUMNS - 1;
            }
            g_WorldTrackNextPosition.vx = CHUNK_HIGH - 1;
            g_WorldTrackNextPosition.vz = (fromZ + toZ) >> 1;
            g_WorldTrackBorder = BORDER_LEFT;
        } else if (fromZ < CHUNK_LOW && toZ < CHUNK_LOW) {
            if (--g_WorldTrackNextZ < 0) {
                g_WorldTrackNextZ = CHUNK_ROWS - 1;
            }
            g_WorldTrackNextPosition.vx = (fromX + toX) >> 1;
            g_WorldTrackNextPosition.vz = CHUNK_HIGH - 1;
            g_WorldTrackBorder = BORDER_TOP;
        } else if (fromX >= CHUNK_HIGH && toX >= CHUNK_HIGH) {
            if (++g_WorldTrackNextX >= CHUNK_COLUMNS) {
                g_WorldTrackNextX = 0;
            }
            g_WorldTrackNextPosition.vx = CHUNK_LOW;
            g_WorldTrackNextPosition.vz = (fromZ + toZ) >> 1;
            g_WorldTrackBorder = BORDER_RIGHT;
        } else if (fromZ >= CHUNK_HIGH && toZ >= CHUNK_HIGH) {
            if (++g_WorldTrackNextZ >= CHUNK_ROWS) {
                g_WorldTrackNextZ = 0;
            }
            g_WorldTrackNextPosition.vx = (fromX + toX) >> 1;
            g_WorldTrackNextPosition.vz = CHUNK_LOW;
            g_WorldTrackBorder = BORDER_BOTTOM;
        } else {
            result = TRACK_BLOCKED;
        }
    } else {
        result = TRACK_COMPLETE;
    }
    return result;
}

// Picks one of two edges with a common vertex: the nearer one to the crater, else the one farther from the player.
// 1: the first edge
s32 WorldTrackPrefersFirstEdge(u8 a, u8 b, u8 c) {
    VECTOR position;
    SVECTOR* vertices;

    vertices = g_WorldTrackCurrent->chunk->vertices;
    if (g_WorldTrackAroundCrater) {
        position.vx = CRATER_X;
        position.vz = CRATER_Z;
        return EDGE_DISTANCE(a, b, vx, x) + EDGE_DISTANCE(a, b, vz, z) <
               EDGE_DISTANCE(b, c, vx, x) + EDGE_DISTANCE(b, c, vz, z);
    }
    WorldGetPosFromPcEntity(&position);
    return EDGE_DISTANCE(a, b, vx, x) + EDGE_DISTANCE(a, b, vz, z) >
           EDGE_DISTANCE(b, c, vx, x) + EDGE_DISTANCE(b, c, vz, z);
}

// Tries the edges of the last triangle, the best one first, and goes back when there is no way. The track is complete
// when the next chunk or, away from the crater, the last triangle has not been drawn since the last call
void WorldTrackExtend(void) {
    WorldTriangle* triangle;
    s32 edge;
    s32 result;

    result = TRACK_BLOCKED;
    if (g_WorldTrackCurrent && !g_WorldTrackBorder && (!g_WorldTrackLastTriangle || g_WorldTrackAroundCrater)) {
        triangle = g_WorldTrackCurrent->triangle;
        g_WorldTrackLastTriangle = triangle;
        switch (g_WorldTrackCurrent->tried & EDGE_ALL) {
        case 0:
            edge = WorldTrackGetBestEdge(g_WorldTrackCurrent);
            g_WorldTrackCurrent->tried |= edge;
            switch (edge) {
            case EDGE_01:
                result = WorldTrackCrossEdge(triangle->vertices[0], triangle->vertices[1]);
                break;
            case EDGE_12:
                result = WorldTrackCrossEdge(triangle->vertices[1], triangle->vertices[2]);
                break;
            case EDGE_20:
                result = WorldTrackCrossEdge(triangle->vertices[2], triangle->vertices[0]);
                break;
            }
            break;
        case EDGE_12 | EDGE_20:
            g_WorldTrackCurrent->tried = EDGE_ALL;
            result = WorldTrackCrossEdge(triangle->vertices[0], triangle->vertices[1]);
            break;
        case EDGE_01 | EDGE_20:
            g_WorldTrackCurrent->tried = EDGE_ALL;
            result = WorldTrackCrossEdge(triangle->vertices[1], triangle->vertices[2]);
            break;
        case EDGE_01 | EDGE_12:
            g_WorldTrackCurrent->tried = EDGE_ALL;
            result = WorldTrackCrossEdge(triangle->vertices[2], triangle->vertices[0]);
            break;
        case EDGE_20:
            if (WorldTrackPrefersFirstEdge(triangle->vertices[0], triangle->vertices[1], triangle->vertices[2])) {
                g_WorldTrackCurrent->tried = EDGE_01 | EDGE_20;
                result = WorldTrackCrossEdge(triangle->vertices[0], triangle->vertices[1]);
            } else {
                g_WorldTrackCurrent->tried = EDGE_12 | EDGE_20;
                result = WorldTrackCrossEdge(triangle->vertices[1], triangle->vertices[2]);
            }
            break;
        case EDGE_01:
            if (WorldTrackPrefersFirstEdge(triangle->vertices[1], triangle->vertices[2], triangle->vertices[0])) {
                g_WorldTrackCurrent->tried = EDGE_01 | EDGE_12;
                result = WorldTrackCrossEdge(triangle->vertices[1], triangle->vertices[2]);
            } else {
                g_WorldTrackCurrent->tried = EDGE_01 | EDGE_20;
                result = WorldTrackCrossEdge(triangle->vertices[2], triangle->vertices[0]);
            }
            break;
        case EDGE_12:
            if (WorldTrackPrefersFirstEdge(triangle->vertices[2], triangle->vertices[0], triangle->vertices[1])) {
                g_WorldTrackCurrent->tried = EDGE_12 | EDGE_20;
                result = WorldTrackCrossEdge(triangle->vertices[2], triangle->vertices[0]);
            } else {
                g_WorldTrackCurrent->tried = EDGE_01 | EDGE_12;
                result = WorldTrackCrossEdge(triangle->vertices[0], triangle->vertices[1]);
            }
            break;
        case EDGE_ALL:
            if (--g_WorldTrackCurrent < g_WorldTrack) {
                result = TRACK_IMPOSSIBLE;
            }
            break;
        }
    } else if (g_WorldTrackBorder < 0) {
        g_WorldTrackBorder = BORDER_NONE;
        if (--g_WorldTrackCurrent < g_WorldTrack) {
            result = TRACK_IMPOSSIBLE;
        }
    } else {
        g_WorldTrackBorder = BORDER_NONE;
        if (g_WorldTrackCurrent) {
            result = TRACK_COMPLETE;
        }
    }
    if (result == TRACK_COMPLETE || result == TRACK_IMPOSSIBLE) {
        g_WorldTrackEnd = g_WorldTrackCurrent;
        g_WorldTrackCurrent = NULL;
        if (g_WorldTrackEnd >= &g_WorldTrack[TRACK_SIZE]) {
            g_WorldTrackEnd--;
        }
        g_WorldTrackState = result == TRACK_COMPLETE ? TRACK_READY : TRACK_FAILED;
    }
}

#define FIND_EDGE(axis, condition)                                                                                     \
    if (chunk->vertices[triangle->vertices[0]].axis condition &&                                                       \
        chunk->vertices[triangle->vertices[1]].axis condition) {                                                       \
        edge = EDGE_01;                                                                                                \
    } else if (chunk->vertices[triangle->vertices[1]].axis condition &&                                                \
               chunk->vertices[triangle->vertices[2]].axis condition) {                                                \
        edge = EDGE_12;                                                                                                \
    } else if (chunk->vertices[triangle->vertices[2]].axis condition &&                                                \
               chunk->vertices[triangle->vertices[0]].axis condition) {                                                \
        edge = EDGE_20;                                                                                                \
    }

// Continues the track in the next chunk, when that one is ready
void WorldTrackEnterChunk(WorldChunk* chunk) {
    s16 height;
    WorldTriangle* triangle;
    u8 edge;

    if (g_WorldTrackBorder && chunk && g_WorldTrackNextX == chunk->x && g_WorldTrackNextZ == chunk->z) {
        RegisterChunk(chunk);
        if (WorldFindTriangle(chunk, &g_WorldTrackNextPosition, NULL, &height, &triangle, NULL, MODEL_CLOUD) &&
            CAN_CROSS(triangle)) {
            if (++g_WorldTrackCurrent < &g_WorldTrack[TRACK_SIZE]) {
                edge = 0;
                switch (g_WorldTrackBorder) {
                case BORDER_LEFT:
                    FIND_EDGE(vx, >= CHUNK_HIGH);
                    break;
                case BORDER_TOP:
                    FIND_EDGE(vz, >= CHUNK_HIGH);
                    break;
                case BORDER_RIGHT:
                    FIND_EDGE(vx, < CHUNK_LOW);
                    break;
                case BORDER_BOTTOM:
                    FIND_EDGE(vz, < CHUNK_LOW);
                    break;
                }
                if (!edge) {
                    WorldDebugError(72);
                }
                g_WorldTrackCurrent->chunk = chunk;
                g_WorldTrackCurrent->triangle = triangle;
                g_WorldTrackCurrent->tried = edge;
                g_WorldTrackBorder = BORDER_NONE;
            } else {
                WorldDebugError(73);
            }
        } else {
            g_WorldTrackBorder = BORDER_BLOCKED;
        }
    }
}

#define SUM_OF_VERTICES(axis)                                                                                          \
    (vertices[triangle->vertices[0]].axis + vertices[triangle->vertices[1]].axis + vertices[triangle->vertices[2]].axis)
#define GET_ANGLE_TO_EDGE(angle, a, b)                                                                                 \
    edge.vx = (vertices[triangle->vertices[a]].vx + vertices[triangle->vertices[b]].vx) >> 1;                          \
    edge.vz = (vertices[triangle->vertices[a]].vz + vertices[triangle->vertices[b]].vz) >> 1;                          \
    angle = (WorldGetRotBetweenPoints(&center, &edge) - direction) & (FULL_TURN - 1);                                \
    if (angle >= HALF_TURN) {                                                                                          \
        angle = FULL_TURN - angle;                                                                                     \
    }

// Starts a new track at a triangle, unless one is being searched
void WorldTrackFind(WorldChunk* chunk, WorldTriangle* triangle) {
    VECTOR position;

    if (g_WorldTrackState != TRACK_OFF && g_WorldTrackState != TRACK_READY && g_WorldTrackState != TRACK_FAILED) {
        return;
    }
    g_WorldTrackCurrent = g_WorldTrack;
    g_WorldTrack[0].chunk = chunk;
    g_WorldTrack[0].triangle = triangle;
    g_WorldTrack[0].tried = 0;
    g_WorldTrackEnd = NULL;
    g_WorldTrackBorder = BORDER_NONE;
    g_WorldTrackChunksEnd = g_WorldTrackChunks;
    RegisterChunk(chunk);
    if (triangle != NULL) {
        triangle->flags |= TRIANGLE_ON_TRACK;
    }
    g_WorldTrackLastTriangle = NULL;
    g_WorldTrackState = TRACK_SEARCHING;
    WorldGetPosFromPcEntity(&position);
    g_WorldTrackAroundCrater =
        position.vx >= 0x36000 && position.vx < 0x40000 && position.vz >= 0x1C000 && position.vz < 0x26000;
}

void WorldTrackUpdate(void) { WorldTrackExtend(); }

s32 WorldTrackGetBestEdge(WorldTrackPoint* point) {
    VECTOR center;
    VECTOR edge;
    VECTOR position;
    WorldTriangle* triangle;
    SVECTOR* vertices;
    s32 direction;
    s32 best;
    s32 result;
    s32 angle;

    vertices = point->chunk->vertices;
    triangle = point->triangle;
    result = EDGE_01;
    WorldGetRealCamRot();
    center.vx = SUM_OF_VERTICES(vx) / 3;
    center.vz = SUM_OF_VERTICES(vz) / 3;
    if (g_WorldTrackAroundCrater) {
        position.vx = (point->chunk->x << CHUNK_SHIFT) + center.vx;
        position.vz = (point->chunk->z << CHUNK_SHIFT) + center.vz;
        edge.vx = CRATER_X;
        edge.vz = CRATER_Z;
        direction = WorldGetRotBetweenPoints(&position, &edge);
    } else {
        direction = WorldGetRealCamRot();
    }
    GET_ANGLE_TO_EDGE(best, 0, 1);
    GET_ANGLE_TO_EDGE(angle, 1, 2);
    if (angle < best) {
        best = angle;
        result = EDGE_12;
    }
    GET_ANGLE_TO_EDGE(angle, 2, 0);
    if (angle < best) {
        result = EDGE_20;
    }
    return result;
}

void GetTriangleCenter(WorldTrackPoint* point, VECTOR* center) {
    WorldTriangle* triangle;
    SVECTOR* vertices;

    if (center == NULL) {
        return;
    }
    triangle = point->triangle;
    vertices = point->chunk->vertices;
    center->vx = SUM_OF_VERTICES(vx) / 3 + (point->chunk->x << CHUNK_SHIFT);
    center->vy = 0;
    center->vz = SUM_OF_VERTICES(vz) / 3 + (point->chunk->z << CHUNK_SHIFT);
}

void WorldTrackStart(s32 event) {
    VECTOR position;
    s32 model;
    s32 index;

    if (g_WorldTrackState != TRACK_READY) {
        return;
    }
    model = WorldGetModelIdFromActiveEntity();
    index = model == MODEL_FIRST_CHOCOBO ? 1 : (model == MODEL_SECOND_CHOCOBO) * 2;
    switch (event) {
    case TRACK_EVENT_ARRIVES:
        g_WorldTrackPositions[index] = g_WorldTrackEnd;
        g_WorldTrackMoves[index] = MOVE_PLACE | MOVE_NEXT;
        GetTriangleCenter(g_WorldTrackPositions[index], &position);
        WorldSetActiveEntityPos(&position);
        break;
    case TRACK_EVENT_LEAVES:
        g_WorldTrackPositions[index] = &g_WorldTrack[2] < g_WorldTrackEnd ? &g_WorldTrack[2] : g_WorldTrackEnd;
        g_WorldTrackMoves[index] = MOVE_PLACE | MOVE_FORWARD | MOVE_NEXT;
        GetTriangleCenter(g_WorldTrackPositions[index], &position);
        WorldSetActiveEntityPos(&position);
        break;
    case TRACK_EVENT_CHOCOBO:
        g_WorldTrackPositions[index] = g_WorldTrack < g_WorldTrackEnd ? g_WorldTrack : g_WorldTrackEnd;
        WorldSetActiveEntityWithModelId(MODEL_WILD_CHOCOBO);
        GetTriangleCenter(g_WorldTrackPositions[index], &position);
        WorldSetActiveEntityPos(&position);
        g_WorldTrackMoves[index] = MOVE_PLACE | MOVE_FORWARD | MOVE_NEXT;
        break;
    }
    g_WorldTrackEvent = event;
}

// Which actor walks on the track: Cait Sith and two chocobos with the others, or the wild one alone
#define GET_TRACK_MODEL(index)                                                                                         \
    (g_WorldTrackEvent == TRACK_EVENT_CHOCOBO ? MODEL_WILD_CHOCOBO                                                     \
     : (index) == 1                           ? MODEL_FIRST_CHOCOBO                                                    \
     : (index) == 2                           ? MODEL_SECOND_CHOCOBO                                                   \
                                              : MODEL_MEMBERS + CHAR_CAITSITH)

void WorldTrackArrive(s32 index) {
    WorldSetActiveEntityWithModelId(GET_TRACK_MODEL(index));
    switch (g_WorldTrackEvent) {
    case TRACK_EVENT_CHOCOBO:
        WorldActiveActorFree();
        g_WorldTrackEvent = TRACK_EVENT_NONE;
        break;
    case TRACK_EVENT_ARRIVES:
        if (WorldActorHasRider()) {
            WorldSetActiveEntityAsPcEntity();
            WorldPlayerStartLeaving();
        } else {
            WorldActorStartScript(WorldGetModelIdFromActiveEntity(), FUNCTION_LEFT);
        }
        break;
    case TRACK_EVENT_LEAVES:
        WorldActorRemoveRider();
        WorldActiveActorFree();
        break;
    }
}

// Moves the actors on the track from triangle to triangle
void WorldTrackMoveActors(void) {
    SVECTOR step;
    VECTOR position;
    VECTOR next;
    s32 i;
    s32 distance;

    for (i = 0; i < 3; i++) {
        if (!g_WorldTrackMoves[i]) {
            continue;
        }
        WorldSetActiveEntityWithModelId(GET_TRACK_MODEL(i));
        WorldGetPosFromActiveEntity(&position);
        if (g_WorldTrackMoves[i] & MOVE_PLACE) {
            if (position.vx == 0 && position.vz == 0) {
                GetTriangleCenter(g_WorldTrackPositions[i], &position);
                WorldSetActiveEntityPos(&position);
            } else {
                g_WorldTrackMoves[i] += MOVE_WALK - MOVE_PLACE;
            }
        } else if (g_WorldTrackMoves[i] & MOVE_WALK) {
            if (g_WorldTrackMoves[i] & MOVE_NEXT) {
                g_WorldTrackMoves[i] &= ~MOVE_NEXT;
                g_WorldTrackPositions[i] += (g_WorldTrackMoves[i] & MOVE_FORWARD) - 1;
                GetTriangleCenter(g_WorldTrackPositions[i], &g_WorldTrackTargets[i]);
                if (g_WorldTrackPositions[i] > g_WorldTrack && g_WorldTrackPositions[i] < g_WorldTrackEnd) {
                    GetTriangleCenter(g_WorldTrackPositions[i] + (g_WorldTrackMoves[i] & MOVE_FORWARD) - 1, &next);
                    g_WorldTrackTargets[i].vx = (next.vx + g_WorldTrackTargets[i].vx) >> 1;
                    g_WorldTrackTargets[i].vz = (next.vz + g_WorldTrackTargets[i].vz) >> 1;
                }
                g_WorldTrackDirections[i] = WorldGetRotBetweenPoints(&position, &g_WorldTrackTargets[i]);
                g_WorldTrackDistances[i] = 0x7FFF;
            }
            step.vx = step.vy = 0;
            step.vz = WALK_SPEED;
            WorldSetActiveEntityDirectionAndRot(g_WorldTrackDirections[i]);
            WorldRotateVectorByYAngle(&step, g_WorldTrackDirections[i]);
            WorldMoveActiveEntity(step.vx, step.vz);
            distance =
                DISTANCE(position.vx, g_WorldTrackTargets[i].vx) + DISTANCE(position.vz, g_WorldTrackTargets[i].vz);
            if (g_WorldTrackDistances[i] < distance) {
                g_WorldTrackMoves[i] =
                    g_WorldTrackMoves[i] & MOVE_FORWARD
                        ? (g_WorldTrackPositions[i] < g_WorldTrackEnd ? g_WorldTrackMoves[i] | MOVE_NEXT : 0)
                    : (g_WorldTrackPositions[i] > &g_WorldTrack[i] + (i > 0)) ? g_WorldTrackMoves[i] | MOVE_NEXT
                                                                              : 0;
            }
            g_WorldTrackDistances[i] = distance;
            if (g_WorldTrackAroundCrater && DISTANCE(position.vx, CRATER_X) + DISTANCE(position.vz, CRATER_Z) < 2000) {
                g_WorldTrackMoves[i] = 0;
            }
            if (!g_WorldTrackMoves[i]) {
                WorldTrackArrive(i);
                if (g_WorldTrackEvent == TRACK_EVENT_LEAVES &&
                    (i == 2 || (i == 1 && !WorldSetActiveEntityWithModelId(MODEL_SECOND_CHOCOBO)))) {
                    WorldSetControlMode(CONTROL_PLAYER);
                    WorldSetInputOn(1, INPUT_OFF_TRACK);
                }
            }
        }
    }
}

void WorldTrackRun(void) {
    WorldTrackUpdate();
    if (g_WorldTrackRequested) {
        if (g_WorldTrackState == TRACK_FAILED) {
            g_WorldTrackRequested = 0;
            g_WorldTrackState = TRACK_OFF;
            WorldSetInputOn(1, INPUT_OFF_TRACK);
        } else if (g_WorldTrackState == TRACK_READY) {
            WorldSetControlMode(CONTROL_CAMERA_MOVES);
            WorldSetCameraTransitionDistance(6000);
            WorldSetCameraTransitionPitch(1500);
            WorldStartEvent(EVENT_TRACK_READY);
            g_WorldTrackRequested = 0;
        }
    }
    if (g_WorldTrackEvent == TRACK_EVENT_CHOCOBO &&
        (g_WorldTrackState == TRACK_READY || g_WorldTrackState == TRACK_FAILED) && !g_WorldTrackMoves[0] &&
        !g_WorldTrackMoves[1]) {
        WorldTrackStart(TRACK_EVENT_CHOCOBO);
    }
    WorldTrackMoveActors();
}

void WorldTrackSetEvent(s32 event) { g_WorldTrackEvent = event; }

// 1: ready, -1: there is no way, 0: still searching or not started
s32 WorldTrackGetState(void) { return g_WorldTrackState != TRACK_READY ? -(g_WorldTrackState == TRACK_FAILED) : 1; }

s32 WorldTrackIsMoving(void) { return g_WorldTrackMoves[0] || g_WorldTrackMoves[1] || g_WorldTrackMoves[2]; }

// Never called, so nothing sets g_WorldTrackRequested and that part of WorldTrackRun does not run
void WorldTrackRequest(void) {
    g_WorldTrackRequested = 1;
    if (g_WorldTrackState != TRACK_SEARCHING) {
        g_WorldTrackState = TRACK_OFF;
    }
}
