//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_chunk.h"
#include "world_math.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_state.h"
#include "world_terrain.h"

#define TERRAINS_BRIDGE 0x20006000
#define TERRAINS_ON_FOOT 0x721B6F83
#define TERRAINS_LANDING 0x021B6F83
#define TERRAINS_SHALLOW 0x70
#define TERRAINS_BEACH 0x20800
#define TERRAINS_BUGGY 0x331B6F13
#define TERRAINS_SUBMARINE 0x4048008
#define TERRAINS_CARGO_SHIP 0x4040008

// Can a model stand on this kind of ground?
s32 WorldIsTerrainPassableByModel(s32 ground, u8 model) {
    s32 isFree;
    s32 isOnBridge;

    isFree = SCRIPT(ground) != SCRIPT_BLOCKED;
    isOnBridge = 0;
    if ((WorldGetPcEntityTerrainId() == TERRAIN_BRIDGE || WorldGetPcEntityTerrainId() == TERRAIN_ROPE_BRIDGE) &&
        WorldGetModelIdFromPcEntity() == model) {
        isOnBridge = 1;
    }
    switch (model) {
    case MODEL_CLOUD:
    case MODEL_TIFA:
    case MODEL_CID:
        return IS_ONE_OF(ground, isOnBridge ? TERRAINS_BRIDGE : TERRAINS_ON_FOOT);
    case MODEL_WILD_CHOCOBO:
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, isOnBridge ? TERRAINS_BRIDGE : TERRAINS_CHOCOBO) && isFree;
        }
        return IS_ONE_OF(ground, isOnBridge ? TERRAINS_BRIDGE : TERRAINS_CHOCOBO);
    case MODEL_CHOCOBO:
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, isOnBridge ? TERRAINS_BRIDGE : TERRAINS_CHOCOBO) && isFree;
        }
        return IS_ONE_OF(ground, !isOnBridge ? g_WorldChocoboTerrains[WorldGetChocoboKind()] : TERRAINS_BRIDGE);
    case MODEL_HIGHWIND:
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, TERRAINS_LANDING) && isFree;
        }
        if (g_WorldBoarding < 0) {
            return TERRAIN(ground) == TERRAIN_GRASS;
        }
        return 1;
    case MODEL_TINY_BRONCO:
        if (WorldPlayerIsFlying()) {
            if (WorldGetEnterState() == ENTER_LEAVES) {
                return IS_ONE_OF(ground, TERRAINS_SHALLOW);
            }
            if (g_WorldBoarding < 0) {
                return IS_ONE_OF(ground, TERRAINS_SHALLOW);
            }
            return 1;
        }
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, TERRAINS_BEACH);
        }
        return IS_ONE_OF(ground, TERRAINS_SHALLOW);
    case MODEL_BUGGY:
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, TERRAINS_LANDING) && isFree;
        }
        return IS_ONE_OF(ground, TERRAINS_BUGGY);
    case MODEL_SUBMARINE:
        if (WorldGetEnterState() == ENTER_LEAVES) {
            return IS_ONE_OF(ground, TERRAINS_LANDING) && isFree;
        }
        return IS_ONE_OF(ground, TERRAINS_SUBMARINE);
    case MODEL_CARGO_SHIP:
        return IS_ONE_OF(ground, TERRAINS_CARGO_SHIP);
    case MODEL_ZOLOM:
        return TERRAIN(ground) == TERRAIN_MARSH;
    }
    return 1;
}

#define POSITION ((SVECTOR*)PSX_SCRATCHPAD(0x3F8))
#define GROUND(triangle) ((triangle)->ground | ((triangle)->flags << 8))

// Finds the triangle under a model, first among the last ones it stood on. Of a few it takes the nearest
// in height, for what flies and under water the lowest. If one of the last ones is there, but the model
// may not stand on it, the chunk is not searched. Without any triangle height and ground get undefined values
s32 WorldFindTriangle(WorldChunk* chunk, SVECTOR* position, WorldStoredTriangle* last, s16* height,
                      WorldTriangle** outTriangle, s16* outGround, u8 model) {
    s32 triangleHeight;
    SVECTOR* v;
    WorldStoredTriangle* stored;
    WorldTriangle* triangle;
    WorldTriangle* found;
    s32 result;
    s32 nearest;
    s32 foundHeight;
    s32 distance;
    s32 previousHeight;
    s32 ground;
    s32 foundGround;

    v = POSITION;
    result = 0;
    *v = *position;
    nearest = 0x7FFFFFFF;
    previousHeight = *height;
    found = NULL;
    if (last) {
        for (stored = last; stored < &last[NUM_STORED_TRIANGLES] && result <= 0; stored++) {
            if (stored->tri && CHUNK_POSITION(stored) == CHUNK_POSITION(chunk) &&
                WorldTriangleContains(stored->tri, v, &triangleHeight)) {
                result = -1;
                foundHeight = triangleHeight;
                foundGround = GROUND(stored->tri);
                if (WorldIsTerrainPassableByModel(foundGround, model)) {
                    found = stored->tri;
                    result = 1;
                }
            }
        }
    }
    if (result == 0) {
        for (triangle = chunk->triangles; triangle < &chunk->triangles[chunk->numTriangles]; triangle++) {
            if (WorldTriangleContains(triangle, v, &triangleHeight)) {
                ground = GROUND(triangle);
                if (model != MODEL_HIGHWIND && model != MODEL_TINY_BRONCO && g_WorldMapId != WORLD_MAP_UNDERWATER) {
                    distance = DISTANCE(triangleHeight, previousHeight);
                } else {
                    distance = triangleHeight;
                }
                if (distance < nearest) {
                    result++;
                    found = triangle;
                    foundGround = ground;
                    nearest = distance;
                    foundHeight = triangleHeight;
                }
            }
        }
        if (result) {
            if (last && found) {
                for (stored = &last[NUM_STORED_TRIANGLES - 2]; stored >= last; stored--) {
                    stored[1] = stored[0];
                }
                last->tri = found;
                last->x = chunk->x;
                last->z = chunk->z;
            }
            if (!WorldIsTerrainPassableByModel(foundGround, model)) {
                found = NULL;
                result = 0;
            }
        }
    }
    if (outGround) {
        *outGround = foundGround;
    }
    if (height) {
        *height = foundHeight;
    }
    if (outTriangle) {
        *outTriangle = found;
    }
    return result > 0;
}

s32 WorldGetCameraView(void) { return g_WorldCameraView; }

s32 WorldGetRealCamRot(void) { return g_WorldCameraAngle & (FULL_TURN - 1); }

void WorldSetDesiredCamRot(s32 angle) { g_WorldCameraTargetAngle = angle & (FULL_TURN - 1); }

void WorldSetCamRot(s32 angle) { g_WorldCameraAngle = g_WorldCameraTargetAngle = angle & (FULL_TURN - 1); }

void WorldSetControlMode(s32 mode) {
    g_WorldControlMode = mode;
    if (mode == CONTROL_CAMERA_MOVES) {
        g_WorldCameraTransitionDistance = g_WorldCameraDistances[g_WorldCameraView];
        g_WorldCameraTransitionPitch = g_WorldCameraPitches[g_WorldCameraView];
    }
}

s32 WorldGetControlMode(void) { return g_WorldControlMode; }

s32 WorldGetCameraRoll(void) { return g_WorldCameraRoll; }

void WorldSetCameraRoll(s32 roll) { g_WorldCameraRoll = roll; }

s32 WorldGetMapId(void) { return g_WorldMapId; }

// Makes the matrices of the view, which looks from the angle at the target of the camera, g_WorldCameraDistance away.
// The higher the target, the steeper the view
void WorldCalcViewMatrix(s16 angle) {
    SVECTOR rotation;
    VECTOR offset;
    VECTOR out;
    MATRIX view;
    MATRIX roll;
    s32 value;

    rotation.vx = WorldUpdateCameraTransition();
    rotation.vz = 0;
    rotation.vy = 0;
    RotMatrix(&rotation, &view);
    offset.vz = 0;
    offset.vy = 0;
    offset.vx = 0;
    TransMatrix(&view, &offset);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    rotation.vy = 0;
    rotation.vx = 0;
    rotation.vz = g_WorldCameraDistance;
    RotTrans(&rotation, &out, &value);
    offset.vx = 0;
    offset.vy = 0;
    value = out.vy * 16 - g_WorldCameraTargetHeight;
    offset.vz = g_WorldCameraDistance;
    TransMatrix(&g_WorldViewOffset, &offset);
    value = value * 256 / (out.vz * 16);
    if (value < 0) {
        value = 0;
    } else if (value >= NUM_ARC_TANGENTS) {
        value = NUM_ARC_TANGENTS - 1;
    }
    g_WorldViewPitch = rotation.vx = g_WorldArcTangents[value] + HALF_TURN;
    rotation.vy = angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &view);
    rotation.vy = 0;
    rotation.vx = 0;
    rotation.vz = g_WorldCameraRoll;
    RotMatrix(&rotation, &roll);
    MulMatrix0(&roll, &view, &g_WorldViewRotation);
}

// Moves the origin to a point given relative to the target of the camera. The height of the point is not used
void WorldSetTranslationVectorInViewSpace(SVECTOR* point) {
    MATRIX matrix;
    SVECTOR ground;
    VECTOR out;
    s32 flag;

    ground = *point;
    ground.vy = -g_WorldCameraTargetHeight;
    SetRotMatrix(&g_WorldViewRotation);
    SetTransMatrix(&g_WorldViewOffset);
    RotTrans(&ground, &out, &flag);
    TransMatrix(&matrix, &out);
    SetTransMatrix(&matrix);
}

void WorldApplyViewMatrix(void) {
    SetRotMatrix(&g_WorldViewRotation);
    SetTransMatrix(&g_WorldViewOffset);
}

s16 WorldGetViewPitch(void) { return g_WorldViewPitch; }

void WorldSetCamView(s32 view) {
    s32 previous;

    previous = g_WorldCameraView;
    g_WorldCameraView = view;
    g_WorldCameraPreviousView = previous;
    if ((u32)view < VIEW_BEHIND && g_WorldMapId != WORLD_MAP_SNOW) {
        g_WorldCameraTargetAngle = 0;
    }
    g_WorldScreenTargetShift = g_WorldCameraView == VIEW_HIGH ? 120 : 160;
    g_WorldCameraRotation = g_WorldCameraView != VIEW_AIRSHIP ? 120 : 0;
}
