//! PSYQ=3.3 COMM=true

#include "highway_private.h"

HighwayRider g_HighwayRiders[NUM_HIGHWAY_RIDERS];
u8 g_HighwayArcadeMode;
s32 g_HighwayEffectModels[NUM_HIGHWAY_EFFECTS];
s32 g_HighwayRidersTrackPos;
u8 g_HighwayEnemyCount;
u8 g_HighwayEnemySpawnDelay;
HighwayBuffer* g_HighwayRidersBuffer;

// Start values of the timers for animations that run once. These have 30, 20, 30 and 60 frames.
#define PLAYER_ATTACK_FRAMES 29
#define TRUCK_HIT_FRAMES 18
#define ENEMY_HIT_FRAMES 28
#define ENEMY_CRASH_FRAMES 59

// Angles of movement. 0 is to the right.
#define DIRECTION_AHEAD 0x400
#define DIRECTION_BACK 0xC00

// Rider positions are in 1/256 units. Road widths are whole units.
#define ROAD_EDGE_MARGIN 96
#define BOSS_EXTRA_MARGIN (120 << 8)
#define ENEMY_SPAWN_DELAY 120
#define ENEMY_SPAWN_ODDS 60

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline void HighwayRiderReset(s32 index);
inline s32 HighwayRiderAngle(HighwayRider* a, HighwayRider* b);
inline s32 HighwayRiderDistance(HighwayRider* a, HighwayRider* b);

void HighwayRidersInit(void) {
    g_HighwayEnemySpawnDelay = ENEMY_SPAWN_DELAY;
    g_HighwayEffectModels[HIGHWAY_EFFECT_PLAYER] = HIGHWAY_MODEL_PLAYER_EFFECT;
    g_HighwayEffectModels[HIGHWAY_EFFECT_PLAYER_FLICKER] = HIGHWAY_MODEL_PLAYER_FLICKER;
    g_HighwayEffectModels[HIGHWAY_EFFECT_ENEMY] = HIGHWAY_MODEL_ENEMY_EFFECT;
    g_HighwayEnemyCount = 0;
    g_HighwayEffectModels[HIGHWAY_EFFECT_BOSS] = HIGHWAY_MODEL_BOSS_EFFECT;
    HighwayRiderReset(HIGHWAY_PLAYER);
    HighwayRiderReset(HIGHWAY_TRUCK);
    HighwayRiderReset(HIGHWAY_ENEMY0);
    HighwayRiderReset(HIGHWAY_ENEMY1);
    HighwayRiderReset(HIGHWAY_ENEMY2);
    HighwayRiderReset(HIGHWAY_BOSS);
    HighwayRidersSetup();
}

void HighwayRidersUpdate(s32 trackPos, HighwayBuffer* db) {
    g_HighwayRidersBuffer = db;
    g_HighwayRidersTrackPos = trackPos;
    HighwayEnemiesSpawn();
    HighwayRidersMove();
    HighwayRidersAction();
    HighwayRidersClamp();
    HighwayRidersDraw();
    HighwayRidersDrawEffects();
    HighwayKawaiModelsUpdate();
    HighwayRidersCollide();
}

// Clear a rider that is not on the road.
inline void HighwayRiderReset(s32 index) {
    HighwayRiderState* state;
    s32 i;

    state = &g_HighwayRiders[index].state;
    g_HighwayRiders[index].unused0[0] = 0;
    g_HighwayRiders[index].unused0[1] = 0;
    g_HighwayRiders[index].unused0[2] = 0;
    g_HighwayRiders[index].rotation.vx = 0;
    g_HighwayRiders[index].rotation.vy = 0;
    g_HighwayRiders[index].rotation.vz = 0;
    for (i = LEN(state->raw) - 1; i >= 0; i--) {
        state->raw[i] = 0;
    }
    state->common.status = HIGHWAY_RIDER_INACTIVE;
}

// The next two functions address the state as words. After stores to the structure GCC loads g_HighwayArcadeMode
// earlier, also with the stores in another order, and HighwayEnemyInit gets other registers. The macro takes the index
// of the word from the structure.
#define RIDER_PARAM(words, field) (words)[offsetof(HighwayRiderState, field) / sizeof(s32)]

void HighwayRidersSetup(void) {
    s32* params;

    HighwayRiderReset(HIGHWAY_PLAYER);
    params = g_HighwayRiders[HIGHWAY_PLAYER].state.raw;
    RIDER_PARAM(params, common.status) = HIGHWAY_RIDER_RIDING;
    RIDER_PARAM(params, common.type) = HIGHWAY_RIDER_PLAYER;
    RIDER_PARAM(params, common.allocatedNodes) = 4;
    RIDER_PARAM(params, common.nodeCount) = 2;
    RIDER_PARAM(params, common.vehicleModel) = HIGHWAY_KAWAI_PLAYER_BIKE;
    RIDER_PARAM(params, common.riderModel) = HIGHWAY_KAWAI_PLAYER;
    RIDER_PARAM(params, common.x) = 0;
    RIDER_PARAM(params, common.z) = 0x3E800;
    RIDER_PARAM(params, common.maxZ) = 0xDAC00;
    RIDER_PARAM(params, common.minZ) = 0x1F400;
    RIDER_PARAM(params, common.nodeOtBias[0]) = 0;
    RIDER_PARAM(params, common.nodeOtBias[1]) = 70;
    RIDER_PARAM(params, common.nodeOtBias[2]) = 70;
    RIDER_PARAM(params, common.nodeOtBias[3]) = 70;
    RIDER_PARAM(params, common.rearZ) = 20;
    RIDER_PARAM(params, common.frontZ) = 100;
    RIDER_PARAM(params, common.rearRadius) = 36;
    RIDER_PARAM(params, common.frontRadius) = 36;
    RIDER_PARAM(params, common.acceleration) = 48;
    RIDER_PARAM(params, player.uprightStep) = 48;
    RIDER_PARAM(params, common.enabled) = 1;
    g_HighwayRiders[HIGHWAY_PLAYER].nodes[0] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, &g_RideRootNode, 0, 0, 0, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_PLAYER].nodes[1] =
        RideNodeAlloc(HIGHWAY_MODEL_BIKE_BEAM, 0, 0, 1, g_HighwayRiders[HIGHWAY_PLAYER].nodes[0], 0, -10, 85, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_PLAYER].nodes[2] = RideNodeAlloc(
        HIGHWAY_MODEL_PLAYER_FLICKER, 0, 0, 1, g_HighwayRiders[HIGHWAY_PLAYER].nodes[0], -80, 0, -40, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_PLAYER].nodes[3] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, g_HighwayRiders[HIGHWAY_PLAYER].nodes[0], 0, 0, 0, 0, 0, 0);

    HighwayRiderReset(HIGHWAY_TRUCK);
    params = g_HighwayRiders[HIGHWAY_TRUCK].state.raw;
    RIDER_PARAM(params, common.status) = HIGHWAY_RIDER_RIDING;
    RIDER_PARAM(params, common.type) = HIGHWAY_RIDER_TRUCK;
    RIDER_PARAM(params, common.allocatedNodes) = 3;
    RIDER_PARAM(params, common.nodeCount) = 3;
    if (!g_HighwayArcadeMode) {
        RIDER_PARAM(params, common.vehicleModel) = HIGHWAY_KAWAI_STORY_TRUCK;
        RIDER_PARAM(params, common.riderModel) = HIGHWAY_KAWAI_TRUCK_RED_XIII;
    } else {
        RIDER_PARAM(params, common.vehicleModel) = HIGHWAY_KAWAI_ARCADE_TRUCK;
        RIDER_PARAM(params, common.riderModel) = HIGHWAY_KAWAI_NONE;
    }
    RIDER_PARAM(params, common.x) = 0;
    RIDER_PARAM(params, common.z) = 0x9C400;
    RIDER_PARAM(params, common.maxZ) = 0x9C400;
    RIDER_PARAM(params, common.minZ) = 0x5DC00;
    RIDER_PARAM(params, common.nodeOtBias[0]) = 0;
    RIDER_PARAM(params, common.nodeOtBias[1]) = 70;
    RIDER_PARAM(params, common.nodeOtBias[2]) = 75;
    RIDER_PARAM(params, common.enabled) = 1;
    RIDER_PARAM(params, common.steerChance) = 0x800;
    RIDER_PARAM(params, common.acceleration) = 500;
    RIDER_PARAM(params, common.rearZ) = -30;
    RIDER_PARAM(params, common.frontZ) = 100;
    RIDER_PARAM(params, common.rearRadius) = 75;
    RIDER_PARAM(params, common.frontRadius) = 75;
    g_HighwayRiders[HIGHWAY_TRUCK].nodes[0] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, &g_RideRootNode, 0, 0, 0, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_TRUCK].nodes[1] =
        RideNodeAlloc(HIGHWAY_MODEL_TRUCK_BEAMS, 0, 0, 1, g_HighwayRiders[HIGHWAY_TRUCK].nodes[0], 0, 0, 0, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_TRUCK].nodes[2] =
        RideNodeAlloc(HIGHWAY_MODEL_TRUCK_WINDOWS, 0, 0, 1, g_HighwayRiders[HIGHWAY_TRUCK].nodes[0], 0, 3, -6, 0, 0, 0);

    HighwayRiderReset(HIGHWAY_BOSS);
    params = g_HighwayRiders[HIGHWAY_BOSS].state.raw;
    RIDER_PARAM(params, common.status) = HIGHWAY_RIDER_INACTIVE;
    RIDER_PARAM(params, common.type) = HIGHWAY_RIDER_BOSS;
    RIDER_PARAM(params, common.allocatedNodes) = 2;
    RIDER_PARAM(params, common.nodeCount) = 1;
    RIDER_PARAM(params, common.vehicleModel) = HIGHWAY_KAWAI_BOSS;
    RIDER_PARAM(params, common.riderModel) = HIGHWAY_KAWAI_NONE;
    RIDER_PARAM(params, common.x) = 0x3E800;
    RIDER_PARAM(params, common.z) = -7000;
    RIDER_PARAM(params, common.maxZ) = 0x5DC00;
    RIDER_PARAM(params, common.minZ) = 0x1F400;
    RIDER_PARAM(params, common.nodeOtBias[0]) = 0;
    RIDER_PARAM(params, common.nodeOtBias[1]) = 70;
    RIDER_PARAM(params, common.nodeOtBias[2]) = 70;
    RIDER_PARAM(params, common.rearZ) = -80;
    RIDER_PARAM(params, common.frontZ) = 75;
    RIDER_PARAM(params, common.rearRadius) = 132;
    RIDER_PARAM(params, common.frontRadius) = 240;
    RIDER_PARAM(params, common.steerChance) = 0x100;
    RIDER_PARAM(params, boss.chaseChance) = 0x1000;
    RIDER_PARAM(params, common.acceleration) = 250;
    RIDER_PARAM(params, boss.maxSteerFrames) = 30;
    RIDER_PARAM(params, common.hp) = 9999;
    RIDER_PARAM(params, common.maxHp) = 9999;
    RIDER_PARAM(params, common.enabled) = 1;
    g_HighwayRiders[HIGHWAY_BOSS].nodes[0] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, &g_RideRootNode, 0, 0, 0, 0, 0, 0);
    g_HighwayRiders[HIGHWAY_BOSS].nodes[1] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, g_HighwayRiders[HIGHWAY_BOSS].nodes[0], 0, 0, 0, 0, 0, 0);
}

void HighwayEnemyInit(s32 index) {
    s32* params;

    params = g_HighwayRiders[index].state.raw;
    RIDER_PARAM(params, common.type) = HIGHWAY_RIDER_ENEMY;
    RIDER_PARAM(params, common.maxZ) = 0xBB800;
    RIDER_PARAM(params, common.minZ) = 0x1F400;
    RIDER_PARAM(params, common.allocatedNodes) = 3;
    g_HighwayEnemyCount++;
    RIDER_PARAM(params, common.nodeOtBias[1]) = 70;
    RIDER_PARAM(params, common.nodeCount) = 2;
    RIDER_PARAM(params, common.nodeOtBias[2]) = 70;
    RIDER_PARAM(params, common.nodeOtBias[0]) = 0;
    RIDER_PARAM(params, common.enabled) = 1;
    RIDER_PARAM(params, common.rearZ) = 20;
    RIDER_PARAM(params, common.frontZ) = 100;
    RIDER_PARAM(params, common.rearRadius) = 36;
    RIDER_PARAM(params, common.frontRadius) = 36;
    RIDER_PARAM(params, common.steerChance) = 0x400;
    RIDER_PARAM(params, enemy.chaseChance) = 0x400;
    RIDER_PARAM(params, common.acceleration) = 450;
    RIDER_PARAM(params, enemy.maxSteerFrames) = 20;
    RIDER_PARAM(params, common.status) = HIGHWAY_RIDER_INACTIVE;
    g_HighwayRiders[index].nodes[0] =
        RideNodeAlloc(HIGHWAY_MODEL_PLACEHOLDER, 0, 0, 1, &g_RideRootNode, 0, 0, 0, 0, 0, 0);
    g_HighwayRiders[index].nodes[1] =
        RideNodeAlloc(HIGHWAY_MODEL_BIKE_BEAM, 0, 0, 1, g_HighwayRiders[index].nodes[0], 0, 0, 120, 0, 0, 0);
    g_HighwayRiders[index].nodes[2] =
        RideNodeAlloc(HIGHWAY_MODEL_ENEMY_EFFECT, 0, 0, 1, g_HighwayRiders[index].nodes[0], 0, 0, 0, 0, 0, 0);
    switch (index) {
    case HIGHWAY_ENEMY0:
        RIDER_PARAM(params, common.x) = -0xC800;
        RIDER_PARAM(params, common.z) = -0xBB800;
        break;
    case HIGHWAY_ENEMY1:
        RIDER_PARAM(params, common.x) = 0;
        RIDER_PARAM(params, common.z) = -0xBB800;
        break;
    case HIGHWAY_ENEMY2:
        RIDER_PARAM(params, common.x) = 0xC800;
        RIDER_PARAM(params, common.z) = -0xBB800;
        break;
    }
}

#undef RIDER_PARAM

// Empty in the game, and nothing calls it.
void HighwayRiderClampHook(void) {}

void HighwayRidersClamp(void) {
    HighwayRiderClamp(HIGHWAY_PLAYER);
    HighwayRiderClamp(HIGHWAY_TRUCK);
    if (g_HighwayRiders[HIGHWAY_ENEMY0].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderClamp(HIGHWAY_ENEMY0);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY1].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderClamp(HIGHWAY_ENEMY1);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY2].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderClamp(HIGHWAY_ENEMY2);
    }
    if (g_HighwayRiders[HIGHWAY_BOSS].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderClamp(HIGHWAY_BOSS);
    }
}

void HighwayRiderClamp(s32 index) {
    // Not used. The frame has 32 bytes for locals, the size of these two of HighwayRiderMove; a helper for the limit
    // or fewer locals do not fill it.
    VECTOR pos;
    VECTOR ahead;
    HighwayRiderState* state;
    s32 limit;
    s32 roadIndex;

    state = &g_HighwayRiders[index].state;
    roadIndex = (((state->common.z >> 8) + g_HighwayTrackPos) >> 8) % LEN(g_HighwayRoad);
    limit = ((g_HighwayRoad[roadIndex].width >> 1) - ROAD_EDGE_MARGIN) << 8;
    if (index != HIGHWAY_BOSS) {
        if (state->common.x > limit) {
            state->common.x = limit;
        }
        if (state->common.x < -limit) {
            state->common.x = -limit;
        }
    } else {
        if (state->common.x > limit - BOSS_EXTRA_MARGIN) {
            state->common.x = limit - BOSS_EXTRA_MARGIN;
        }
        if (state->common.x < -limit + BOSS_EXTRA_MARGIN) {
            state->common.x = -limit + BOSS_EXTRA_MARGIN;
        }
    }
    if (index == HIGHWAY_PLAYER) {
        if (state->common.z > state->common.maxZ) {
            state->common.z = state->common.maxZ;
        }
        if (state->common.z < state->common.minZ) {
            state->common.z = state->common.minZ;
        }
    }
}

// Each slot gets an independent roll, even when occupied. Disabling
// enemies suppresses all three rolls but the initial delay keeps ticking.
void HighwayEnemiesSpawn(void) {
    if (!g_HighwayEnemiesDisabled && !g_HighwayEnemySpawnDelay) {
        if (rand() % ENEMY_SPAWN_ODDS == 0 &&
            g_HighwayRiders[HIGHWAY_ENEMY0].state.common.status == HIGHWAY_RIDER_INACTIVE) {
            HighwayEnemySpawn(HIGHWAY_ENEMY0);
        }
        if (rand() % ENEMY_SPAWN_ODDS == 0 &&
            g_HighwayRiders[HIGHWAY_ENEMY1].state.common.status == HIGHWAY_RIDER_INACTIVE) {
            HighwayEnemySpawn(HIGHWAY_ENEMY1);
        }
        if (rand() % ENEMY_SPAWN_ODDS == 0 &&
            g_HighwayRiders[HIGHWAY_ENEMY2].state.common.status == HIGHWAY_RIDER_INACTIVE) {
            HighwayEnemySpawn(HIGHWAY_ENEMY2);
        }
    }
    if (g_HighwayEnemySpawnDelay) {
        g_HighwayEnemySpawnDelay--;
    }
}

void HighwayEnemySpawn(s32 index) {
    HighwayRiderState* state;
    s32 r;
    s32 vehicleModel;

    HighwayRiderReset(index);
    HighwayEnemyInit(index);
    state = &g_HighwayRiders[index].state;
    r = rand() % 3;
    switch (r) {
    case 0:
        state->common.hp = 5;
        state->common.maxHp = 5;
        vehicleModel = index - HIGHWAY_ENEMY0 + HIGHWAY_KAWAI_EVASIVE_BIKE;
        break;
    case 1:
        vehicleModel = index - HIGHWAY_ENEMY0 + HIGHWAY_KAWAI_DIRECT_BIKE;
        state->common.hp = 60;
        state->common.maxHp = 60;
        break;
    case 2:
        vehicleModel = index - HIGHWAY_ENEMY0 + HIGHWAY_KAWAI_ERRATIC_BIKE;
        state->common.hp = 30;
        state->common.maxHp = 30;
        break;
    default:
        vehicleModel = index - HIGHWAY_ENEMY0 + HIGHWAY_KAWAI_EVASIVE_BIKE;
        state->common.hp = 40;
        state->common.maxHp = 40;
        break;
    }
    state = &g_HighwayRiders[index].state;
    state->common.riderModel = index - HIGHWAY_ENEMY0 + HIGHWAY_KAWAI_ENEMY;
    state->common.status = HIGHWAY_RIDER_RIDING;
    state->common.vehicleModel = vehicleModel;
    state->common.aiMode = r + HIGHWAY_AI_EVASIVE;
}

// Take a rider off the road and hide its models.
inline void HighwayRiderDeactivate(s32 index) {
    HighwayRiderState* state;
    s32 i;

    state = &g_HighwayRiders[index].state;
    g_HighwayKawaiModels[state->common.vehicleModel].visible = 0;
    g_HighwayKawaiModels[state->common.riderModel].visible = 0;
    state->common.status = HIGHWAY_RIDER_INACTIVE;
    for (i = 0; i < state->common.allocatedNodes; i++) {
        RideNodeFree(g_HighwayRiders[index].nodes[i]);
    }
}

void HighwayRidersMove(void) {
    if (g_HighwayRiders[HIGHWAY_PLAYER].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderMove(HIGHWAY_PLAYER);
    }
    if (g_HighwayRiders[HIGHWAY_TRUCK].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderMove(HIGHWAY_TRUCK);
    }
    if (g_HighwayRiders[HIGHWAY_BOSS].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayRiderMove(HIGHWAY_BOSS);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY0].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayEnemyMove(HIGHWAY_ENEMY0);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY1].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayEnemyMove(HIGHWAY_ENEMY1);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY2].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayEnemyMove(HIGHWAY_ENEMY2);
    }
}

void HighwayRiderMove(s32 index) {
    VECTOR pos;
    VECTOR ahead;
    HighwayRiderState* state;
    s32 angle;

    state = &g_HighwayRiders[index].state;
    switch (state->common.type) {
    case HIGHWAY_RIDER_PLAYER:
        if (!state->common.onPath) {
            if (!state->player.attackTimer) {
                if (g_HighwayPadAction == HIGHWAY_PAD_ATTACK_LEFT) {
                    state->player.attackTimer = PLAYER_ATTACK_FRAMES;
                }
                if (g_HighwayPadAction == HIGHWAY_PAD_ATTACK_RIGHT) {
                    state->player.attackTimer = -PLAYER_ATTACK_FRAMES;
                }
            }
            if (g_HighwayPadDir == 1) {
                angle = 0xA00;
            }
            if (g_HighwayPadDir == 2) {
                angle = DIRECTION_BACK;
            }
            if (g_HighwayPadDir == 3) {
                angle = 0xE00;
            }
            if (g_HighwayPadDir == 4) {
                angle = 0x800;
            }
            if (g_HighwayPadDir == 6) {
                angle = 0;
            }
            if (g_HighwayPadDir == 7) {
                angle = 0x600;
            }
            if (g_HighwayPadDir == 8) {
                angle = DIRECTION_AHEAD;
            }
            if (g_HighwayPadDir == 9) {
                angle = 0x200;
            }
            if (state->common.status == HIGHWAY_RIDER_SCRIPTED) {
                g_HighwayInputDisabled = 1;
                if (state->common.x > 0xB400) {
                    g_HighwayPadDir = 4;
                    angle = 0x800;
                }
                if (state->common.x < 0xA500) {
                    g_HighwayPadDir = 6;
                    angle = 0;
                }
            }
            if (g_HighwayPadDir) {
                state->common.velX += (rcos(angle) * 0x658) >> 12;
                state->common.velZ += (rsin(angle) * 0x658) >> 11;
            }
            state->common.velX = state->common.velX * 8 / 10;
            state->common.velZ = state->common.velZ * 8 / 10;
            state->common.x += state->common.velX;
            state->common.z += state->common.velZ;
            if (!g_HighwayPadDir) {
                if (state->player.lean >= 0x400) {
                    state->player.lean -= 0xC00;
                }
                if (state->player.lean < -0x3FF) {
                    state->player.lean += 0xC00;
                }
                if (state->player.lean > -0x400 && state->player.lean < 0x400) {
                    state->player.lean = 0;
                }
            } else {
                state->player.lean += rcos(angle) >> 1;
                if (state->player.lean > 0x4400) {
                    state->player.lean = 0x4400;
                }
                if (state->player.lean < -0x4400) {
                    state->player.lean = -0x4400;
                }
                state->common.leanRadius = ABS(state->player.lean >> 9);
            }
        } else {
            RidePathSample(state->common.pathPos, state->common.path, &pos, 1);
            // Not used
            RidePathSample(state->common.pathPos + 8 * RIDE_PATH_POINT, state->common.path, &ahead, 1);
            if (state->common.lastPathX < pos.vx) {
                state->player.tilt += state->common.acceleration * 2;
            }
            if (state->common.lastPathX > pos.vx) {
                state->player.tilt -= state->common.acceleration * 2;
            }
            if (state->player.tilt > 0x200) {
                state->player.tilt = 0x200;
            }
            if (state->player.tilt < -0x200) {
                state->player.tilt = -0x200;
            }
            state->common.x = (pos.vx << 7) + state->common.pathOriginX;
            state->common.z = (pos.vz << 7) + state->common.pathOriginZ;
            state->common.lastPathX = pos.vx;
            if ((state->common.pathPos += RIDE_PATH_POINT) > state->common.pathEnd) {
                state->common.onPath = 0;
                state->common.status = HIGHWAY_RIDER_RIDING;
                g_HighwayRiders[HIGHWAY_PLAYER].state.player.finishTimer = HIGHWAY_PLAYER_FINISH_FRAMES;
                g_HighwayRiders[HIGHWAY_TRUCK].state.truck.finishTimer = HIGHWAY_TRUCK_FINISH_FRAMES;
                g_HighwayRiders[HIGHWAY_PLAYER].state.common.nodeCount--;
            }
        }
        break;
    case HIGHWAY_RIDER_TRUCK:
        if (!state->common.onPath) {
            if (state->truck.finishTimer) {
                state->common.acceleration = 0;
            }
            if (state->common.z > state->common.maxZ) {
                state->truck.steerTimer = 1;
                state->truck.direction = DIRECTION_BACK;
            }
            if (state->common.z < state->common.minZ) {
                state->truck.steerTimer = 1;
                state->truck.direction = DIRECTION_AHEAD;
            }
            if (!state->truck.steerTimer) {
                if (rand() % 4096 < state->common.steerChance) {
                    state->truck.steerTimer = 10;
                    state->truck.direction = rand() % 4096;
                    state->common.velX = state->common.velX * 8 / 10;
                    state->common.velZ = state->common.velZ * 8 / 10;
                }
            } else {
                state->truck.steerTimer--;
                state->common.velX += (rcos(state->truck.direction) * state->common.acceleration) >> 12;
                state->common.velZ += (rsin(state->truck.direction) * state->common.acceleration) >> 11;
                state->common.x += state->common.velX;
                state->common.z += state->common.velZ;
                state->common.pathOriginX = state->common.x;
                state->common.pathOriginZ = state->common.z;
                state->common.velX = state->common.velX * 8 / 10;
                state->common.velZ = state->common.velZ * 8 / 10;
            }
        } else if (state->common.onPath == 1) {
            RidePathSample(state->common.pathPos, state->common.path, &pos, 1);
            state->common.x = (pos.vx << 7) + state->common.pathOriginX;
            state->common.z = (pos.vz << 7) + state->common.pathOriginZ;
            if ((state->common.pathPos += RIDE_PATH_POINT) > state->common.pathEnd) {
                state->common.onPath = 2;
            }
        }
        break;
    case HIGHWAY_RIDER_BOSS:
        if (!state->common.onPath) {
            if (rand() % 30 == 0) {
                if (!state->boss.effectTimer) {
                    HighwayPlaySfx(SFX_HIGHWAY_SMACK, HIGHWAY_SFX_ACTION, 0);
                }
                state->boss.effectTimer = 3;
            }
            if (state->common.z > state->common.maxZ) {
                state->boss.steerTimer = 1;
                state->boss.direction = DIRECTION_BACK;
            }
            if (state->common.z < state->common.minZ) {
                state->boss.steerTimer = 1;
                state->boss.direction = DIRECTION_AHEAD;
            }
            if (!state->boss.steerTimer) {
                if (rand() % 4096 < state->common.steerChance) {
                    if (rand() % 4096 < state->boss.chaseChance) {
                        state->boss.direction =
                            HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
                    } else {
                        state->boss.direction = rand() % 4096;
                    }
                    state->boss.steerTimer = rand() % (state->boss.maxSteerFrames + 1);
                }
            } else {
                state->boss.steerTimer--;
                state->common.velX += (rcos(state->boss.direction) * state->common.acceleration) >> 12;
                state->common.velZ += (rsin(state->boss.direction) * state->common.acceleration) >> 11;
            }
            state->common.velX = state->common.velX * 8 / 10;
            state->common.velZ = state->common.velZ * 8 / 10;
            state->common.x += state->common.velX;
            state->common.z += state->common.velZ;
            state->common.pathOriginX = state->common.x;
            state->common.pathOriginZ = state->common.z;
        } else {
            if (state->common.onPath == 1) {
                RidePathSample(state->common.pathPos, state->common.path, &pos, 1);
                state->common.x = (pos.vx << 7) + state->common.pathOriginX;
                state->common.z = (pos.vz << 7) + state->common.pathOriginZ;
                if ((state->common.pathPos += RIDE_PATH_POINT) > state->common.pathEnd) {
                    state->common.onPath = 2;
                }
            }
            if (state->boss.animationTick) {
                state->common.vehicleAnimation = 0;
                state->common.overrideVehicleAnimation = 1;
                state->common.vehicleFrame = (state->boss.animationTick >> 2) % 11;
            }
        }
        break;
    }
}

void HighwayEnemyMove(s32 index) {
    // Not used. The frame has 72 bytes for locals, exactly the size of these of HighwayRiderAction.
    VECTOR pos;
    VECTOR ahead;
    SVECTOR rot;
    SVECTOR aheadRot;
    u8 hits[NUM_HIGHWAY_RIDERS];
    VECTOR unused;
    HighwayRiderState* state;

    state = &g_HighwayRiders[index].state;
    if (state->common.status != HIGHWAY_RIDER_INACTIVE) {
        HighwayEnemyAi(index);
        if (state->common.z > state->common.maxZ) {
            state->common.z = state->common.maxZ;
        }
    }
}

static inline void HighwayForActiveRiders(void (*update)(s32 index)) {
    if (g_HighwayRiders[HIGHWAY_PLAYER].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_PLAYER);
    }
    if (g_HighwayRiders[HIGHWAY_TRUCK].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_TRUCK);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY0].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_ENEMY0);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY1].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_ENEMY1);
    }
    if (g_HighwayRiders[HIGHWAY_ENEMY2].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_ENEMY2);
    }
    if (g_HighwayRiders[HIGHWAY_BOSS].state.common.status != HIGHWAY_RIDER_INACTIVE) {
        update(HIGHWAY_BOSS);
    }
}

void HighwayRidersAction(void) { HighwayForActiveRiders(HighwayRiderAction); }

void HighwayRiderAction(s32 index) {
    VECTOR pos;
    VECTOR ahead;
    SVECTOR rot;
    SVECTOR aheadRot;
    u8 hits[NUM_HIGHWAY_RIDERS];
    // Only the stack frame shows it. An array of 24 hits would fill the same place, six hits of 4 bytes give other
    // code.
    VECTOR unused;
    HighwayRiderState* state;
    RideNode* node;
    MATRIX* m;
    HighwayObject* object;
    s16 turn;
    s32 frame;
    s32 i;
    s32 angle;
    u8 hit;
    u8 found;
    u8 inRange;

    state = &g_HighwayRiders[index].state;
    node = g_HighwayRiders[index].nodes[0];
    m = &node->m;
    switch (state->common.type) {
    case HIGHWAY_RIDER_PLAYER:
        state->common.overrideRiderAnimation = 0;
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos, state->common.x >> 8, &pos, &rot);
        if ((g_HighwayPadKeys & PAD_RIGHT) && state->player.tilt < 0x200) {
            state->player.tilt += state->common.acceleration;
        }
        if ((g_HighwayPadKeys & PAD_LEFT) && state->player.tilt > -0x200) {
            state->player.tilt -= state->common.acceleration;
        }
        if (!g_HighwayPadDir) {
            if (state->player.tilt > state->player.uprightStep) {
                state->player.tilt -= state->player.uprightStep;
            }
            if (-state->player.uprightStep > state->player.tilt) {
                state->player.tilt += state->player.uprightStep;
            }
            if (-state->player.uprightStep < state->player.tilt && state->player.tilt < state->player.uprightStep) {
                state->player.tilt = 0;
            }
        }
        if (state->player.attackTimer) {
            state->common.overrideRiderAnimation = 1;
            if (state->player.attackTimer > 0) {
                state->player.attackTimer--;
                state->common.riderAnimation = 2;
                state->common.riderFrame = PLAYER_ATTACK_FRAMES - state->player.attackTimer;
            }
            if (state->player.attackTimer < 0) {
                state->player.attackTimer++;
                state->common.riderAnimation = 3;
                state->common.riderFrame = state->player.attackTimer + PLAYER_ATTACK_FRAMES;
            }
            inRange = state->player.attackTimer >= -22 && state->player.attackTimer <= -11;
            if (state->player.attackTimer >= 11 && state->player.attackTimer <= 19) {
                inRange = 1;
            }
            found = 0;
            if (inRange) {
                hits[HIGHWAY_ENEMY0] = 0;
                hits[HIGHWAY_ENEMY1] = 0;
                hits[HIGHWAY_ENEMY2] = 0;
                HighwaySetSlotVolume(g_HighwayEngineVolume, HIGHWAY_SFX_ACTION);
                HighwayPlaySfx(SFX_SWORD_MISS, HIGHWAY_SFX_ACTION, 14);
                HighwaySetSlotPitch(0, HIGHWAY_SFX_ACTION);
                for (i = HIGHWAY_ENEMY0; i <= HIGHWAY_BOSS; i++) {
                    if ((g_HighwayRiders[i].state.common.status == HIGHWAY_RIDER_RIDING ||
                         g_HighwayRiders[i].state.common.status == HIGHWAY_RIDER_HIT) &&
                        HighwayRiderDistance(&g_HighwayRiders[HIGHWAY_PLAYER], &g_HighwayRiders[i]) < 160) {
                        angle = HighwayRiderAngle(&g_HighwayRiders[HIGHWAY_PLAYER], &g_HighwayRiders[i]);
                        hit = 0;
                        if (angle < 0) {
                            angle += 0x1000;
                        }
                        if (state->player.attackTimer < 0) {
                            hit = angle >= 1 && angle <= 0x383;
                            if (angle >= 0xE71 && angle <= 0xFFF) {
                                hit = 1;
                            }
                        }
                        if (state->player.attackTimer > 0 && angle >= 0x47D && angle <= 0x98F) {
                            hit = 1;
                        }
                        if (hit == 1) {
                            hits[i] = 1;
                            found = 1;
                        }
                    }
                }
                if (found == 1) {
                    HighwaySetSlotVolume(g_HighwayEngineVolume, HIGHWAY_SFX_ACTION);
                    HighwayPlaySfx(SFX_SWORD_HIT, HIGHWAY_SFX_ACTION, -30);
                    HighwaySetSlotPitch(0, HIGHWAY_SFX_ACTION);
                    for (i = HIGHWAY_ENEMY0; i <= HIGHWAY_ENEMY2; i++) {
                        if (hits[i] == 1) {
                            HighwayRiderDamage(i, 50);
                        }
                    }
                }
            }
        }
        if (!state->player.finishTimer) {
            turn = state->player.tilt;
            if (rand() % 10 == 0) {
                state->player.flickerVisible = 1;
            }
            if (rand() % 30 == 0) {
                if (!state->player.effectTimer) {
                    HighwayPlaySfx(SFX_HIGHWAY_SMACK, HIGHWAY_SFX_ACTION, 0);
                }
                state->player.effectTimer = 3;
            }
        } else {
            turn = 0;
            if (state->player.finishTimer >= 2) {
                state->player.finishTimer--;
            }
            state->common.overrideRiderAnimation = 1;
            state->common.riderAnimation = 6;
            state->common.overrideVehicleAnimation = 1;
            state->common.vehicleAnimation = 1;
            state->common.riderFrame = HIGHWAY_PLAYER_FINISH_FRAMES - state->player.finishTimer;
            state->common.vehicleFrame = HIGHWAY_PLAYER_FINISH_FRAMES - state->player.finishTimer;
        }
        rot.vz += turn;
        if (turn > -50 && turn < 50) {
            turn = 0;
        }
        frame = (turn >> 4) + (state->player.lean >> 10) + 18;
        if (frame < 1) {
            frame = 1;
        } else if (frame > 36) {
            frame = 36;
        }
        if (turn && !state->common.overrideVehicleAnimation && !state->player.attackTimer) {
            state->common.overrideRiderAnimation = 1;
            state->common.riderAnimation = 1;
            state->common.riderFrame = frame;
        }
        m->t[0] = pos.vx;
        m->t[1] = pos.vy;
        m->t[2] = pos.vz;
        RotMatrixYXZ(&rot, m);
        break;
    case HIGHWAY_RIDER_TRUCK:
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos, state->common.x >> 8, &pos, &rot);
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos + 4000, state->common.x >> 8, &ahead,
                           &aheadRot);
        if (state->common.status == HIGHWAY_RIDER_HIT) {
            if (--state->truck.hitTimer == -1) {
                state->common.status = HIGHWAY_RIDER_RIDING;
            }
            state->common.vehicleAnimation = 3;
            state->common.overrideVehicleAnimation = 1;
            state->common.vehicleFrame = TRUCK_HIT_FRAMES - state->truck.hitTimer;
        }
        if (state->truck.finishTimer >= 2) {
            if (state->truck.finishTimer >= 3) {
                state->truck.finishTimer--;
            }
            state->common.overrideVehicleAnimation = 1;
            state->common.vehicleAnimation = 2;
            state->common.overrideRiderAnimation = 1;
            state->common.riderAnimation = 1;
            state->common.vehicleFrame = HIGHWAY_TRUCK_FINISH_FRAMES - state->truck.finishTimer;
            state->common.riderFrame = HIGHWAY_TRUCK_FINISH_FRAMES - state->truck.finishTimer;
        }
        turn = aheadRot.vy - rot.vy;
        if (turn > 0x800) {
            turn -= 0x1000;
        }
        if (turn < -0x800) {
            turn += 0x1000;
        }
        if (turn < -10 || turn > 10) {
            frame = -(turn >> 4) + 10;
            if (frame < 1) {
                frame = 1;
            }
            if (frame > 18) {
                frame = 18;
            }
            state->common.overrideVehicleAnimation = 1;
            state->common.vehicleAnimation = 1;
            state->common.vehicleFrame = frame;
        }
        rot.vz += -turn >> 1;
        m->t[0] = pos.vx;
        m->t[1] = pos.vy;
        m->t[2] = pos.vz;
        RotMatrixYXZ(&rot, m);
        break;
    case HIGHWAY_RIDER_BOSS:
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos, state->common.x >> 8, &pos, &rot);
        node->m.t[0] = pos.vx;
        node->m.t[1] = pos.vy;
        node->m.t[2] = pos.vz;
        RotMatrixYXZ(&rot, m);
        break;
    case HIGHWAY_RIDER_ENEMY:
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos + 4000, state->common.x >> 8, &ahead,
                           &aheadRot);
        HighwayTrackSample((state->common.z >> 8) + g_HighwayRidersTrackPos, state->common.x >> 8, &pos, &rot);
        turn = (aheadRot.vy - rot.vy) >> 1;
        if (turn > 0x800) {
            turn -= 0x1000;
        }
        if (turn < -0x800) {
            turn += 0x1000;
        }
        frame = (turn >> 4) + 9;
        rot.vz += turn << 1;
        if (frame < 1) {
            frame = 1;
        }
        if (frame > 17) {
            frame = 17;
        }
        if (turn && !state->common.overrideRiderAnimation) {
            state->common.overrideRiderAnimation = 1;
            state->common.riderAnimation = 1;
            state->common.riderFrame = frame;
        }
        if (state->common.status == HIGHWAY_RIDER_HIT) {
            if (--state->enemy.hitTimer == -1) {
                state->common.status = HIGHWAY_RIDER_RIDING;
            }
            state->common.riderAnimation = 2;
            state->common.overrideRiderAnimation = 1;
            state->common.overrideVehicleAnimation = 1;
            state->common.vehicleAnimation = 1;
            state->common.riderFrame = ENEMY_HIT_FRAMES - state->enemy.hitTimer;
            state->common.vehicleFrame = ENEMY_HIT_FRAMES - state->enemy.hitTimer;
        }
        if (state->common.status == HIGHWAY_RIDER_CRASHED) {
            if (--state->enemy.crashTimer == -1) {
                HighwayRiderDeactivate(index);
            }
            state->common.overrideRiderAnimation = 1;
            state->common.overrideVehicleAnimation = 1;
            state->common.riderAnimation = state->enemy.crashVariant + 3;
            state->common.riderFrame = ENEMY_CRASH_FRAMES - state->enemy.crashTimer;
            state->common.vehicleFrame = ENEMY_CRASH_FRAMES - state->enemy.crashTimer;
            state->common.vehicleAnimation = state->enemy.crashVariant + 2;
            state->enemy.crashSpeed += 0x200;
            state->common.z -= state->enemy.crashSpeed;
            object = HighwayObjectSpawn(pos.vx, pos.vy, pos.vz, HIGHWAY_OBJECT_CRASH_FLASH, HIGHWAY_MODEL_CRASH_FLASH);
            object->rotation.vx = rot.vx;
            object->rotation.vy = rot.vy;
            object->rotation.vz = rot.vz;
        }
        m->t[0] = pos.vx;
        m->t[1] = pos.vy;
        m->t[2] = pos.vz;
        RotMatrixYXZ(&rot, m);
        break;
    }
}

void HighwayRidersDraw(void) { HighwayForActiveRiders(HighwayRiderDraw); }

void HighwayRiderDraw(s32 index) {
    // Not used, but the frame has the room of these two locals of HighwayRiderMove.
    VECTOR pos;
    VECTOR ahead;
    HighwayRiderState* state;
    HighwayKawaiState* vehicle;
    HighwayKawaiState* rider;
    s32 riderModel;
    s32 vehicleModel;
    s32 i;

    state = &g_HighwayRiders[index].state;
    riderModel = state->common.riderModel;
    vehicleModel = state->common.vehicleModel;
    rider = &g_HighwayKawaiStates[riderModel];
    vehicle = &g_HighwayKawaiStates[vehicleModel];
    for (i = 1; i < state->common.nodeCount; i++) {
        HighwayDrawNode(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[i],
                        state->common.nodeOtBias[i] + g_HighwayOtOffset, 0);
    }
    if (vehicleModel != HIGHWAY_KAWAI_NONE) {
        if (!state->common.overrideVehicleAnimation) {
            vehicle->frame++;
            vehicle->animation = 0;
            vehicle->frame = vehicle->frame % vehicle->lastFrame[0];
        } else {
            vehicle->animation = state->common.vehicleAnimation;
            vehicle->frame = state->common.vehicleFrame;
            state->common.overrideVehicleAnimation = 0;
        }
        HighwayNodeViewMatrix(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[0],
                              &g_HighwayKawaiStates[vehicleModel].m);
        if (RideSphereInsidePlanes((VECTOR*)g_HighwayKawaiStates[vehicleModel].m.t,
                                   g_RideModelTable[HIGHWAY_MODEL_RIDER_SIZE]->radius)) {
            g_HighwayKawaiModels[vehicleModel].visible = 1;
        } else {
            g_HighwayKawaiModels[vehicleModel].visible = 0;
        }
    }
    if (riderModel != HIGHWAY_KAWAI_NONE) {
        if (!state->common.overrideRiderAnimation) {
            rider->frame++;
            rider->animation = 0;
            rider->frame = rider->frame % rider->lastFrame[0];
        } else {
            rider->animation = state->common.riderAnimation;
            rider->frame = state->common.riderFrame;
            state->common.overrideRiderAnimation = 0;
        }
        HighwayNodeViewMatrix(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[0], &g_HighwayKawaiStates[riderModel].m);
        if (RideSphereInsidePlanes((VECTOR*)g_HighwayKawaiStates[vehicleModel].m.t,
                                   g_RideModelTable[HIGHWAY_MODEL_RIDER_SIZE]->radius)) {
            g_HighwayKawaiModels[riderModel].visible = 1;
        } else {
            g_HighwayKawaiModels[riderModel].visible = 0;
        }
    }
}

void HighwayRidersDrawEffects(void) { HighwayForActiveRiders(HighwayRiderDrawEffects); }

void HighwayRiderDrawEffects(s32 index) {
    HighwayRiderState* state;

    state = &g_HighwayRiders[index].state;
    switch (state->common.type) {
    case HIGHWAY_RIDER_PLAYER:
        if (state->player.effectTimer) {
            state->player.effectTimer--;
            g_HighwayRiders[index].nodes[3]->model =
                g_RideModelTable[g_HighwayEffectModels[HIGHWAY_EFFECT_PLAYER] - state->player.effectTimer];
            HighwayDrawNode(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[3],
                            state->common.nodeOtBias[3] + g_HighwayOtOffset, 0);
        }
        if (state->player.flickerVisible) {
            state->player.flickerVisible = 0;
            state->player.flickerFrame = (state->player.flickerFrame + 1) % 3;
            g_HighwayRiders[index].nodes[2]->model =
                g_RideModelTable[g_HighwayEffectModels[HIGHWAY_EFFECT_PLAYER_FLICKER] + state->player.flickerFrame];
            HighwayDrawNode(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[2],
                            state->common.nodeOtBias[2] + g_HighwayOtOffset, 0);
        }
        break;
    case HIGHWAY_RIDER_ENEMY:
        if (state->enemy.effectTimer) {
            state->enemy.effectTimer--;
            g_HighwayRiders[index].nodes[2]->model =
                g_RideModelTable[g_HighwayEffectModels[HIGHWAY_EFFECT_ENEMY] - state->enemy.effectTimer];
            HighwayDrawNode(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[2],
                            state->common.nodeOtBias[2] + g_HighwayOtOffset, 0);
        }
        break;
    case HIGHWAY_RIDER_BOSS:
        if (state->boss.effectTimer) {
            state->boss.effectTimer--;
            g_HighwayRiders[index].nodes[1]->model =
                g_RideModelTable[g_HighwayEffectModels[HIGHWAY_EFFECT_BOSS] - state->boss.effectTimer];
            HighwayDrawNode(g_HighwayBufferPtr, g_HighwayRiders[index].nodes[1],
                            state->common.nodeOtBias[2] + g_HighwayOtOffset, 0);
        }
        break;
    }
}

// Direction from rider a to rider b.
inline s32 HighwayRiderAngle(HighwayRider* a, HighwayRider* b) {
    s32 dx;
    s32 dz;

    dx = b->state.common.x - a->state.common.x;
    dz = b->state.common.z - a->state.common.z;
    return ratan2(dz, dx);
}

// Distance between the nodes of rider a and rider b.
inline s32 HighwayRiderDistance(HighwayRider* a, HighwayRider* b) {
    RideNode* na;
    RideNode* nb;
    s32 dx;
    s32 dy;
    s32 dz;

    nb = b->nodes[0];
    na = a->nodes[0];
    dx = nb->m.t[0] - na->m.t[0];
    dy = nb->m.t[1] - na->m.t[1];
    dz = nb->m.t[2] - na->m.t[2];
    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

// The centres of the circles at both ends of a rider, in the scene.
void HighwayRiderEndpoints(s16 index, SVECTOR* rear, SVECTOR* front, s16* outDiff) {
    SVECTOR rearOfs;
    SVECTOR frontOfs;
    // Never set, but the code subtracts two registers that hold nothing. Zeros, 16-bit variables, a single one or the
    // difference of the two points give other code. The callers do not use the result.
    s32 x0;
    s32 x1;
    s32 d;
    s32 rearZ;
    s32 frontZ;

    rearZ = g_HighwayRiders[index].state.common.rearZ;
    frontZ = g_HighwayRiders[index].state.common.frontZ;
    rearOfs.vx = 0;
    rearOfs.vy = 0;
    frontOfs.vx = 0;
    frontOfs.vy = 0;
    rearOfs.vz = rearZ;
    frontOfs.vz = frontZ;
    d = x0 - x1;
    *outDiff = ABS(d) >> 2;
    ApplyMatrixSV(&g_HighwayRiders[index].nodes[0]->m, &rearOfs, rear);
    ApplyMatrixSV(&g_HighwayRiders[index].nodes[0]->m, &frontOfs, front);
    rear->vx += g_HighwayRiders[index].nodes[0]->m.t[0];
    rear->vy += g_HighwayRiders[index].nodes[0]->m.t[1];
    rear->vz += g_HighwayRiders[index].nodes[0]->m.t[2];
    front->vx += g_HighwayRiders[index].nodes[0]->m.t[0];
    front->vy += g_HighwayRiders[index].nodes[0]->m.t[1];
    front->vz += g_HighwayRiders[index].nodes[0]->m.t[2];
}

#define NO_COLLISION 0xFFFF // no angle

// The direction from rider b to rider a, on the road, if these ends of the riders touch. Uses the variables
// of HighwayRidersCollide.
#define TEST_ENDS(endA, radiusA, endB, radiusB)                                                                        \
    {                                                                                                                  \
        radius = radiusA + radiusB + sa->common.leanRadius + sb->common.leanRadius;                                    \
        if (SquareRoot0((endB.vx - endA.vx) * (endB.vx - endA.vx) + (endB.vy - endA.vy) * (endB.vy - endA.vy) +        \
                        (endB.vz - endA.vz) * (endB.vz - endA.vz)) < radius) {                                         \
            angle = ratan2(endB.vz - endA.vz, endB.vx - endA.vx) - 0x800 + rot.vy;                                     \
        }                                                                                                              \
    }

void HighwayRidersCollide(void) {
    VECTOR pos;
    SVECTOR rot;
    SVECTOR aRear;
    SVECTOR aFront;
    SVECTOR bRear;
    SVECTOR bFront;
    s16 ha;
    s16 hb;
    HighwayRiderState* sa;
    HighwayRiderState* sb;
    s32 radius;
    s32 angle;
    s16 i;
    s16 j;
    s32 count;

    for (i = 0, count = LEN(g_HighwayRiders); i < count; i++) {
        sa = &g_HighwayRiders[i].state;
        if (sa->common.status == HIGHWAY_RIDER_INACTIVE) {
            continue;
        }
        HighwayRiderEndpoints(i, &aRear, &aFront, &ha);
        for (j = i + 1; j < count; j++) {
            sb = &g_HighwayRiders[j].state;
            if (sb->common.status == HIGHWAY_RIDER_INACTIVE) {
                continue;
            }
            HighwayRiderEndpoints(j, &bRear, &bFront, &hb);
            // The other calls shift X and Z down by 8: without that the angle of the road is that of another place, an
            // error of the original.
            HighwayTrackSample(g_HighwayRidersTrackPos + sb->common.z, sb->common.x, &pos, &rot);
            angle = NO_COLLISION;
            TEST_ENDS(aRear, sa->common.rearRadius, bRear, sb->common.rearRadius);
            if (angle == NO_COLLISION) {
                TEST_ENDS(aFront, sa->common.frontRadius, bRear, sb->common.rearRadius);
            }
            if (angle == NO_COLLISION) {
                TEST_ENDS(aRear, sa->common.rearRadius, bFront, sb->common.frontRadius);
            }
            if (angle == NO_COLLISION) {
                TEST_ENDS(aFront, sa->common.frontRadius, bFront, sb->common.frontRadius);
            }
            if (angle != NO_COLLISION) {
                HighwayRiderCollision(i, j, angle);
            }
        }
    }
}

void HighwayRiderCollision(s16 a, s16 b, s32 angle) {
    s32 playSfx;
    s32 sn;
    s32 cs;
    s32 x;
    s32 z;

    playSfx = 0;
    if (a == HIGHWAY_PLAYER) {
        playSfx = b != HIGHWAY_TRUCK;
    }
    if (a == HIGHWAY_TRUCK && b != a) {
        playSfx = 1;
    }
    if (playSfx == 1) {
        HighwayPlaySfx(SFX_HOLLOW_METAL, HIGHWAY_SFX_ACTION, 5);
        HighwaySetSlotVolume(0x6F, HIGHWAY_SFX_ACTION);
        HighwaySetSlotPitch(0, HIGHWAY_SFX_ACTION);
    }
    angle %= 0x1000;
    if (angle < 0) {
        angle += 0x1000;
    }
    sn = rsin(angle) * 5000;
    z = sn >> 11;
    cs = rcos(angle) * 5000;
    x = cs >> 12;
    if (a != HIGHWAY_PLAYER) {
        g_HighwayRiders[a].state.common.velX = x;
        g_HighwayRiders[a].state.common.velZ = z;
    } else {
        g_HighwayRiders[HIGHWAY_PLAYER].state.common.velX = cs >> 13;
        g_HighwayRiders[HIGHWAY_PLAYER].state.common.velZ = sn >> 12;
    }
    g_HighwayRiders[b].state.common.velX = -x;
    g_HighwayRiders[b].state.common.velZ = -z;
    if (a >= HIGHWAY_ENEMY0 && b == HIGHWAY_BOSS) {
        g_HighwayRiders[a].state.common.velX = x * 2;
        g_HighwayRiders[a].state.common.velZ = z * 2;
        g_HighwayRiders[HIGHWAY_BOSS].state.common.velX = 0;
        g_HighwayRiders[HIGHWAY_BOSS].state.common.velZ = 0;
    }
    if (g_HighwayRiders[b].state.common.status == HIGHWAY_RIDER_CRASHED &&
        g_HighwayRiders[a].state.common.status != HIGHWAY_RIDER_CRASHED && a >= HIGHWAY_ENEMY0 && b >= HIGHWAY_ENEMY0) {
        HighwayRiderDamage(a, 15);
    }
    if (g_HighwayRiders[a].state.common.status == HIGHWAY_RIDER_CRASHED &&
        g_HighwayRiders[b].state.common.status != HIGHWAY_RIDER_CRASHED && a >= HIGHWAY_ENEMY0 && b >= HIGHWAY_ENEMY0) {
        HighwayRiderDamage(b, 15);
    }
    if (a == HIGHWAY_TRUCK && b != HIGHWAY_PLAYER) {
        HighwayTruckHit(b, angle);
    }
    if (a == HIGHWAY_PLAYER) {
        if (b != HIGHWAY_TRUCK) {
            HighwayGaugeDamage(HIGHWAY_GAUGE_PLAYER, 0x40);
        }
        if (g_HighwayRiders[b].state.common.status != HIGHWAY_RIDER_CRASHED && b != HIGHWAY_TRUCK) {
            HighwayRiderDamage(b, 1);
        }
    }
    if (b == HIGHWAY_BOSS) {
        HighwayRiderDamage(a, 20);
    }
}

void HighwayRiderDamage(s32 index, s32 damage) {
    HighwayRiderState* state;

    state = &g_HighwayRiders[index].state;
    switch (state->common.type) {
    case HIGHWAY_RIDER_TRUCK:
        HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
        state->common.status = HIGHWAY_RIDER_HIT;
        state->truck.hitTimer = TRUCK_HIT_FRAMES;
        break;
    case HIGHWAY_RIDER_ENEMY:
        if (state->common.hp <= 0) {
            g_HighwayScore += 500;
            HighwayPlaySfx(SFX_HIGHWAY_ROAD_SCRAPE, HIGHWAY_SFX_CRASH, 10);
            state->common.status = HIGHWAY_RIDER_CRASHED;
            state->enemy.crashVariant = rand() % 3;
            state->enemy.crashTimer = ENEMY_CRASH_FRAMES;
            state->enemy.crashSpeed = 0;
            state->common.nodeCount--;
            if (g_HighwayEnemyCount != 1 && g_HighwayCameraMode == HIGHWAY_CAMERA_FOLLOW) {
                HighwayCameraSetPath(rand() % 2 + HIGHWAY_PATH_CAMERA_CRASH, HIGHWAY_CAMERA_PATH, 40000);
            }
            g_HighwayEnemyCount--;
        } else {
            state->common.hp -= damage;
            state->common.status = HIGHWAY_RIDER_HIT;
            state->enemy.hitTimer = ENEMY_HIT_FRAMES;
            if (g_HighwayRiders[index].state.common.riderModel != HIGHWAY_KAWAI_NONE) {
                g_HighwayKawaiStates[g_HighwayRiders[index].state.common.riderModel].flash = HIGHWAY_FLASH_HIT;
            }
        }
        break;
    case HIGHWAY_RIDER_PLAYER:
        break;
    }
}

// The angle is the direction from the other rider to the truck; the function turns it round to find the side that was
// hit. The original passes `index`, but the function does not use it.
void HighwayTruckHit(s32 index, s32 angle) {
    if (g_HighwayScore) {
        g_HighwayScore -= 50;
    }
    angle += 0x800;
    angle %= 0x1000;
    if (angle >= 0 && angle < 0x400) {
        HighwayGaugeDamage(HIGHWAY_GAUGE_UPPER_RIGHT, 400);
    }
    if (angle >= 0x400 && angle < 0x800) {
        HighwayGaugeDamage(HIGHWAY_GAUGE_UPPER_LEFT, 400);
    }
    if (angle >= 0x800 && angle < 0xC00) {
        HighwayGaugeDamage(HIGHWAY_GAUGE_LOWER_LEFT, 400);
    }
    if (angle >= 0xC00 && angle < 0x1000) {
        HighwayGaugeDamage(HIGHWAY_GAUGE_LOWER_RIGHT, 400);
    }
    g_HighwayKawaiStates[g_HighwayRiders[HIGHWAY_TRUCK].state.common.vehicleModel].flash = HIGHWAY_FLASH_HIT;
}

void HighwayRiderSetPath(s32 index, u8 pathIndex) {
    HighwayRiderState* state;

    state = &g_HighwayRiders[index].state;
    HighwayPathLoad(pathIndex);
    state->common.onPath = 1;
    state->common.pathPos = 0;
    state->common.path = g_HighwayPath;
    state->common.pathEnd = (g_HighwayPathLen - 1) * RIDE_PATH_POINT - 1;
}

// Speed up in the direction of the enemy, lose a fifth of the speed and move.
#define MOVE_ENEMY(state, speed)                                                                                       \
    {                                                                                                                  \
        state->common.velX = ((rcos(state->enemy.direction) * speed) >> 12) + state->common.velX;                      \
        state->common.velZ = ((rsin(state->enemy.direction) * speed) >> 11) + state->common.velZ;                      \
        state->common.velX = state->common.velX * 8 / 10;                                                              \
        state->common.velZ = state->common.velZ * 8 / 10;                                                              \
        state->common.x += state->common.velX;                                                                         \
        state->common.z += state->common.velZ;                                                                         \
    }

void HighwayEnemyAi(s32 index) {
    HighwayRiderState* state;
    s32 speed;
    s32 toTruck;
    s32 toPlayer;
    s32 dist;

    state = &g_HighwayRiders[index].state;
    if (state->enemy.retreating) {
        speed = 4000;
        state->enemy.direction = DIRECTION_BACK;
        MOVE_ENEMY(state, speed);
        if (state->common.z < -5000) {
            HighwayRiderDeactivate(index);
        }
        return;
    }
    switch (state->common.aiMode) {
    case HIGHWAY_AI_EVASIVE:
        speed = state->common.status != HIGHWAY_RIDER_HIT ? 1000 : 0;
        toTruck = HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
        toPlayer = HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_PLAYER]);
        HighwayRiderDistance(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
        dist = HighwayRiderDistance(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_PLAYER]);
        // All three cases do the same.
        switch (g_HighwayEnemyCount) {
        case 1:
            state->enemy.direction = toTruck;
        case 2:
            state->enemy.direction = toTruck;
        case 3:
            speed = 1000;
            state->enemy.direction = toTruck;
            break;
        }
        if (dist < 500 && g_HighwayRiders[HIGHWAY_PLAYER].state.player.attackTimer) {
            speed = 1300;
            state->enemy.direction = toPlayer + 0x800;
        }
        if (state->common.minZ > state->common.z) {
            speed = 2000;
            state->enemy.direction = DIRECTION_AHEAD;
        }
        MOVE_ENEMY(state, speed);
        break;
    case HIGHWAY_AI_DIRECT:
        speed = state->common.status != HIGHWAY_RIDER_HIT ? 800 : 0;
        state->enemy.direction = HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
        if (state->common.minZ > state->common.z) {
            speed = 2000;
            state->enemy.direction = DIRECTION_AHEAD;
        }
        MOVE_ENEMY(state, speed);
        break;
    case HIGHWAY_AI_ERRATIC:
        speed = state->common.status != HIGHWAY_RIDER_HIT ? 800 : 0;
        toTruck = HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_TRUCK]);
        toPlayer = HighwayRiderAngle(&g_HighwayRiders[index], &g_HighwayRiders[HIGHWAY_PLAYER]);
        if (!state->enemy.aiTimer && !(rand() % 100)) {
            state->enemy.aiTimer = rand() % 90;
        }
        if (!state->enemy.aiTimer) {
            state->enemy.direction = toTruck;
        } else {
            state->enemy.direction = toPlayer + 0x200;
            state->enemy.aiTimer--;
        }
        if (state->common.minZ > state->common.z) {
            speed = 2000;
            state->enemy.direction = DIRECTION_AHEAD;
        }
        MOVE_ENEMY(state, speed);
        break;
    }
    if (state->common.z > state->common.maxZ) {
        state->common.z = state->common.maxZ;
    }
}
