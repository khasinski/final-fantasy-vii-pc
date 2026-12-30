//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <host/enhancements.h>
#include <libetc.h>
#include "field/field_private.h"

#define JUMP_GRAVITY (-16000) // what jumping adds to the vertical speed every frame
#define MAX_TALK_ANGLE 64     // to either side of the direction of the player, 256 to the full turn
#define NO_TALK 256

// One frame on a ladder, towards its start or its end. Past the last step the entity gets off.
#define LADDER_STEP_BACK(entity)                                                                                       \
    if (!(entity).moveStep) {                                                                                          \
        (entity).actionState = ACTION_DONE;                                                                            \
    } else {                                                                                                           \
        (entity).moveStep--;                                                                                           \
        (entity).animCurrentFrame -= (entity).animSpeed;                                                               \
        if ((entity).animCurrentFrame < 0) {                                                                           \
            (entity).animCurrentFrame = (entity).animLastFrame << ANIM_FRAME_SHIFT;                                    \
        }                                                                                                              \
    }

#define LADDER_STEP_FORWARD(entity)                                                                                    \
    if ((entity).moveStep == (entity).moveSteps) {                                                                     \
        (entity).posI = (entity).moveEndI;                                                                             \
        (entity).actionState = ACTION_DONE;                                                                            \
    } else {                                                                                                           \
        (entity).moveStep++;                                                                                           \
        (entity).animCurrentFrame += (entity).animSpeed;                                                               \
        if ((entity).animCurrentFrame > ((entity).animLastFrame << ANIM_FRAME_SHIFT)) {                                \
            (entity).animCurrentFrame = 0;                                                                             \
        }                                                                                                              \
    }

// In FieldEntityWalkmeshCross: the way over this edge of the triangle is closed.
#define STOP_AT_EDGE(edge)                                                                                             \
    blockedEdge->vx = vectors[edge].vx;                                                                                \
    blockedEdge->vy = vectors[edge].vy;                                                                                \
    blockedEdge->vz = vectors[edge].vz;                                                                                \
    if (vectors[edge].vx * testProbe->vx + vectors[edge].vy * testProbe->vy >= 0) {                                    \
        result = 8;                                                                                                    \
    } else {                                                                                                           \
        result = -8;                                                                                                   \
    }                                                                                                                  \
    g_BlockedTriangle = *triangleId;                                                                                   \
    g_BlockedEdge = edge

// arcsin(x / 128), 256 to the full turn, for angles up to 45 degrees.
s16 g_DirAngleTable[130] = {
    0,  0,  1,  1,  1,  2,  2,  2,  3,  3,  3,  4,  4,  4,  4,  5,  5,  5,  6,  6,  6,  7,  7,  7,  8,  8,
    8,  9,  9,  9,  10, 10, 10, 11, 11, 11, 12, 12, 12, 13, 13, 13, 14, 14, 14, 15, 15, 15, 16, 16, 16, 17,
    17, 17, 18, 18, 18, 19, 19, 20, 20, 20, 21, 21, 21, 22, 22, 22, 23, 23, 24, 24, 24, 25, 25, 26, 26, 26,
    27, 27, 28, 28, 28, 29, 29, 30, 30, 30, 31, 31, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
};

s16 g_FieldSinCosTable[256][2];
SVECTOR* g_WalkmeshTriangles;
u16 g_BlockedTriangle; // only written, like g_BlockedEdge
FieldWalkmeshAccess* g_WalkmeshAccesses;
s16 g_BlockedEdge;

static void FieldEntityVectorSub(VECTOR* res, SVECTOR* v1, SVECTOR* v2);
static s32 FieldEntityCalculateZ(VECTOR* edge1, VECTOR* edge2, VECTOR* point, SVECTOR* anchor);

void FieldEntityInitPos(void) {
    VECTOR edge1;
    VECTOR edge2;
    VECTOR point;
    s16 i;

    if (!g_FieldState.characterLock) {
        g_PlayerModelId = g_FieldState.pcModelId;
        g_FieldEntity[g_PlayerModelId].posI = g_FieldState.pcPosI;
        if (g_FieldState.pcPosX == NO_POSITION) {
            g_FieldEntity[g_PlayerModelId].posX =
                TO_FIXED((g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3].vx +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 1].vx +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 2].vx) /
                         3);
            g_FieldEntity[g_PlayerModelId].posY =
                TO_FIXED((g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3].vy +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 1].vy +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 2].vy) /
                         3);
            g_FieldEntity[g_PlayerModelId].posZ =
                TO_FIXED((g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3].vz +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 1].vz +
                          g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 2].vz) /
                         3);
        } else {
            g_FieldEntity[g_PlayerModelId].posX = TO_FIXED(g_FieldState.pcPosX);
            g_FieldEntity[g_PlayerModelId].posY = TO_FIXED(g_FieldState.pcPosY);
            FieldEntityVectorSub(&edge1, &g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 1],
                                 &g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3]);
            FieldEntityVectorSub(&edge2, &g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 2],
                                 &g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3 + 1]);
            point.vx = g_FieldState.pcPosX;
            point.vy = g_FieldState.pcPosY;
            g_FieldEntity[g_PlayerModelId].posZ = TO_FIXED(FieldEntityCalculateZ(
                &edge1, &edge2, &point, &g_WalkmeshTriangles[g_FieldEntity[g_PlayerModelId].posI * 3]));
        }
        g_FieldEntity[g_PlayerModelId].solidRange = (34 * g_FieldState.currentFieldScale) >> 9;
        g_FieldEntity[g_PlayerModelId].moveSpeed = g_FieldState.currentFieldScale << 10 >> 9;
        g_FieldEntity[g_PlayerModelId].animSpeed = ANIM_SPEED_ONE;
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        g_FieldEntity[i].moveDirAdd = 0;
    }
}

// Reads the keys from g_FieldState, the parameter is not used.
static void FieldEntityAddRotate(u32 activeKeys, s16 modelId) {
    if (!g_FieldState.characterLock) {
        if (g_FieldState.activeKeys & PAD_R1) {
            g_FieldEntity[modelId].moveDirAdd = 224;
        } else if (g_FieldState.activeKeys & PAD_L1) {
            g_FieldEntity[modelId].moveDirAdd = 32;
        } else {
            g_FieldEntity[modelId].moveDirAdd = 0;
        }
    }
}

static void FieldEntityAnimationUpdate(s32 modelId) {
    u8 modelEntryId;
    FieldModel* model;
    FieldModelAnimation* anims;

    modelEntryId = g_FieldModelLoaderData[modelId].modelEntryIndex;
    if (modelEntryId != NO_MODEL) {
        model = &MODEL_LIST(g_FieldModelData)[modelEntryId];
        anims = GET_ANIMATIONS(model);
        if (!g_FieldState.suspendWalkAndAnim) {
            g_FieldEntity[modelId].animCurrentFrame += g_FieldEntity[modelId].animSpeed;
            if (modelId == g_PlayerModelId && !g_FieldState.characterLock) {
                g_FieldEntity[modelId].animLastFrame = anims[g_FieldEntity[modelId].activeAnimId].frameCount - 1;
                if (g_FieldEntity[modelId].animCurrentFrame >
                    (g_FieldEntity[modelId].animLastFrame << ANIM_FRAME_SHIFT)) {
                    g_FieldEntity[modelId].animCurrentFrame = 0;
                }
            } else {
                if (g_FieldEntity[modelId].animCurrentFrame >
                    (g_FieldEntity[modelId].animLastFrame << ANIM_FRAME_SHIFT)) {
                    g_FieldEntity[modelId].animCurrentFrame = g_FieldEntity[modelId].animLastFrame << ANIM_FRAME_SHIFT;
                }
            }
        }
    }
}

static s32 FieldEntityMove(s16 modelId);
static s32 FieldEntityAutoMove(FieldEntity* data, s16 targetRadius);

void FieldEntityMovementUpdate(u32 activeKeys) {
    s16 i;
    VECTOR edge1, edge2, point;
    s32 ok;
    s32 distance;

    for (i = 0; i < g_FieldState.modelCount; i++) {
        u8 modelEntryId = g_FieldModelLoaderData[i].modelEntryIndex;
        if (modelEntryId != NO_MODEL) {
            FieldModel* model = &MODEL_LIST(g_FieldModelData)[modelEntryId];
            if (g_FieldEntity[i].visible == 1) {
                model->visible = 1;
            } else {
                model->visible = 0;
            }
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        switch (g_FieldEntity[i].turnType) {
        case OMODE_INSTANT:
            break;
        case OMODE_LINEAR:
            g_FieldEntity[i].dir = FieldCalcLinearStep(g_FieldEntity[i].turnStart, g_FieldEntity[i].turnEnd,
                                                       g_FieldEntity[i].turnSteps, g_FieldEntity[i].turnStep);
            if (g_FieldEntity[i].turnStep == g_FieldEntity[i].turnSteps) {
                g_FieldEntity[i].turnType = OMODE_DONE;
            } else {
                g_FieldEntity[i].turnStep++;
            }
            break;
        case OMODE_SMOOTH:
            g_FieldEntity[i].dir = FieldCalcEaseInOut(g_FieldEntity[i].turnStart, g_FieldEntity[i].turnEnd,
                                                      g_FieldEntity[i].turnSteps, g_FieldEntity[i].turnStep);
            if (g_FieldEntity[i].turnStep == g_FieldEntity[i].turnSteps) {
                g_FieldEntity[i].turnType = OMODE_DONE;
            } else {
                g_FieldEntity[i].turnStep++;
            }
            break;
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        switch (g_FieldEntity[i].offsetType) {
        case OMODE_INSTANT:
            break;
        case OMODE_LINEAR:
            g_FieldEntity[i].offsetX = FieldCalcLinearStep(g_FieldEntity[i].offsetStartX, g_FieldEntity[i].offsetEndX,
                                                           g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            g_FieldEntity[i].offsetY = FieldCalcLinearStep(g_FieldEntity[i].offsetStartY, g_FieldEntity[i].offsetEndY,
                                                           g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            g_FieldEntity[i].offsetZ = FieldCalcLinearStep(g_FieldEntity[i].offsetStartZ, g_FieldEntity[i].offsetEndZ,
                                                           g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            if (g_FieldEntity[i].offsetStep == g_FieldEntity[i].offsetSteps) {
                g_FieldEntity[i].offsetType = OMODE_DONE;
            } else {
                g_FieldEntity[i].offsetStep++;
            }
            if (i == g_PlayerModelId) {
                FieldEntityLineClear(g_FieldLines);
            }
            break;
        case OMODE_SMOOTH:
            g_FieldEntity[i].offsetX = FieldCalcEaseInOut(g_FieldEntity[i].offsetStartX, g_FieldEntity[i].offsetEndX,
                                                          g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            g_FieldEntity[i].offsetY = FieldCalcEaseInOut(g_FieldEntity[i].offsetStartY, g_FieldEntity[i].offsetEndY,
                                                          g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            g_FieldEntity[i].offsetZ = FieldCalcEaseInOut(g_FieldEntity[i].offsetStartZ, g_FieldEntity[i].offsetEndZ,
                                                          g_FieldEntity[i].offsetSteps, g_FieldEntity[i].offsetStep);
            if (g_FieldEntity[i].offsetStep == g_FieldEntity[i].offsetSteps) {
                g_FieldEntity[i].offsetType = OMODE_DONE;
            } else {
                g_FieldEntity[i].offsetStep++;
            }
            if (i == g_PlayerModelId) {
                FieldEntityLineClear(g_FieldLines);
            }
            break;
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (g_FieldEntity[i].scriptedMoveMode == SMODE_NONE) {
            if (i == g_PlayerModelId) {
                if (g_FieldState.characterLock == 1) {
                    FieldEntityAnimationUpdate(i);
                    continue;
                }
                FieldEntityAddRotate(activeKeys, i);
                g_FieldEntity[g_PlayerModelId].activeAnimId = g_FieldState.idleAnimId;
                if (HostFieldShouldRun(activeKeys & PAD_CROSS)) {
                    if (!g_FieldState.backgroundMovieEnabled) {
                        g_FieldEntity[g_PlayerModelId].moveSpeed = g_FieldState.currentFieldScale << 12 >> 9;
                    } else {
                        g_FieldEntity[g_PlayerModelId].moveSpeed = (6144 * g_FieldState.currentFieldScale) >> 9;
                    }
                } else if (!g_FieldState.backgroundMovieEnabled) {
                    g_FieldEntity[g_PlayerModelId].moveSpeed = g_FieldState.currentFieldScale << 10 >> 9;
                } else {
                    g_FieldEntity[g_PlayerModelId].moveSpeed = (3072 * g_FieldState.currentFieldScale) >> 10;
                }
                if (activeKeys & (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)) {
                    if (activeKeys & PAD_UP) {
                        g_FieldEntity[i].moveDir = 0;
                        if (activeKeys & PAD_LEFT) {
                            g_FieldEntity[i].moveDir = 32;
                        }
                        if (activeKeys & PAD_RIGHT) {
                            g_FieldEntity[i].moveDir = 224;
                        }
                    } else if (activeKeys & PAD_DOWN) {
                        g_FieldEntity[i].moveDir = 128;
                        if (activeKeys & PAD_LEFT) {
                            g_FieldEntity[i].moveDir = 96;
                        }
                        if (activeKeys & PAD_RIGHT) {
                            g_FieldEntity[i].moveDir = 160;
                        }
                    } else {
                        if (activeKeys & PAD_RIGHT) {
                            g_FieldEntity[i].moveDir = 192;
                        }
                        if (activeKeys & PAD_LEFT) {
                            g_FieldEntity[i].moveDir = 64;
                        }
                    }
                    g_FieldEntity[i].moveDir += g_FieldTriggers->controlDirection + g_FieldEntity[i].moveDirAdd;
                    ok = FieldEntityMove(i);
                    if (!g_FieldEntity[i].dirLock) {
                        g_FieldEntity[i].dir = g_FieldEntity[i].moveDir;
                    }
                    if (g_FieldState.eventCmd != EVTCMD_FIELD_MAP_CHANGE && ok == 1) {
                        FieldBattleCheck();
                    }
                }
            }
            FieldEntityAnimationUpdate(i);
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (g_FieldEntity[i].scriptedMoveMode == SMODE_WALK && g_FieldState.suspendWalkAndAnim != 1) {
            g_FieldEntity[i].moveDirAdd = 0;

            if (!FieldEntityAutoMove(&g_FieldEntity[i], g_FieldEntity[i].actionArg)) {
                g_FieldEntity[i].actionState = ACTION_DONE;
            } else {
                g_FieldEntity[i].actionState = ACTION_RUNNING;
                FieldEntityMove(i);
                if (!g_FieldEntity[i].dirLock) {
                    g_FieldEntity[i].dir = g_FieldEntity[i].moveDir;
                }
            }
            FieldEntityAnimationUpdate(i);
            if (i == g_PlayerModelId) {
                FieldEntityLineClear(g_FieldLines);
            }
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (g_FieldEntity[i].scriptedMoveMode == SMODE_JUMP) {
            if (g_FieldEntity[i].actionState == ACTION_START) {
                g_FieldEntity[i].moveDirAdd = 0;
                g_FieldEntity[i].moveStartX = g_FieldEntity[i].posX;
                g_FieldEntity[i].moveStartY = g_FieldEntity[i].posY;
                g_FieldEntity[i].moveStartZ = g_FieldEntity[i].posZ;
                FieldEntityVectorSub(&edge1, &g_WalkmeshTriangles[g_FieldEntity[i].moveEndI * 3 + 1],
                                     &g_WalkmeshTriangles[g_FieldEntity[i].moveEndI * 3]);
                FieldEntityVectorSub(&edge2, &g_WalkmeshTriangles[g_FieldEntity[i].moveEndI * 3 + 2],
                                     &g_WalkmeshTriangles[g_FieldEntity[i].moveEndI * 3 + 1]);
                point.vx = g_FieldEntity[i].moveEndX / 4096;
                point.vy = g_FieldEntity[i].moveEndY / 4096;
                g_FieldEntity[i].moveEndZ = TO_FIXED(
                    FieldEntityCalculateZ(&edge1, &edge2, &point, &g_WalkmeshTriangles[g_FieldEntity[i].moveEndI * 3]));
                g_FieldEntity[i].jumpSpeed =
                    (g_FieldEntity[i].moveEndZ - g_FieldEntity[i].moveStartZ) / g_FieldEntity[i].moveSteps -
                    JUMP_GRAVITY * g_FieldEntity[i].moveSteps / 2;
                g_FieldEntity[i].moveStep = 0;
                g_FieldEntity[i].actionState = ACTION_RUNNING;
            } else {
                if (g_FieldEntity[i].moveSteps == g_FieldEntity[i].moveStep) {
                    g_FieldEntity[i].posI = g_FieldEntity[i].moveEndI;
                    g_FieldEntity[i].actionState = ACTION_DONE;
                } else {
                    g_FieldEntity[i].moveStep++;
                    g_FieldEntity[i].posX = FieldCalcLinearStep(g_FieldEntity[i].moveStartX, g_FieldEntity[i].moveEndX,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posY = FieldCalcLinearStep(g_FieldEntity[i].moveStartY, g_FieldEntity[i].moveEndY,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posZ = g_FieldEntity[i].moveStep * g_FieldEntity[i].jumpSpeed +
                                            g_FieldEntity[i].moveStep * JUMP_GRAVITY * g_FieldEntity[i].moveStep / 2 +
                                            g_FieldEntity[i].moveStartZ;
                }
            }
            FieldEntityAnimationUpdate(i);
            if (i == g_PlayerModelId) {
                FieldEntityLineClear(g_FieldLines);
            }
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (g_FieldEntity[i].scriptedMoveMode == SMODE_LADDER_V) {
            if (g_FieldModelLoaderData[i].modelEntryIndex != NO_MODEL) {
                FieldModel* model = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[i].modelEntryIndex];
                FieldModelAnimation* anims = GET_ANIMATIONS(model);

                if (g_FieldEntity[i].actionState == ACTION_START) {
                    g_FieldEntity[i].moveDirAdd = 0;
                    g_FieldEntity[i].moveStartX = g_FieldEntity[i].posX;
                    g_FieldEntity[i].moveStartY = g_FieldEntity[i].posY;
                    g_FieldEntity[i].moveStartZ = g_FieldEntity[i].posZ;
                    edge1.vx = (g_FieldEntity[i].moveEndX - g_FieldEntity[i].moveStartX) / 4096;
                    edge1.vy = (g_FieldEntity[i].moveEndY - g_FieldEntity[i].moveStartY) / 4096;
                    edge1.vz = (g_FieldEntity[i].moveEndZ - g_FieldEntity[i].moveStartZ) / 4096;
                    distance = SquareRoot0(edge1.vx * edge1.vx + edge1.vy * edge1.vy + edge1.vz * edge1.vz);
                    distance /= 4;
                    g_FieldEntity[i].moveSteps = distance;
                    g_FieldEntity[i].moveStep = 0;
                    g_FieldEntity[i].actionState = ACTION_RUNNING;
                    g_FieldEntity[i].animLastFrame = anims[g_FieldEntity[i].activeAnimId].frameCount - 1;

                    if (i == g_PlayerModelId) {
                        FieldEntityLineClear(g_FieldLines);
                    }
                } else {
                    if (i == g_PlayerModelId && !g_FieldState.characterLock) {
                        if (!g_FieldEntity[i].actionArg) {
                            if (activeKeys & PAD_UP) {
                                LADDER_STEP_BACK(g_FieldEntity[i]);
                            }
                            if (activeKeys & PAD_DOWN) {
                                LADDER_STEP_FORWARD(g_FieldEntity[i]);
                            }
                        } else {
                            if (activeKeys & PAD_DOWN) {
                                LADDER_STEP_BACK(g_FieldEntity[i]);
                            }
                            if (activeKeys & PAD_UP) {
                                LADDER_STEP_FORWARD(g_FieldEntity[i]);
                            }
                        }
                    } else {
                        LADDER_STEP_FORWARD(g_FieldEntity[i]);
                    }
                    g_FieldEntity[i].posX = FieldCalcLinearStep(g_FieldEntity[i].moveStartX, g_FieldEntity[i].moveEndX,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posY = FieldCalcLinearStep(g_FieldEntity[i].moveStartY, g_FieldEntity[i].moveEndY,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posZ = FieldCalcLinearStep(g_FieldEntity[i].moveStartZ, g_FieldEntity[i].moveEndZ,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                }
            }
        }
    }
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (g_FieldEntity[i].scriptedMoveMode == SMODE_LADDER_H) {
            if (g_FieldModelLoaderData[i].modelEntryIndex != NO_MODEL) {
                FieldModel* model = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[i].modelEntryIndex];
                FieldModelAnimation* anims = GET_ANIMATIONS(model);

                if (g_FieldEntity[i].actionState == ACTION_START) {
                    g_FieldEntity[i].moveDirAdd = 0;
                    g_FieldEntity[i].moveStartX = g_FieldEntity[i].posX;
                    g_FieldEntity[i].moveStartY = g_FieldEntity[i].posY;
                    g_FieldEntity[i].moveStartZ = g_FieldEntity[i].posZ;
                    edge1.vx = (g_FieldEntity[i].moveEndX - g_FieldEntity[i].moveStartX) / 4096;
                    edge1.vy = (g_FieldEntity[i].moveEndY - g_FieldEntity[i].moveStartY) / 4096;
                    edge1.vz = (g_FieldEntity[i].moveEndZ - g_FieldEntity[i].moveStartZ) / 4096;
                    distance = SquareRoot0(edge1.vx * edge1.vx + edge1.vy * edge1.vy + edge1.vz * edge1.vz);
                    g_FieldEntity[i].moveSteps = distance / 4;
                    g_FieldEntity[i].moveStep = 0;
                    g_FieldEntity[i].actionState = ACTION_RUNNING;
                    g_FieldEntity[i].animLastFrame = anims[g_FieldEntity[i].activeAnimId].frameCount - 1;

                    if (i == g_PlayerModelId) {
                        FieldEntityLineClear(g_FieldLines);
                    }
                } else {
                    if (i == g_PlayerModelId && !g_FieldState.characterLock) {
                        if (!g_FieldEntity[i].actionArg) {
                            if (activeKeys & PAD_LEFT) {
                                LADDER_STEP_BACK(g_FieldEntity[i]);
                            }
                            if (activeKeys & PAD_RIGHT) {
                                LADDER_STEP_FORWARD(g_FieldEntity[i]);
                            }
                        } else {
                            if (activeKeys & PAD_RIGHT) {
                                LADDER_STEP_BACK(g_FieldEntity[i]);
                            }
                            if (activeKeys & PAD_LEFT) {
                                LADDER_STEP_FORWARD(g_FieldEntity[i]);
                            }
                        }
                    } else {
                        LADDER_STEP_FORWARD(g_FieldEntity[i]);
                    }
                    g_FieldEntity[i].posX = FieldCalcLinearStep(g_FieldEntity[i].moveStartX, g_FieldEntity[i].moveEndX,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posY = FieldCalcLinearStep(g_FieldEntity[i].moveStartY, g_FieldEntity[i].moveEndY,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                    g_FieldEntity[i].posZ = FieldCalcLinearStep(g_FieldEntity[i].moveStartZ, g_FieldEntity[i].moveEndZ,
                                                                g_FieldEntity[i].moveSteps, g_FieldEntity[i].moveStep);
                }
            }
        }
    }
}

static void FieldEntityGatewayMapLoad(FieldGateway* gateway) {
    g_FieldState.eventCmd = EVTCMD_FIELD_MAP_CHANGE;
    g_FieldState.eventCmdParam = gateway->fieldMapId;
    g_FieldState.pcPosX = gateway->destFieldPos.vx;
    g_FieldState.pcPosY = gateway->destFieldPos.vy;
    g_FieldState.pcPosI = gateway->pcPosI;
    g_FieldState.pcDirection = gateway->pcDirection;
}

void FieldEntityCheckTalk(void) {
    VECTOR start;
    VECTOR target;
    s16 diffs[16];
    s32 distance;
    s32 i;
    s16 modelId;
    s16 bestDiff;

    if ((g_FieldState.activeKeys & PAD_CIRCLE) && !(g_FieldState.activeKeysPrev & PAD_CIRCLE)) {
        start.vx = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posX);
        start.vy = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posY);
        start.vz = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posZ);
        for (i = 0; i < g_FieldState.modelCount; i++) {
            diffs[i] = NO_TALK;
            if (i != g_PlayerModelId && !g_FieldEntity[i].talkOff) {
                target.vx = FROM_FIXED(g_FieldEntity[i].posX);
                target.vy = FROM_FIXED(g_FieldEntity[i].posY);
                target.vz = FROM_FIXED(g_FieldEntity[i].posZ);
                if ((start.vx != target.vx || start.vy != target.vy) && start.vz - target.vz > -256 &&
                    start.vz - target.vz < 256) {
                    diffs[i] =
                        (g_FieldEntity[g_PlayerModelId].dir - FieldEntityDirByVec(&start, &target, &distance)) & 0xFF;
                    if (diffs[i] > FULL_TURN / 2) {
                        diffs[i] = FULL_TURN - diffs[i];
                    }
                    if (distance >= g_FieldEntity[i].talkRange + g_FieldEntity[g_PlayerModelId].solidRange) {
                        diffs[i] = NO_TALK;
                    }
                }
            }
        }
        modelId = g_PlayerModelId;
        bestDiff = MAX_TALK_ANGLE;
        for (i = 0; i < g_FieldState.modelCount; i++) {
            if (diffs[i] < bestDiff) {
                bestDiff = diffs[i];
                modelId = i;
            }
        }
        if (modelId != g_PlayerModelId) {
            s32 limit = MAX_TALK_ANGLE; // without limit and request the code differs
            if (bestDiff != limit) {    // always true here
                u8 request = 1;
                g_FieldEntity[modelId].requestTalkScript = request;
            }
        }
    }
}

static s16 FieldEntityGetDirVectorX(u8 angle) { return g_FieldSinCosTable[angle][0]; }

s32 FieldEntityGetDirVectorY(u8 angle) { return g_FieldSinCosTable[angle][1]; }

u8 FieldEntityDirByVec(VECTOR* start, VECTOR* target, s32* distance) {
    u8 angle;
    s32 dy;
    s32 dx;

    dx = target->vx - start->vx;
    dy = target->vy - start->vy;
    *distance = dx * dx + dy * dy;
    *distance = SquareRoot0(*distance);
    dx = (dx << 12) / *distance / 32;
    dy = (dy << 12) / *distance / 32;
    if (dx * dx > dy * dy) {
        if (dx > 0) {
            if (dy > 0) {
                angle = g_DirAngleTable[dy];
            } else {
                angle = FULL_TURN - g_DirAngleTable[-dy];
            }
        } else {
            if (dy > 0) {
                angle = FULL_TURN / 2 - g_DirAngleTable[dy];
            } else {
                angle = g_DirAngleTable[-dy] + FULL_TURN / 2;
            }
        }
    } else {
        if (dy > 0) {
            if (dx > 0) {
                angle = FULL_TURN / 4 - g_DirAngleTable[dx];
            } else {
                angle = FULL_TURN / 2 - (FULL_TURN / 4 - g_DirAngleTable[-dx]);
            }
        } else {
            if (dx > 0) {
                angle = FULL_TURN - (FULL_TURN / 4 - g_DirAngleTable[dx]);
            } else {
                angle = FULL_TURN / 4 - g_DirAngleTable[-dx] + FULL_TURN / 2;
            }
        }
    }
    return angle - FULL_TURN * 3 / 4;
}

static s32 FieldEntityAutoMove(FieldEntity* data, s16 targetRadius) {
    VECTOR start;
    VECTOR target;
    s32 distanceSq;
    s32 stepDistanceSq;
    s32 dx;
    s32 dy;
    s32 thresholdSq;

    start.vx = FROM_FIXED(data->posX);
    start.vy = FROM_FIXED(data->posY);
    target.vx = FROM_FIXED(data->moveEndX);
    target.vy = FROM_FIXED(data->moveEndY);
    dx = target.vx - start.vx;
    dy = target.vy - start.vy;
    distanceSq = dx * dx + dy * dy;
    thresholdSq = (data->solidRange + targetRadius) * (data->solidRange + targetRadius) + 4096;
    if (targetRadius && distanceSq <= thresholdSq) {
        return 0;
    }
    stepDistanceSq = (data->moveSpeed * data->moveSpeed) >> 16;
    if (distanceSq < stepDistanceSq || distanceSq < 4) {
        data->posX = data->moveEndX;
        data->posY = data->moveEndY;
        return 0;
    }
    data->moveDir = FieldEntityDirByVec(&start, &target, &distanceSq) - data->moveDirAdd;
    return 1;
}

// Goes from triangle to triangle to testPoint and sets its height. Returns 0 if the way is open; else 8 or -8, the turn
// that brings the direction testProbe closer to the closed edge, to be subtracted from MoveDir.
static s32 FieldEntityWalkmeshCross(u16* triangleId, VECTOR* testPoint, VECTOR* testProbe, VECTOR* blockedEdge) {
    VECTOR* vectors = (VECTOR*)getScratchAddr(0);
    s16 access;
    s32 cross1, cross2, cross3;
    s32 result = 0;

    vectors[3].vx = testPoint->vx / 4096;
    vectors[3].vy = testPoint->vy / 4096;
    vectors[3].vz = 0;
    g_BlockedTriangle = 0xFFFF;

    while (1) {
        FieldEntityVectorSub(&vectors[0], &g_WalkmeshTriangles[*triangleId * 3 + 1],
                             &g_WalkmeshTriangles[*triangleId * 3]);
        FieldEntityVectorSub(&vectors[1], &g_WalkmeshTriangles[*triangleId * 3 + 2],
                             &g_WalkmeshTriangles[*triangleId * 3 + 1]);
        FieldEntityVectorSub(&vectors[2], &g_WalkmeshTriangles[*triangleId * 3],
                             &g_WalkmeshTriangles[*triangleId * 3 + 2]);

        cross1 = (vectors[3].vx - g_WalkmeshTriangles[*triangleId * 3].vx) * vectors[0].vy -
                 (vectors[3].vy - g_WalkmeshTriangles[*triangleId * 3].vy) * vectors[0].vx;
        cross2 = (vectors[3].vx - g_WalkmeshTriangles[*triangleId * 3 + 1].vx) * vectors[1].vy -
                 (vectors[3].vy - g_WalkmeshTriangles[*triangleId * 3 + 1].vy) * vectors[1].vx;
        cross3 = (vectors[3].vx - g_WalkmeshTriangles[*triangleId * 3 + 2].vx) * vectors[2].vy -
                 (vectors[3].vy - g_WalkmeshTriangles[*triangleId * 3 + 2].vy) * vectors[2].vx;

        if (cross1 >= 0 && cross2 >= 0 && cross3 >= 0) {
            break;
        }
        if (cross1 < 0) {
            access = g_WalkmeshAccesses[*triangleId].access1;
            if (access >= 0 && !((g_FieldState.blockedAccesses[access >> 3] >> (access % 8)) & 1)) {
                *triangleId = access;
            } else {
                STOP_AT_EDGE(0);
                break;
            }
        } else if (cross2 < 0) {
            access = g_WalkmeshAccesses[*triangleId].access2;
            if (access >= 0 && !((g_FieldState.blockedAccesses[access >> 3] >> (access % 8)) & 1)) {
                *triangleId = access;
            } else {
                STOP_AT_EDGE(1);
                break;
            }
        } else if (cross3 < 0) {
            access = g_WalkmeshAccesses[*triangleId].access3;
            if (access >= 0 && !((g_FieldState.blockedAccesses[access >> 3] >> (access % 8)) & 1)) {
                *triangleId = access;
            } else {
                STOP_AT_EDGE(2);
                break;
            }
        }
    }
    testPoint->vz = FieldEntityCalculateZ(&vectors[0], &vectors[1], &vectors[3], &g_WalkmeshTriangles[*triangleId * 3]);
    return result;
}

static void FieldEntityVectorSub(VECTOR* res, SVECTOR* v1, SVECTOR* v2) {
    res->vx = v1->vx - v2->vx;
    res->vy = v1->vy - v2->vy;
    res->vz = v1->vz - v2->vz;
}

static s32 FieldEntityCalculateZ(VECTOR* edge1, VECTOR* edge2, VECTOR* point, SVECTOR* anchor) {
    VECTOR normal;

    normal.vx = -edge1->vy * edge2->vz + edge2->vy * edge1->vz;
    normal.vy = -edge1->vz * edge2->vx + edge1->vx * edge2->vz;
    normal.vz = -edge1->vx * edge2->vy + edge2->vx * edge1->vy;
    edge1->vx = anchor->vx;
    edge1->vy = anchor->vy;
    edge1->vz = anchor->vz;

    return (normal.vx * edge1->vx + normal.vy * edge1->vy + normal.vz * edge1->vz - normal.vx * point->vx -
            normal.vy * point->vy) /
           normal.vz;
}

static s32 FieldEntityCollisionCheck(s16 modelId, VECTOR* pos);
static s32 FieldEntityLineCheck(FieldEntity* entity, FieldLine* lines, VECTOR* pos);
static void FieldEntityGatewayCheck(FieldEntity* entity, FieldGateway* gateways, VECTOR* pos);
static void FieldEntityTriggerCheck(FieldEntity* entity, FieldBgTrigger* triggers, VECTOR* pos);

static s32 FieldEntityMove(s16 modelId) {
    VECTOR* vectors = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4 * 4);
    u16 triangleId;
    s32 leftCorrection, rightCorrection, headCorrection;
    s32 headContact, leftContact, rightContact;
    s32 finalCorrection;
    s32 slopeCosX, slopeCosY;
    u32 i;

    triangleId = g_FieldEntity[modelId].posI;
    vectors[0].vx = g_WalkmeshTriangles[triangleId * 3 + 1].vx - g_WalkmeshTriangles[triangleId * 3].vx;
    vectors[0].vy = g_WalkmeshTriangles[triangleId * 3 + 1].vy - g_WalkmeshTriangles[triangleId * 3].vy;
    vectors[0].vz = g_WalkmeshTriangles[triangleId * 3 + 1].vz - g_WalkmeshTriangles[triangleId * 3].vz;
    vectors[1].vx = g_WalkmeshTriangles[triangleId * 3 + 2].vx - g_WalkmeshTriangles[triangleId * 3 + 1].vx;
    vectors[1].vy = g_WalkmeshTriangles[triangleId * 3 + 2].vy - g_WalkmeshTriangles[triangleId * 3 + 1].vy;
    vectors[1].vz = g_WalkmeshTriangles[triangleId * 3 + 2].vz - g_WalkmeshTriangles[triangleId * 3 + 1].vz;
    OuterProduct0(&vectors[0], &vectors[1], &vectors[2]);
    vectors[2].vx /= 256;
    vectors[2].vy /= 256;
    vectors[2].vz /= 256;
    VectorNormal(&vectors[2], &vectors[2]);
    vectors[2].vx = (vectors[2].vz << 12) /
                    SquareRoot12(vectors[2].vx * vectors[2].vx / 4096 + vectors[2].vz * vectors[2].vz / 4096);
    vectors[2].vy = (vectors[2].vz << 12) /
                    SquareRoot12(vectors[2].vy * vectors[2].vy / 4096 + vectors[2].vz * vectors[2].vz / 4096);
    if (vectors[2].vx > 4096) {
        vectors[2].vx = 4096;
    }
    if (vectors[2].vx < -4096) {
        vectors[2].vx = -4096;
    }
    if (vectors[2].vy > 4096) {
        vectors[2].vy = 4096;
    }
    if (vectors[2].vy < -4096) {
        vectors[2].vy = -4096;
    }
    if (vectors[2].vz > 4096) {
        vectors[2].vz = 4096;
    }
    if (vectors[2].vz < -4096) {
        vectors[2].vz = -4096;
    }
    // The steps are shorter on a slope
    slopeCosX = vectors[2].vx;
    if (vectors[2].vx < 0) {
        slopeCosX = -vectors[2].vx;
    }
    slopeCosY = vectors[2].vy;
    if (vectors[2].vy < 0) {
        slopeCosY = -vectors[2].vy;
    }
    i = 0;
    while (1) {
        i++;
        if (modelId == g_PlayerModelId && g_PlayerSlipDisabled == 1) {
            if (i > 2) {
                g_PlayerSlipDisabled = 0;
                break;
            }
        } else if (i > 16) {
            break;
        }

        vectors[3].vx = FieldEntityGetDirVectorX(g_FieldEntity[modelId].moveDir) * slopeCosX / 4096;
        vectors[3].vy = -((s16)FieldEntityGetDirVectorY(g_FieldEntity[modelId].moveDir) * slopeCosY) / 4096;
        vectors[3].vx = g_FieldEntity[modelId].moveSpeed * vectors[3].vx / 256;
        vectors[3].vy = g_FieldEntity[modelId].moveSpeed * vectors[3].vy / 256;
        vectors[3].vx = g_FieldEntity[modelId].posX + vectors[3].vx;
        vectors[3].vy = g_FieldEntity[modelId].posY + vectors[3].vy;
        vectors[3].vz = g_FieldEntity[modelId].posZ;

        vectors[5].vx =
            FieldEntityGetDirVectorX(g_FieldEntity[modelId].moveDir + 32) * g_FieldEntity[modelId].solidRange;
        vectors[5].vy =
            -(s16)FieldEntityGetDirVectorY(g_FieldEntity[modelId].moveDir + 32) * g_FieldEntity[modelId].solidRange;
        vectors[4].vx = vectors[3].vx + vectors[5].vx;
        vectors[4].vy = vectors[3].vy + vectors[5].vy;
        vectors[4].vz = vectors[3].vz;
        leftCorrection = FieldEntityWalkmeshCross(&triangleId, &vectors[4], &vectors[5], &vectors[1]);
        leftContact = FieldEntityCollisionCheck(modelId, &vectors[4]) != 0;
        triangleId = g_FieldEntity[modelId].posI;

        vectors[5].vx =
            FieldEntityGetDirVectorX(g_FieldEntity[modelId].moveDir - 32) * g_FieldEntity[modelId].solidRange;
        vectors[5].vy =
            -(s16)FieldEntityGetDirVectorY(g_FieldEntity[modelId].moveDir - 32) * g_FieldEntity[modelId].solidRange;
        vectors[4].vx = vectors[3].vx + vectors[5].vx;
        vectors[4].vy = vectors[3].vy + vectors[5].vy;
        vectors[4].vz = vectors[3].vz;
        rightCorrection = FieldEntityWalkmeshCross(&triangleId, &vectors[4], &vectors[5], &vectors[2]);
        rightContact = FieldEntityCollisionCheck(modelId, &vectors[4]) != 0;
        triangleId = g_FieldEntity[modelId].posI;

        vectors[5].vx = FieldEntityGetDirVectorX(g_FieldEntity[modelId].moveDir) * g_FieldEntity[modelId].solidRange;
        vectors[5].vy =
            -(s16)FieldEntityGetDirVectorY(g_FieldEntity[modelId].moveDir) * g_FieldEntity[modelId].solidRange;
        vectors[4].vx = vectors[3].vx + vectors[5].vx;
        vectors[4].vy = vectors[3].vy + vectors[5].vy;
        vectors[4].vz = vectors[3].vz;
        headCorrection = FieldEntityWalkmeshCross(&triangleId, &vectors[4], &vectors[5], &vectors[0]);
        headContact = 0;
        if (FieldEntityCollisionCheck(modelId, &vectors[4]) && !headCorrection) {
            headContact = 8;
        }
        if (!headCorrection && !leftCorrection && !rightCorrection && !headContact && !leftContact && !rightContact) {
            break;
        }
        if (modelId == g_PlayerModelId && !g_FieldState.characterLock) {
            if (headContact || leftContact || rightContact) {
                break;
            }
        } else {
            if (headCorrection && !leftCorrection && !rightCorrection) {
                g_FieldEntity[modelId].moveDir -= headCorrection;
            } else if (headContact && !leftContact && !rightContact) {
                g_FieldEntity[modelId].moveDir -= headContact;
            }
        }
        if (leftCorrection && rightCorrection) {
            break;
        }
        if (leftCorrection || leftContact) {
            g_FieldEntity[modelId].moveDir += 248;
        } else if (rightCorrection || rightContact) {
            g_FieldEntity[modelId].moveDir += 8;
        }
    }

    // Bug: PosI changes even if the step is not taken below
    finalCorrection = FieldEntityWalkmeshCross(&g_FieldEntity[modelId].posI, &vectors[3], &vectors[5], &vectors[0]);
    if (modelId == g_PlayerModelId && !g_FieldState.characterLock) {
        g_PlayerSlipDisabled = FieldEntityLineCheck(&g_FieldEntity[modelId], g_FieldLines, &vectors[3]);
        if (!g_FieldState.mapJumpDisabled) {
            FieldEntityGatewayCheck(&g_FieldEntity[modelId], g_FieldTriggers->gateways, &vectors[3]);
        }
        FieldEntityTriggerCheck(&g_FieldEntity[modelId], g_FieldTriggers->triggers, &vectors[3]);
    }
    if (!headCorrection && !leftCorrection && !rightCorrection && !headContact && !leftContact && !rightContact &&
        !finalCorrection) {
        g_FieldEntity[modelId].posX = vectors[3].vx;
        g_FieldEntity[modelId].posY = vectors[3].vy;
        g_FieldEntity[modelId].posZ = TO_FIXED(vectors[3].vz);
        if (g_FieldEntity[modelId].scriptedMoveMode == SMODE_NONE && modelId == g_PlayerModelId) {
            u8 activeAnimation;

            g_FieldEntity[modelId].animSpeed = ANIM_SPEED_ONE;
            if (HostFieldShouldRun(g_FieldKeyState & PAD_CROSS)) {
                activeAnimation = ANIM_STAND;
                if (MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[modelId].modelEntryIndex].animationCount >
                    g_FieldState.runAnimId) {
                    activeAnimation = g_FieldState.runAnimId;
                }
                g_FieldEntity[modelId].activeAnimId = activeAnimation;
            } else {
                activeAnimation = ANIM_STAND;
                if (MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[modelId].modelEntryIndex].animationCount >
                    g_FieldState.walkAnimId) {
                    activeAnimation = g_FieldState.walkAnimId;
                }
                g_FieldEntity[modelId].activeAnimId = activeAnimation;
            }
        }
        return 1;
    }
    return 0;
}

static s32 FieldEntityCollisionCheck(s16 modelId, VECTOR* pos) {
    s32 collisionRadius;
    s32 dz;
    s16 i;
    s32 dy;
    s32 dx;
    s32 distanceSq;
    s32 thresholdSq;
    s32 result;

    result = 0;
    collisionRadius = g_FieldEntity[modelId].solidRange;
    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (i != modelId && !g_FieldEntity[i].solidOff) {
            dz = FROM_FIXED(g_FieldEntity[i].posZ) - pos->vz;
            if (dz > -127 && dz < 128) {
                dx = FROM_FIXED(g_FieldEntity[i].posX - pos->vx);
                dy = FROM_FIXED(g_FieldEntity[i].posY - pos->vy);
                thresholdSq = (collisionRadius + g_FieldEntity[i].solidRange) / 2;
                thresholdSq *= thresholdSq;
                distanceSq = dx * dx + dy * dy;
                if (thresholdSq > distanceSq) {
                    if (modelId == g_PlayerModelId) {
                        g_FieldEntity[i].requestPushScript = 1;
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Returns the square of the distance, or -1 if the nearest point of the line is not between its ends.
static s32 FieldEntitySqrDistToLine(LinePos* pos, VECTOR* from, VECTOR* nearest) {
    s32 dist;

    // First the way from the first end to the second, in 1/256
    dist = -256 *
           ((pos->x1 - from->vx) * (pos->x2 - pos->x1) + (pos->y1 - from->vy) * (pos->y2 - pos->y1) +
            (pos->z1 - from->vz) * (pos->z2 - pos->z1)) /
           ((pos->x2 - pos->x1) * (pos->x2 - pos->x1) + (pos->y2 - pos->y1) * (pos->y2 - pos->y1) +
            (pos->z2 - pos->z1) * (pos->z2 - pos->z1));
    nearest->vx = ((dist * (pos->x2 - pos->x1)) >> 8) + pos->x1;
    nearest->vy = ((dist * (pos->y2 - pos->y1)) >> 8) + pos->y1;
    nearest->vz = ((dist * (pos->z2 - pos->z1)) >> 8) + pos->z1;
    if (!(((pos->x1 - nearest->vx < 0 || pos->x2 - nearest->vx > 0) &&
           (pos->x1 - nearest->vx > 0 || pos->x2 - nearest->vx < 0)) ||
          ((pos->y1 - nearest->vy < 0 || pos->y2 - nearest->vy > 0) &&
           (pos->y1 - nearest->vy > 0 || pos->y2 - nearest->vy < 0)))) {
        dist = (nearest->vx - from->vx) * (nearest->vx - from->vx) +
               (nearest->vy - from->vy) * (nearest->vy - from->vy) +
               (nearest->vz - from->vz) * (nearest->vz - from->vz);
    } else {
        dist = -1;
    }
    return dist;
}

static s32 FieldEntityLineCheck(FieldEntity* entity, FieldLine* lines, VECTOR* pos) {
    VECTOR* from = (VECTOR*)getScratchAddr(0);
    VECTOR* to = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4);
    VECTOR* nearest = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4 * 2);
    s32 distanceSq;
    s32 sideFrom;
    s32 sideTo;
    s32 result;
    s32 i;

    from->vx = FROM_FIXED(entity->posX);
    from->vy = FROM_FIXED(entity->posY);
    result = 0;
    from->vz = FROM_FIXED(entity->posZ);
    to->vx = FROM_FIXED(pos->vx);
    to->vy = FROM_FIXED(pos->vy);
    to->vz = FROM_FIXED(entity->posZ);
    for (i = 0; i < LEN(g_FieldLines); i++, lines++) {
        if (lines->isActive == 1) {
            lines->isOnLine = 0;
            distanceSq = FieldEntitySqrDistToLine(&lines->pos, from, nearest);
            if (distanceSq != -1 && distanceSq < entity->solidRange * entity->solidRange) {
                if (lines->slipDisabled == 1) {
                    result = 1;
                }
                if (!lines->touch) {
                    lines->touchOn = 1;
                }
                lines->touch = 1;
                sideFrom = (lines->pos.x2 - lines->pos.x1) * (from->vy - lines->pos.y1) -
                           (from->vx - lines->pos.x1) * (lines->pos.y2 - lines->pos.y1);
                sideTo = (lines->pos.x2 - lines->pos.x1) * (to->vy - lines->pos.y1) -
                         (to->vx - lines->pos.x1) * (lines->pos.y2 - lines->pos.y1);
                if ((sideFrom >= 0 && sideTo < 0) || (sideTo >= 0 && sideFrom < 0) || (sideFrom > 0 && sideTo <= 0) ||
                    (sideTo > 0 && sideFrom <= 0)) {
                    lines->across = 1;
                }
                if (from->vx == nearest->vx && from->vy == nearest->vy) {
                    // proximityAngle keeps its old value
                    lines->requestPushScript = 1;
                    lines->isOnLine = 1;
                } else {
                    lines->proximityAngle = FieldEntityDirByVec(from, nearest, &distanceSq);
                    if (((lines->proximityAngle - entity->moveDir + 64) & 0xFF) < 128) {
                        lines->requestPushScript = 1;
                        lines->isOnLine = 1;
                    }
                }
            } else {
                if (lines->touch == 1) {
                    lines->touchOff = 1;
                }
                lines->touch = 0;
            }
        }
    }
    return result;
}

void FieldEntityLineInteract(FieldEntity* entity, FieldLine* lines) {
    VECTOR* from = (VECTOR*)getScratchAddr(0);
    VECTOR* nearest = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4);
    s32 distanceSq;
    s32 i;

    from->vx = FROM_FIXED(entity->posX);
    from->vy = FROM_FIXED(entity->posY);
    from->vz = FROM_FIXED(entity->posZ);

    for (i = 0; i < LEN(g_FieldLines); i++, lines++) {
        if (lines->isActive == 1 && entity->scriptedMoveMode == SMODE_NONE) {
            distanceSq = FieldEntitySqrDistToLine(&lines->pos, from, nearest);
            if (distanceSq != -1 && distanceSq < entity->solidRange * entity->solidRange) {
                if (!lines->touch) {
                    lines->touchOn = 1;
                }
                lines->touch = 1;
            } else {
                if (lines->touch == 1) {
                    lines->touchOff = 1;
                }
                lines->touch = 0;
            }
            if (lines->isOnLine == 1 && ((lines->proximityAngle - entity->moveDir + 32) & 0xFF) < 64 &&
                (g_FieldState.activeKeys & PAD_CIRCLE) && !(g_FieldState.activeKeysPrev & PAD_CIRCLE)) {
                lines->requestTalkScript = 1;
            }
        }
    }
}

void FieldEntityLineClear(FieldLine* lines) {
    s32 i;

    for (i = 0; i < LEN(g_FieldLines); i++) {
        lines->isOnLine = 0;
        lines++;
    }
}

static void FieldEntityGatewayCheck(FieldEntity* entity, FieldGateway* gateways, VECTOR* pos) {
    VECTOR* from = (VECTOR*)getScratchAddr(0);
    VECTOR* to = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4);
    VECTOR* nearest = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4 * 2);
    s32 distanceSq;
    s32 sideFrom;
    s32 sideTo;
    s32 i;

    from->vx = FROM_FIXED(entity->posX);
    from->vy = FROM_FIXED(entity->posY);
    from->vz = FROM_FIXED(entity->posZ);
    to->vx = FROM_FIXED(pos->vx);
    to->vy = FROM_FIXED(pos->vy);
    to->vz = FROM_FIXED(entity->posZ);

    for (i = 0; i < LEN(g_FieldTriggers->gateways); i++, gateways++) {
        if (gateways->fieldMapId != NO_GATEWAY) {
            distanceSq = FieldEntitySqrDistToLine(&gateways->pos, from, nearest);
            if (distanceSq != -1 && distanceSq < entity->solidRange * entity->solidRange) {
                sideFrom = (gateways->pos.x2 - gateways->pos.x1) * (from->vy - gateways->pos.y1) -
                           (from->vx - gateways->pos.x1) * (gateways->pos.y2 - gateways->pos.y1);
                sideTo = (gateways->pos.x2 - gateways->pos.x1) * (to->vy - gateways->pos.y1) -
                         (to->vx - gateways->pos.x1) * (gateways->pos.y2 - gateways->pos.y1);
                if ((sideFrom >= 0 && sideTo < 0) || (sideTo >= 0 && sideFrom < 0) || (sideFrom > 0 && sideTo <= 0) ||
                    (sideTo > 0 && sideFrom <= 0)) {
                    FieldEntityGatewayMapLoad(gateways);
                }
            }
        }
    }
}

static s16 FieldEntityBgTriggerActivate(FieldBgTrigger* trigger, u8 behaviour) {
    u8 frameMask;
    s16 changed;

    changed = 0;
    switch (behaviour) {
    case TRIGGER_SHOW:
    case TRIGGER_SHOW_ON_LINE:
    case TRIGGER_SHOW_BEHIND:
        frameMask = 1 << trigger->backgroundFrameId;
        if (!(g_FieldState.backgroundGroupStates[trigger->backgroundGroupId] & frameMask)) {
            changed = 1;
        }
        g_FieldState.backgroundGroupStates[trigger->backgroundGroupId] |= frameMask;
        break;
    case TRIGGER_HIDE:
    case TRIGGER_HIDE_ON_LINE:
    case TRIGGER_HIDE_BEHIND:
        frameMask = ~(1 << trigger->backgroundFrameId);
        if ((g_FieldState.backgroundGroupStates[trigger->backgroundGroupId] | frameMask) == 0xFF) {
            changed = 1;
        }
        g_FieldState.backgroundGroupStates[trigger->backgroundGroupId] &= frameMask;
        break;
    }
    return changed;
}

static void FieldEntityTriggerCheck(FieldEntity* entity, FieldBgTrigger* triggers, VECTOR* pos) {
    VECTOR* from = (VECTOR*)getScratchAddr(0);
    VECTOR* nearest = (VECTOR*)getScratchAddr(sizeof(VECTOR) / 4 * 2);
    s32 distanceSq;
    u16 soundIds[4] = {SFX_NULL, SFX_METAL_DOOR, SFX_WOOD_DOOR, SFX_QUICK_SWIPE};
    s32 i;

    from->vx = FROM_FIXED(entity->posX);
    from->vy = FROM_FIXED(entity->posY);
    from->vz = FROM_FIXED(entity->posZ);

    for (i = 0; i < LEN(g_FieldTriggers->triggers); i++, triggers++) {
        if (triggers->backgroundGroupId != NO_BG_GROUP) {
            distanceSq = FieldEntitySqrDistToLine(&triggers->pos, from, nearest);
            if (distanceSq != -1 && distanceSq < entity->solidRange * entity->solidRange) {
                if (from->vx == nearest->vx && from->vy == nearest->vy) {
                    if (FieldEntityBgTriggerActivate(triggers, triggers->behaviour) == 1) {
                        AkaoPlaySoundEffect(soundIds[triggers->soundId]);
                    }
                } else if (((FieldEntityDirByVec(from, nearest, &distanceSq) - entity->moveDir + 64) & 0xFF) < 128) {
                    if (FieldEntityBgTriggerActivate(triggers, triggers->behaviour) == 1) {
                        AkaoPlaySoundEffect(soundIds[triggers->soundId]);
                    }
                }
            } else if (triggers->behaviour < TRIGGER_SHOW_BEHIND ||
                       (triggers->pos.x2 - triggers->pos.x1) * (from->vy - triggers->pos.y1) -
                               (triggers->pos.y2 - triggers->pos.y1) * (from->vx - triggers->pos.x1) <=
                           0) {
                if ((triggers->behaviour == TRIGGER_SHOW_ON_LINE || triggers->behaviour == TRIGGER_SHOW_BEHIND) &&
                    FieldEntityBgTriggerActivate(triggers, TRIGGER_HIDE) == 1) {
                    AkaoPlaySoundEffect(soundIds[triggers->soundId]);
                }
                if (triggers->behaviour == TRIGGER_HIDE_ON_LINE || triggers->behaviour == TRIGGER_HIDE_BEHIND) {
                    if (FieldEntityBgTriggerActivate(triggers, TRIGGER_SHOW) == 1) {
                        AkaoPlaySoundEffect(soundIds[triggers->soundId]);
                    }
                }
            }
        }
    }
}

void FieldEntityBgTriggerInit(FieldBgTrigger* triggers) {
    s32 i;

    for (i = 0; i < LEN(g_FieldTriggers->triggers); i++, triggers++) {
        if (triggers->backgroundGroupId != NO_BG_GROUP) {
            switch (triggers->behaviour) {
            case TRIGGER_SHOW:
            case TRIGGER_SHOW_ON_LINE:
            case TRIGGER_SHOW_BEHIND:
                FieldEntityBgTriggerActivate(triggers, TRIGGER_HIDE);
                break;
            case TRIGGER_HIDE:
            case TRIGGER_HIDE_ON_LINE:
            case TRIGGER_HIDE_BEHIND:
                FieldEntityBgTriggerActivate(triggers, TRIGGER_SHOW);
                break;
            }
        }
    }
}
