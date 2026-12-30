//! PSYQ=3.3 COMM=true

#include "highway_private.h"

SVECTOR* g_HighwayPath;
s32 g_HighwayPathLen;
s32 g_HighwayOtOffset;
s32 g_HighwayNearestEnemy;
s32 g_HighwayNearestEnemyDist;
SVECTOR* g_HighwayCameraPath;
s32 g_HighwayCameraPathEnd;
s32 g_HighwayCameraPathStep;
SVECTOR g_HighwayCameraFixedOffset;
u32 g_HighwayCameraPathPos;
VECTOR g_HighwayCameraOffset;
s32* g_HighwayPathOffsetsCopy;
s32 g_HighwayCameraLift;
s32 g_HighwayNearestRiderDist;
s32 g_HighwayCameraYaw;
u8 g_HighwayCameraMode;
s32 g_HighwayEngineVolume;
s32 g_HighwayEnemyEngineVolume;
s32* g_HighwayPathLengthsCopy;

void HighwayCameraInit(void) {
    g_HighwayCameraMode = HIGHWAY_CAMERA_FOLLOW;
    g_HighwayCameraEye.vx = 0;
    g_HighwayCameraEye.vy = 0;
    g_HighwayCameraEye.vz = -2000;
    g_HighwayCameraTarget.vx = 0;
    g_HighwayCameraTarget.vy = 0;
    g_HighwayCameraTarget.vz = 0;
    g_HighwayCameraTargetOffset.vx = 0;
    g_HighwayCameraTargetOffset.vy = 0;
    g_HighwayCameraTargetOffset.vz = 0;
    g_HighwayCameraEyeOffset.vx = 0;
    g_HighwayCameraEyeOffset.vy = 0;
    g_HighwayCameraEyeOffset.vz = -500;
    g_HighwayCameraLift = 0;
    g_HighwayCameraFixedPos = 0;
    g_HighwayCameraFixedOffset.vx = 0;
    g_HighwayCameraFixedOffset.vy = 0;
    g_HighwayCameraFixedOffset.vz = 0;
    g_HighwayPathLengthsCopy = g_HighwayPathLengths;
    g_HighwayPathOffsetsCopy = g_HighwayPathOffsets;
}

// Where the sound of a rider comes from, seen from the camera, and how much quieter the distance makes it. Uses the
// variables of HighwayCameraUpdate.
#define GET_PAN_AND_DAMPING(rider)                                                                                     \
    {                                                                                                                  \
        VectorNormal(&delta[rider], &norm[rider]);                                                                     \
        pan = g_HighwayCameraYaw + (0x400 - ratan2(norm[rider].vz, norm[rider].vx));                                   \
        if (pan > 0x800) {                                                                                             \
            pan -= 0x1000;                                                                                             \
        }                                                                                                              \
        if (pan < -0x800) {                                                                                            \
            pan += 0x1000;                                                                                             \
        }                                                                                                              \
        pan >>= 2;                                                                                                     \
        pan += AKAO_PAN_CENTER;                                                                                        \
        if (pan > AKAO_PAN_RIGHT) {                                                                                    \
            pan = AKAO_PAN_RIGHT;                                                                                      \
        }                                                                                                              \
        if (pan < 0) {                                                                                                 \
            pan = AKAO_PAN_LEFT;                                                                                       \
        }                                                                                                              \
        if (vol[rider] > 90) {                                                                                         \
            vol[rider] = 90;                                                                                           \
        }                                                                                                              \
        if (vol[rider] < 0) {                                                                                          \
            vol[rider] = 0;                                                                                            \
        }                                                                                                              \
    }

// Heights above the road
#define EYE_HEIGHT 85
#define TARGET_HEIGHT 120

#define WALL_OT_BIAS 200

// When the camera is far to one side, the wall there is sorted nearer.
#define LOWER_NEAR_WALL_BIAS(offsetX)                                                                                  \
    {                                                                                                                  \
        if (offsetX > 350) {                                                                                           \
            g_HighwayRightWallOtBias = 40;                                                                             \
        }                                                                                                              \
        if (offsetX < -350) {                                                                                          \
            g_HighwayLeftWallOtBias = 40;                                                                              \
        }                                                                                                              \
    }

void HighwayCameraUpdate(s32 trackPos) {
    // Only the place of the other locals shows these 40 bytes, and further down the 16 of unused1. The locals of
    // JetCameraUpdate would leave 8 of the 40 open.
    s32 unused0[10];
    VECTOR d;
    VECTOR n;
    VECTOR pos; // Not used: JetCameraUpdate has the same three locals and samples the track into this one.
    SVECTOR rot;
    SVECTOR outRot;
    SVECTOR eye;
    SVECTOR target;
    VECTOR unused1;
    VECTOR delta[NUM_HIGHWAY_RIDERS];
    VECTOR norm[NUM_HIGHWAY_RIDERS];
    s32 dist[NUM_HIGHWAY_RIDERS];
    s32 vol[NUM_HIGHWAY_RIDERS];
    s32 pan;
    s32 lift;
    s32 offset;
    s32 i;
    RideNode* node;
    HighwayRiderState* state;

    delta[HIGHWAY_PLAYER].vx = g_HighwayRiders[HIGHWAY_PLAYER].nodes[0]->m.t[0] - g_HighwayCameraEye.vx;
    delta[HIGHWAY_PLAYER].vy = g_HighwayRiders[HIGHWAY_PLAYER].nodes[0]->m.t[1] - g_HighwayCameraEye.vy;
    delta[HIGHWAY_PLAYER].vz = g_HighwayRiders[HIGHWAY_PLAYER].nodes[0]->m.t[2] - g_HighwayCameraEye.vz;
    dist[HIGHWAY_PLAYER] = SquareRoot0(delta[HIGHWAY_PLAYER].vx * delta[HIGHWAY_PLAYER].vx +
                                       delta[HIGHWAY_PLAYER].vy * delta[HIGHWAY_PLAYER].vy +
                                       delta[HIGHWAY_PLAYER].vz * delta[HIGHWAY_PLAYER].vz);
    vol[HIGHWAY_PLAYER] = dist[HIGHWAY_PLAYER] >> 5;
    GET_PAN_AND_DAMPING(HIGHWAY_PLAYER);
    g_HighwayEngineVolumeCopy = g_HighwayEngineVolume = AKAO_VOL_MAX - vol[HIGHWAY_PLAYER];
    HighwaySetSlotPan(pan, HIGHWAY_SFX_ACTION);
    HighwaySetSlotPan(pan, HIGHWAY_SFX_PLAYER_ENGINE);
    HighwaySetSlotVolume(g_HighwayEngineVolume, HIGHWAY_SFX_CRASH);
    HighwaySetSlotVolume(g_HighwayEngineVolume, HIGHWAY_SFX_PLAYER_ENGINE);
    g_HighwayNearestEnemyDist = 0x7FFFFFFF;
    g_HighwayNearestEnemy = 0;
    g_HighwayNearestRiderDist = dist[HIGHWAY_PLAYER];
    for (i = HIGHWAY_TRUCK; i < NUM_HIGHWAY_RIDERS; i++) {
        node = g_HighwayRiders[i].nodes[0];
        if (node == NULL) {
            continue; // nobody has this place yet; the original reads address 0
        }
        delta[i].vx = node->m.t[0] - g_HighwayCameraEye.vx;
        delta[i].vy = node->m.t[1] - g_HighwayCameraEye.vy;
        delta[i].vz = node->m.t[2] - g_HighwayCameraEye.vz;
        state = &g_HighwayRiders[i].state;
        dist[i] = SquareRoot0(delta[i].vx * delta[i].vx + delta[i].vy * delta[i].vy + delta[i].vz * delta[i].vz);
        vol[i] = dist[i] >> 5;
        if (dist[i] < g_HighwayNearestRiderDist && i > HIGHWAY_PLAYER &&
            state->common.status != HIGHWAY_RIDER_INACTIVE) {
            g_HighwayNearestRiderDist = dist[i];
        }
        if (dist[i] < g_HighwayNearestEnemyDist && i >= HIGHWAY_ENEMY0 &&
            state->common.status != HIGHWAY_RIDER_INACTIVE) {
            g_HighwayNearestEnemy = i;
            g_HighwayNearestEnemyDist = dist[i];
        }
    }
    if (g_HighwayNearestEnemy) {
        GET_PAN_AND_DAMPING(g_HighwayNearestEnemy);
        g_HighwayEnemyEngineVolume = AKAO_VOL_MAX - vol[g_HighwayNearestEnemy];
        HighwaySetSlotPan(pan, HIGHWAY_SFX_ENEMY_ENGINE);
        HighwaySetSlotVolume(g_HighwayEnemyEngineVolume, HIGHWAY_SFX_ENEMY_ENGINE);
    } else {
        HighwaySetSlotVolume(0, HIGHWAY_SFX_ENEMY_ENGINE);
    }
    g_HighwayCameraLift = 0;
    if (g_HighwayNearestRiderDist < 800) {
        g_HighwayCameraLift = (800 - g_HighwayNearestRiderDist) >> 2;
    }
    state = &g_HighwayRiders[HIGHWAY_PLAYER].state;
    lift = (state->common.z - 350000) >> 11;
    if (lift < 0) {
        lift = 0;
    }
    if (g_HighwayCameraLift < lift) {
        g_HighwayCameraLift = lift;
    }
    switch (g_HighwayCameraMode) {
    case HIGHWAY_CAMERA_FOLLOW:
        eye.vx = -(g_HighwayRiders[HIGHWAY_PLAYER].state.common.x >> 9) * 4 / 3;
        eye.vy = EYE_HEIGHT;
        eye.vz = g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 9;
        target.vx = g_HighwayRiders[HIGHWAY_PLAYER].state.common.x >> 8;
        target.vy = TARGET_HEIGHT;
        target.vz = g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 8;
        HighwayTrackSample(trackPos + eye.vz, eye.vx, &g_HighwayCameraEye, &outRot);
        HighwayTrackSamplePos(trackPos + target.vz, target.vx, &g_HighwayCameraTarget);
        g_HighwayLeftWallOtBias = 150;
        g_HighwayRightWallOtBias = 150;
        g_HighwayOtOffset = 0;
        g_HighwayCameraEye.vy -= eye.vy;
        offset = g_HighwayCameraTarget.vy - target.vy;
        g_HighwayCameraTarget.vy = lift * 2 + offset;
        break;
    case HIGHWAY_CAMERA_PATH:
        RidePathSample(g_HighwayCameraPathPos, g_HighwayCameraPath, &g_HighwayCameraOffset, 1);
        eye.vy = EYE_HEIGHT;
        target.vy = TARGET_HEIGHT;
        target.vx = g_HighwayRiders[HIGHWAY_PLAYER].state.common.x >> 8;
        target.vz = g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 8;
        eye.vz = (g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 9) + g_HighwayCameraOffset.vz;
        eye.vx = -(g_HighwayRiders[HIGHWAY_PLAYER].state.common.x >> 9) * 4 / 3 + g_HighwayCameraOffset.vx;
        HighwayTrackSample(trackPos + eye.vz, eye.vx, &g_HighwayCameraEye, &outRot);
        HighwayTrackSamplePos(trackPos + target.vz, target.vx, &g_HighwayCameraTarget);
        g_HighwayLeftWallOtBias = WALL_OT_BIAS;
        g_HighwayRightWallOtBias = WALL_OT_BIAS;
        g_HighwayCameraEye.vy -= eye.vy;
        g_HighwayCameraEye.vy -= g_HighwayCameraOffset.vy;
        g_HighwayCameraTarget.vy -= target.vy;
        g_HighwayCameraTarget.vy += lift * 2;
        LOWER_NEAR_WALL_BIAS(g_HighwayCameraOffset.vx);
        g_HighwayCameraPathPos += g_HighwayCameraPathStep;
        if (g_HighwayCameraPathPos > g_HighwayCameraPathEnd) {
            g_HighwayCameraMode = HIGHWAY_CAMERA_FOLLOW;
        }
        if (g_HighwayArcadeMode == 1) {
            if (g_HighwayCameraEye.vy >= -2899 && g_HighwayBanner == HIGHWAY_BANNER_GOAL) {
                g_HighwayOtOffset = 300;
            } else {
                g_HighwayOtOffset = 0;
            }
        }
        break;
    case HIGHWAY_CAMERA_FIXED:
        HighwayTrackSample(g_HighwayCameraFixedPos, g_HighwayCameraFixedOffset.vx + g_HighwayCameraEyeOffset.vx,
                           &g_HighwayCameraEye, &outRot);
        HighwayTrackSamplePos(trackPos + (g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 8),
                              g_HighwayRiders[HIGHWAY_PLAYER].state.common.x >> 8, &g_HighwayCameraTarget);
        g_HighwayLeftWallOtBias = WALL_OT_BIAS;
        g_HighwayRightWallOtBias = WALL_OT_BIAS;
        g_HighwayCameraEye.vy -= g_HighwayCameraFixedOffset.vy;
        g_HighwayCameraOffset.vx = g_HighwayCameraEyeOffset.vx;
        g_HighwayCameraOffset.vy = g_HighwayCameraEyeOffset.vy;
        g_HighwayCameraOffset.vz = g_HighwayCameraEyeOffset.vz;
        LOWER_NEAR_WALL_BIAS(g_HighwayCameraEyeOffset.vx);
        break;
    case HIGHWAY_CAMERA_OFFSET:
        HighwayTrackSample(trackPos + g_HighwayCameraEyeOffset.vz, g_HighwayCameraEyeOffset.vx, &g_HighwayCameraEye,
                           &outRot);
        HighwayTrackSamplePos(trackPos + g_HighwayCameraTargetOffset.vz +
                                  (g_HighwayRiders[HIGHWAY_PLAYER].state.common.z >> 8),
                              g_HighwayCameraTargetOffset.vx, &g_HighwayCameraTarget);
        g_HighwayLeftWallOtBias = WALL_OT_BIAS;
        g_HighwayRightWallOtBias = WALL_OT_BIAS;
        g_HighwayCameraTarget.vy += g_HighwayCameraTargetOffset.vy;
        g_HighwayCameraEye.vy += g_HighwayCameraEyeOffset.vy;
        g_HighwayCameraOffset.vx = g_HighwayCameraEyeOffset.vx;
        g_HighwayCameraOffset.vy = g_HighwayCameraEyeOffset.vy;
        g_HighwayCameraOffset.vz = g_HighwayCameraEyeOffset.vz;
        LOWER_NEAR_WALL_BIAS(g_HighwayCameraEyeOffset.vx);
        break;
    }
    d.vx = g_HighwayCameraTarget.vx - g_HighwayCameraEye.vx;
    d.vy = g_HighwayCameraTarget.vy - (g_HighwayCameraEye.vy - g_HighwayCameraLift);
    d.vz = g_HighwayCameraTarget.vz - g_HighwayCameraEye.vz;
    g_HighwayCameraPos.vx = g_HighwayCameraTarget.vx;
    g_HighwayCameraPos.vy = g_HighwayCameraTarget.vy - (g_HighwayCameraLift >> 1);
    g_HighwayCameraPos.vz = g_HighwayCameraTarget.vz;
    if (SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz) > 0x1000) {
        VectorNormal(&d, &n);
        rot.vx = ratan2(n.vy, SquareRoot0(n.vx * n.vx + n.vz * n.vz));
        rot.vy = ratan2(n.vz, n.vx) - 0x400;
        rot.vz = 0;
    } else {
        rot.vx = ratan2(d.vy, SquareRoot0(d.vx * d.vx + d.vz * d.vz));
        rot.vy = ratan2(d.vz, d.vx) - 0x400;
        rot.vz = 0;
    }
    g_HighwayCameraMatrices->translation.t[0] = d.vx;
    g_HighwayCameraMatrices->translation.t[1] = d.vy;
    g_HighwayCameraMatrices->translation.t[2] = d.vz;
    g_HighwayCameraMatrices->rollAngle.vz = -outRot.vz;
    g_HighwayCameraRolled = g_HighwayCameraMatrices->rollAngle.vz != 0;
    RotMatrix(&g_HighwayCameraMatrices->rollAngle, &g_HighwayCameraMatrices->roll);
    RotMatrix(&rot, &g_HighwayCameraMatrices->rotation);
    CompMatrix(&g_HighwayCameraMatrices->rotation, &g_HighwayCameraMatrices->translation,
               &g_HighwayCameraMatrices->view);
    CompMatrix(&g_HighwayCameraMatrices->rotation, &g_HighwayCameraMatrices->translation,
               &g_HighwayCameraMatrices->levelView);
    CompMatrix(&g_HighwayCameraMatrices->roll, &g_HighwayCameraMatrices->view, &g_HighwayCameraMatrices->view);
    g_HighwayCameraYaw = rot.vy;
}

// Empty in the game, and nothing calls it.
void HighwayCameraHook(void) {}

void HighwayCameraSetPath(s32 pathIndex, u8 mode, s32 step) {
    g_HighwayCameraMode = mode;
    HighwayPathLoad(pathIndex);
    g_HighwayCameraPathPos = 0;
    g_HighwayCameraPathStep = step;
    g_HighwayCameraPath = g_HighwayPath;
    g_HighwayCameraPathEnd = (g_HighwayPathLen - 1) * RIDE_PATH_POINT - 1;
}

// Find a path in the data file for HighwayCameraSetPath and HighwayRiderSetPath, like JetObjectPathLoad.
void HighwayPathLoad(u8 pathIndex) {
    s32* lengths;
    s32* offsets;
    s32 offset;

    lengths = g_HighwayPathLengths;
    offsets = g_HighwayPathOffsets;
    g_HighwayPathLen = lengths[pathIndex];
    offset = offsets[pathIndex];
    // The offsets count bytes.
    g_HighwayPath = (SVECTOR*)(g_HighwayPathData + offset);
}

#include "../ride_path.inc"
