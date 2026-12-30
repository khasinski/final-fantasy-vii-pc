//! PSYQ=3.3 CC1=2.6.3
// In the snow storm gusts turn the camera, and the player leaves flags. The rope bridges swing.
#include "world_actor.h"
#include "world_light.h"
#include "world_math.h"
#include "world_movement.h"
#include "world_sound.h"
#include "world_stream.h"
#include "world_terrain.h"
#include <inline_o.h>

#define BRIDGE_HEIGHT 20000 // of the point the bridge hangs from
#define BRIDGE_REACH 3500   // from the middle, along both axes; the player does not swing farther away

#define SOUND_BRIDGE SFX_0CB
#define CHUNK_VERTICES ((SVECTOR*)PSX_SCRATCHPAD(0x000)) // of the chunk that is being drawn

void WorldSnowReset(s16 flag) {
    g_WorldSnowFlag = flag;
    g_WorldSnowDirection = 0;
    g_WorldSnowPeriod = 0;
    g_WorldSnowGustTime = 0;
    g_WorldSnowTimer = 0;
    g_WorldSnowTurn = 0;
}

s32 WorldSnowUpdate(s32 isMoving, s32 leavesFlags) {
    VECTOR position;
    SVECTOR step;
    s32 camera;
    s16 angle;
    s32 elapsed;

    camera = WorldGetRealCamRot();
    angle = camera;
    if (g_WorldSnowTimer == g_WorldSnowGustTime) {
        g_WorldSnowDirection = WorldGetActiveEntityTotalRot() + camera;
        WorldFadeStartSnow(FADE_SNOW1);
        WorldFadeStartSnow(FADE_SNOW2);
    } else if (g_WorldSnowTimer < g_WorldSnowGustTime) {
        WorldSetActiveEntityDirection(g_WorldSnowDirection - camera);
    }
    elapsed = 0;
    if (isMoving || g_WorldSnowTimer < g_WorldSnowGustTime) {
        elapsed = 1;
    }
    g_WorldSnowTimer -= elapsed;
    if (g_WorldSnowTimer <= 0) {
        g_WorldSnowTimer = g_WorldSnowPeriod = WorldRandom() + 128;
        g_WorldSnowGustTime = (WorldRandom() >> 3) + 64;
        g_WorldSnowTurn = ((WorldRandom() & 2) - 1) * 16;
    }
    if (g_WorldSnowTimer >= g_WorldSnowGustTime) {
        if (leavesFlags) {
            if (WorldSetActiveEntityWithModelId(g_WorldSnowFlag + MODEL_FLAG) == 0) {
                WorldInsertInEntityStructList();
                WorldInitActiveEntityStruct(g_WorldSnowFlag + MODEL_FLAG);
            }
            angle = -angle;
            step.vy = 0;
            step.vx = 0;
            step.vz = 300;
            g_WorldSnowFlag = (g_WorldSnowFlag + 1) % NUM_SNOW_FLAGS;
            WorldRotateVectorByYAngle(&step, angle);
            WorldGetPosFromPcEntity(&position);
            position.vx = step.vx + position.vx;
            position.vz = step.vz + position.vz;
            WorldSetActiveEntityPos(&position);
            WorldActorSetAngle(angle);
            WorldSetPcEntityAsActiveEntity();
        }
        if (g_WorldSnowTimer >= g_WorldSnowGustTime) {
            return 0;
        }
    }
    return g_WorldSnowTurn;
}

s16 WorldSnowGetNextFlag(void) { return g_WorldSnowFlag; }

void WorldBridgesRestore(u32 saved) {
    g_WorldBridges[0].swing = saved & 0xFF;
    g_WorldBridges[1].swing = (saved >> 8) & 0xFF;
    g_WorldBridges[2].swing = (saved >> 16) & 0xFF;
    g_WorldBridgeTime = saved >> 24;
    g_WorldBridgePushX = g_WorldBridgePushZ = 0;
}

s32 WorldBridgesSave(void) {
    return g_WorldBridges[0].swing | g_WorldBridges[1].swing << 8 | g_WorldBridges[2].swing << 16 |
           g_WorldBridgeTime << 24;
}

WorldBridge* WorldBridgeFind(s16 chunkX, s16 chunkZ) {
    return chunkX == 5 && chunkZ == 18   ? &g_WorldBridges[0]
           : chunkX == 4 && chunkZ == 17 ? &g_WorldBridges[1]
           : chunkX == 4 && chunkZ == 14 ? &g_WorldBridges[2]
                                         : NULL;
}

// Swings the vertices of a rope bridge and the player who walks on it
void WorldBridgeSwing(s16 chunkX, s16 chunkZ) {
    SVECTOR rotation;
    SVECTOR v;
    VECTOR out;
    VECTOR player;
    MATRIX m;
    WorldBridge* bridge;
    s8* vertex;
    s32 time;
    s32 index;
    s32 swing;

    bridge = WorldBridgeFind(chunkX, chunkZ);
    if (bridge && bridge->swing) {
        time = (g_WorldBridgeTime++ << 6) & (FULL_TURN - 1);
        rotation.vx = 0;
        rotation.vy = bridge->angle;
        rotation.vz = (bridge->swing * rsin(time)) >> 17;
        RotMatrix(&rotation, &m);
        SetRotMatrix(&m);
        out.vx = out.vz = 0;
        out.vy = BRIDGE_HEIGHT;
        TransMatrix(&m, &out);
        SetTransMatrix(&m);
        for (vertex = bridge->vertices; vertex < &bridge->vertices[NUM_BRIDGE_VERTICES]; vertex++) {
            index = *vertex;
            if (index < 0) {
                break;
            }
            v.vx = 0;
            v.vy = CHUNK_VERTICES[index].vy - BRIDGE_HEIGHT;
            v.vz = 0;
            gte_ldv0(&v);
            gte_rt();
            gte_stlvnl(&out);
            CHUNK_VERTICES[index].vx += out.vx;
            CHUNK_VERTICES[index].vy = out.vy;
            CHUNK_VERTICES[index].vz += out.vz;
        }
        WorldGetPosFromPcEntity(&out);
        WorldExtractLoopCoordsTopBottomParts(&out, &v, NULL, NULL);
        if (WorldBridgeIsBlocked()) {
            SVECTOR push = {0, 0, 40, 0};

            WorldRotateVectorByYAngle(&push, WorldGetRotFromVector(bridge->x - v.vx, bridge->z - v.vz));
            g_WorldBridgePushX = push.vx;
            g_WorldBridgePushZ = push.vz;
        } else {
            swing =
                BRIDGE_REACH - DISTANCE(v.vx, bridge->x) - DISTANCE(v.vz, bridge->z) < 0
                    ? 0
                    : (bridge->swing * (BRIDGE_REACH - DISTANCE(v.vx, bridge->x) - DISTANCE(v.vz, bridge->z))) >> 12;
            rotation.vx = 0;
            rotation.vy = bridge->angle;
            rotation.vz = (swing * rcos(time)) >> 16;
            RotMatrix(&rotation, &m);
            SetRotMatrix(&m);
            v.vx = 0;
            v.vy = out.vy - BRIDGE_HEIGHT;
            v.vz = 0;
            gte_ldv0(&v);
            gte_rt();
            gte_stlvnl(&player);
            g_WorldBridgePushX = player.vx >> 4;
            g_WorldBridgePushZ = player.vz >> 4;
        }
    } else {
        g_WorldBridgePushX = g_WorldBridgePushZ = 0;
    }
}

void WorldBridgePush(s32* x, s32* z) {
    if (x != NULL) {
        *x += g_WorldBridgePushX;
    }
    if (z != NULL) {
        *z += g_WorldBridgePushZ;
    }
}

void WorldBridgesUpdate(void) {
    VECTOR position;
    s16 chunkX;
    s16 chunkZ;
    WorldBridge* bridge;

    if (WorldGetPcEntityTerrainId() == TERRAIN_ROPE_BRIDGE && (InputReadPads() & PAD_ARROWS)) {
        WorldGetPosFromPcEntity(&position);
        WorldExtractLoopCoordsTopBottomParts(&position, NULL, &chunkX, &chunkZ);
        bridge = WorldBridgeFind(chunkX, chunkZ);
        if (bridge != NULL && bridge->swing < 100) {
            bridge->swing += 10;
        }
        ToggleAmbientSound(SOUND_BRIDGE);
    }
    for (bridge = g_WorldBridges; bridge < &g_WorldBridges[NUM_BRIDGES]; bridge++) {
        if ((bridge->swing -= bridge->swing > 0) == 1) {
            ToggleAmbientSound(-SOUND_BRIDGE);
        }
    }
}
