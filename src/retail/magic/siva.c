//! PSYQ=3.6 CC1=2.6.3
//! JP: PSYQ=3.3 CC1=2.6.3
#include "siva.h"
#include "model_prims.h"
#include "summon_camera.h"

#define HAND_BONE 47 // of the summon; the next one is the tip of the hand

// A block of ice, in frames.
#define ICE_GROW_LENGTH 5
#define ICE_STAND_LENGTH 25 // with the growing
#define ICE_BREAK_LENGTH 30
#define ICE_SCALE 0x1200

// What MagicUpdateSummon does with the summon, in frames.
#define SUMMON_WAIT_LENGTH 34
#define SUMMON_SINK_LENGTH 75
#define SUMMON_STAY_LENGTH 90

// Phases of the summon, in frames. MagicUpdateSiva walks through them.
#define DARKEN_LENGTH 5
#define SNOW_LENGTH 30
#define APPEAR_LENGTH 30
#define TURN_LENGTH 20
#define CHANT_LENGTH 25
#define REACH_LENGTH 10
#define PAUSE_LENGTH 0
#define GATHER_LENGTH 50
#define RELEASE_LENGTH 30
#define FREEZE_LENGTH 35
#define SHATTER_LENGTH 20 // the ice breaks up from about 10 frames before it on

// Sets up a shard for every triangle of a model; returns the next free one.
s32 MagicSetupShards(s32* model, s32 shard) {
    u8* pool = MODEL_POOL(model);
    IceFacePtr face;
    SVECTOR *v0, *v1, *v2;
    s32 count;
    s32 i;

    face.list = (s16*)(pool + *model);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++, face.triangle++) {
        v0 = MODEL_VERTEX(pool, face.triangle->v0);
        v1 = MODEL_VERTEX(pool, face.triangle->v1);
        v2 = MODEL_VERTEX(pool, face.triangle->v2);
        g_MagicShards[shard].pos.vx = (v0->vx + v1->vx + v2->vx) / 3;
        g_MagicShards[shard].pos.vy = (v0->vy + v1->vy + v2->vy) / 3;
        g_MagicShards[shard].pos.vz = (v0->vz + v1->vz + v2->vz) / 3;
        g_MagicFaceWork->edges[0].vx = v1->vx - v0->vx;
        g_MagicFaceWork->edges[0].vy = v1->vy - v0->vy;
        g_MagicFaceWork->edges[0].vz = v1->vz - v0->vz;
        g_MagicFaceWork->edges[1].vx = v2->vx - v1->vx;
        g_MagicFaceWork->edges[1].vy = v2->vy - v1->vy;
        g_MagicFaceWork->edges[1].vz = v2->vz - v1->vz;
        OuterProduct0(&g_MagicFaceWork->edges[0], &g_MagicFaceWork->edges[1], &g_MagicFaceWork->normal);
        g_MagicShards[shard].velocity.vx = (-g_MagicFaceWork->normal.vx * 0x60) >> 12;
        g_MagicShards[shard].velocity.vy = (-g_MagicFaceWork->normal.vy * 0x60) >> 12;
        g_MagicShards[shard].velocity.vz = (-g_MagicFaceWork->normal.vz * 0x60) >> 12;
        g_MagicShards[shard].rotation.vx = g_MagicShards[shard].rotation.vy = g_MagicShards[shard].rotation.vz = 0;
        g_MagicShards[shard].spin.vx = rand() % 256 - 128;
        g_MagicShards[shard].spin.vy = rand() % 256 - 128;
        g_MagicShards[shard].spin.vz = rand() % 256 - 128;
        shard++;
    }
    return shard;
}

// Moves the shards of a block of ice apart and works out their matrices.
void MagicMoveShards(s32* model, s32 shard, MATRIX* matrix, MATRIX* parent) {
    u8* pool = MODEL_POOL(model);
    s16* face = (s16*)(pool + *model);
    s32 count = *face;
    s32 i;

    for (i = shard; i < shard + count; i++) {
        if (!g_BattlePaused) {
            g_MagicShards[i].pos.vx += g_MagicShards[i].velocity.vx;
            g_MagicShards[i].pos.vy += g_MagicShards[i].velocity.vy;
            g_MagicShards[i].pos.vz += g_MagicShards[i].velocity.vz;
            g_MagicShards[i].velocity.vx = (g_MagicShards[i].velocity.vx * 7) >> 3;
            g_MagicShards[i].velocity.vy = (g_MagicShards[i].velocity.vy * 7) >> 3;
            g_MagicShards[i].velocity.vz = (g_MagicShards[i].velocity.vz * 7) >> 3;
        }
        matrix->t[0] = g_MagicShards[i].pos.vx;
        matrix->t[1] = g_MagicShards[i].pos.vy;
        matrix->t[2] = g_MagicShards[i].pos.vz;
        CompMatrix(parent, matrix, &g_MagicShardMatrices[i]);
    }
}

// A block of ice that grows out of the ground and then breaks up. Its few faces with four corners vanish then.
void MagicDrawIce(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 progress;

    g_MagicIce.model = g_MagicIceModels[effect->startFrame];
    frame = effect->frame;
    if (frame < ICE_STAND_LENGTH) {
        if (frame < ICE_GROW_LENGTH) {
            progress = (frame << 12) / ICE_GROW_LENGTH;
            g_MagicIceWork->scale.vx = g_MagicIceWork->scale.vy = g_MagicIceWork->scale.vz =
                (progress * ICE_SCALE) >> 12;
        } else {
            g_MagicIceWork->scale.vx = g_MagicIceWork->scale.vy = g_MagicIceWork->scale.vz = ICE_SCALE;
        }
        CompMatrix(&g_MagicView, effect->matrix, &g_MagicIceWork->matrix);
        ScaleMatrix(&g_MagicIceWork->matrix, &g_MagicIceWork->scale);
        SetRotMatrix(&g_MagicIceWork->matrix);
        SetTransMatrix(&g_MagicIceWork->matrix);
        g_BattlePrim = MagicAddIce(&g_MagicIce, (OT_TYPE*)g_CurrentDb->ot, 12, g_BattlePrim);
    } else if ((frame -= ICE_STAND_LENGTH) < ICE_BREAK_LENGTH) {
        progress = (frame << 12) / ICE_BREAK_LENGTH;
        if (frame == 0) {
            // Original bug: if the battle is paused in this frame, the ice is scaled again each time it is drawn.
            g_MagicIceWork->scale.vx = g_MagicIceWork->scale.vy = g_MagicIceWork->scale.vz = ICE_SCALE;
            ScaleMatrix(effect->matrix, &g_MagicIceWork->scale);
        }
        RotMatrixYXZ(&effect->pos, &g_MagicIceWork->matrix);
        if (!g_BattlePaused) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        }
        CompMatrix(&g_MagicView, effect->matrix, &g_MagicIceWork->parent);
        MagicMoveShards(g_MagicIceModels[effect->startFrame], effect->shard, &g_MagicIceWork->matrix,
                        &g_MagicIceWork->parent);
        SetFarColor(0, 0, 0);
        g_MagicIce.color = progress;
        g_BattlePrim = MagicAddShards(&g_MagicIce, (OT_TYPE*)g_CurrentDb->ot, 12, g_BattlePrim,
                                      &g_MagicShardMatrices[effect->shard]);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicStartIce(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicSivaEffect* child;
    s32 shard;
    s32 i;

    if (!g_BattlePaused) {
        shard = 0;
        for (i = 0; i < ICE_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIce)];
            child->startFrame = i;
            child->pos.vx = child->pos.vy = child->pos.vz = 0;
            child->velocity.vx = rand() % 256 - 128;
            child->velocity.vy = rand() % 256 - 128;
            child->velocity.vz = rand() % 256 - 128;
            BattleMatrixFromDirection(&g_MagicIcePositions[i], &g_MagicIceMatrices[i]);
            g_MagicIceMatrices[i].t[0] = g_MagicIcePositions[i].vx;
            g_MagicIceMatrices[i].t[1] = g_MagicIcePositions[i].vy;
            g_MagicIceMatrices[i].t[2] = g_MagicIcePositions[i].vz;
            child->matrix = &g_MagicIceMatrices[i];
            child->shard = shard;
            shard = MagicSetupShards(g_MagicIceModels[i], shard);
        }
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawBurst(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;

    CompMatrix(&g_MagicView, effect->matrix, &g_MagicBurstWork->matrix);
    BattleMatrixBillboardY(&g_MagicBurstWork->matrix);
    g_MagicBurstWork->scale.vx = g_MagicBurstWork->scale.vy = g_MagicBurstWork->scale.vz = effect->size;
    ScaleMatrix(&g_MagicBurstWork->matrix, &g_MagicBurstWork->scale);
    SetRotMatrix(&g_MagicBurstWork->matrix);
    SetTransMatrix(&g_MagicBurstWork->matrix);
    g_MagicBurst.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicBurstFrames[0]) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Bursts of cold around the blocks of ice, one for each in every frame.
void MagicUpdateBursts(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicSivaEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < ICE_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            g_MagicBurstsWork->vector.vx = g_MagicIcePositions[i].vx + (rand() % 1600 - 800);
            g_MagicBurstsWork->vector.vy = 0;
            g_MagicBurstsWork->vector.vz = g_MagicIcePositions[i].vz + (rand() % 1600 - 800);
            BattleMatrixFromDirection(&g_MagicBurstsWork->vector, &g_MagicBurstMatrices[g_MagicBurstCursor]);
            RotMatrixYXZ(&g_MagicBurstRotation, &g_MagicBurstsWork->matrix);
            MulMatrix(&g_MagicBurstMatrices[g_MagicBurstCursor], &g_MagicBurstsWork->matrix);
            g_MagicBurstMatrices[g_MagicBurstCursor].t[0] = g_MagicBurstsWork->vector.vx;
            g_MagicBurstMatrices[g_MagicBurstCursor].t[1] = g_MagicBurstsWork->vector.vy;
            g_MagicBurstMatrices[g_MagicBurstCursor].t[2] = g_MagicBurstsWork->vector.vz;
            child->matrix = &g_MagicBurstMatrices[g_MagicBurstCursor];
            child->size = rand() % 0x2000 + 0x4000;
            g_MagicBurstCursor++;
        }
        if (++effect->frame >= 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Keeps the forces that pull the snow and the frost to the summon's hand and let them swirl there.
void MagicUpdateHandForces(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;

    BattleComputeRelativeMatrix(&g_MagicView, &g_BattleModels[EFFECT_MODEL_SLOT].bones[HAND_BONE + 1].m,
                                g_MagicFingerWork);
    g_MagicForces[0].pos.vx = g_MagicForces[1].pos.vx = g_MagicFingerWork->t[0];
    g_MagicForces[0].pos.vy = g_MagicForces[1].pos.vy = g_MagicFingerWork->t[1];
    g_MagicForces[0].pos.vz = g_MagicForces[1].pos.vz = g_MagicFingerWork->t[2];
    ApplyMatrixSV(g_MagicFingerWork, &g_MagicSwirlAxis, &g_MagicForces[1].strength);
    if (!g_BattlePaused) {
        if (++effect->frame >= 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateSiva(void) {
    MATRIX unused; // the original reserves this space
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicSivaEffect* child;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicScene, &g_MagicView);
    BattleComputeRelativeMatrix(&g_MagicView, &g_BattleModels[EFFECT_MODEL_SLOT].bones[HAND_BONE].m,
                                &g_MagicHandWork->matrix);
    ApplyMatrixSV(&g_MagicHandWork->matrix, &g_MagicHandOffset, &g_MagicHandWork->vector);
    g_MagicHandPos.vx = g_MagicHandWork->vector.vx + g_MagicHandWork->matrix.t[0];
    g_MagicHandPos.vy = g_MagicHandWork->vector.vy + g_MagicHandWork->matrix.t[1];
    g_MagicHandPos.vz = g_MagicHandWork->vector.vz + g_MagicHandWork->matrix.t[2];
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < DARKEN_LENGTH) {
            BattleStartStageFade(0x800, DARKEN_LENGTH);
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        } else if ((frame -= DARKEN_LENGTH) < SNOW_LENGTH) {
            if (frame == 0) {
                MagicSetForces(g_MagicSnowForces);
                BattleEffectRegister(MagicUpdateSnow);
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawVeil)];
                child->pos.vx = 0;
                child->pos.vy = 0;
                child->pos.vz = 0;
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x264, 0x265, 0x266);
            }
        } else if ((frame -= SNOW_LENGTH) < APPEAR_LENGTH) {
            // MagicUpdateSummon brings the summon
        } else if ((frame -= APPEAR_LENGTH) < TURN_LENGTH) {
            // she still sinks
        } else if ((frame -= TURN_LENGTH) < CHANT_LENGTH) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, AKAO_PAN_CENTER, 0x267, 0x268);
            }
        } else if ((frame -= CHANT_LENGTH) < REACH_LENGTH) {
            if (frame == 0) {
                MagicSetForces(g_MagicHandForces);
                BattleEffectRegister(MagicUpdateHandForces);
            }
        } else if ((frame -= REACH_LENGTH) < PAUSE_LENGTH) {
            // wait
        } else if ((frame -= PAUSE_LENGTH) < GATHER_LENGTH) {
            if (frame == 0) {
                BattleEffectRegister(MagicUpdateGather);
            }
        } else if ((frame -= GATHER_LENGTH) < RELEASE_LENGTH) {
            if (frame == 0) {
                MagicSetForces(g_MagicReleaseForces);
                BattleEffectRegister(MagicUpdateRelease);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x269, 0x26A, 0x26B);
            }
        } else if ((frame -= RELEASE_LENGTH) < FREEZE_LENGTH) {
            if (frame == 0) {
                BattleEffectRegister(MagicStartIce);
                BattleEffectRegister(MagicUpdateBursts);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x26C, 0x26D, 0x26E);
            }
        } else if ((frame -= FREEZE_LENGTH) < SHATTER_LENGTH) {
            if (frame == 0) {
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    if ((g_MagicTargets >> i) & 1) {
                        BattleQueueTargetImpact(i);
                    }
                }
            }
        } else {
            BattleStartStageFade(0, 4);
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// Lowers the summon into the scene, and sends it away in the end.
void MagicUpdateSummon(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    BattleModel* summon = &g_BattleModels[EFFECT_MODEL_SLOT];
    BattleEvent* event;
    s32 frame;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < SUMMON_WAIT_LENGTH) {
            // wait
        } else if ((frame -= SUMMON_WAIT_LENGTH) < SUMMON_SINK_LENGTH) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                ApplyMatrixSV(&g_MagicScene, &g_MagicSummonOffset, g_MagicSummonWork);
                event->pos.vx = g_MagicSummonWork->vx + g_MagicScene.t[0];
                event->pos.vy = g_MagicSummonWork->vy + g_MagicScene.t[1];
                event->pos.vz = g_MagicSummonWork->vz + g_MagicScene.t[2];
                event->u.rotY = g_MagicSceneRotation.vy + 0x800;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x1800;
            }
            g_MagicSummonOffset.vy = (((frame << 12) / SUMMON_SINK_LENGTH * 2000) >> 12) - 3000;
        } else if ((frame -= SUMMON_SINK_LENGTH) < SUMMON_STAY_LENGTH) {
            if (frame == SUMMON_STAY_LENGTH - 1) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
                effect->startFrame = EFFECT_DONE;
            }
        }
        ApplyMatrixSV(&g_MagicScene, &g_MagicSummonOffset, g_MagicSummonWork);
        summon->rootTrans.vx = g_MagicSummonWork->vx + g_MagicScene.t[0];
        summon->rootTrans.vy = g_MagicSummonWork->vy + g_MagicScene.t[1];
        summon->rootTrans.vz = g_MagicSummonWork->vz + g_MagicScene.t[2];
        effect->frame++;
    }
}

void MagicStart(s32 targetMask, s32 caster) {
    SVECTOR center;
    SVECTOR unused; // the original reserves this space

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicSceneRotation.vy = 0x800;
        g_MagicScene.t[2] = center.vz + 5000;
    } else {
        g_MagicScene.t[2] = center.vz - 5000;
    }
    RotMatrixYXZ(&g_MagicSceneRotation, &g_MagicScene);
    MagicClearParticles();
    BattleEffectRegister(MagicUpdateSummon);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScript1, &g_MagicScene, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScript2, &g_MagicScene, caster);
    }
    BattleEffectRegister(MagicUpdateSiva);
    MagicClearPuffs();
    BattleEffectRegister(MagicUpdatePuffs);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
