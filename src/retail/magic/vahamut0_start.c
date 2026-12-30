//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"
#include "magic/event_files.h"

MATRIX g_MagicPlace;
extern SVECTOR g_MagicPlaceAngle;
extern SVECTOR g_MagicSummonPos;
extern TurnWork* g_MagicSummonWork;
extern TurnWork* g_MagicTurnWork;
s32 g_MagicTargets;
u8 g_MagicSavedFlags[NUM_BATTLE_ACTOR];
extern s16 g_MagicCameraPath[];

// Turns the space scene once around the camera before Bahamut appears.
void MagicTurnSpace(s32 frame) {
    s32 t;

    if (frame < 45) {
        t = MagicEaseCamera((frame << 12) / 45, -0x1FF);
        g_MagicTurnWork->rotation.vx = 0;
        g_MagicTurnWork->rotation.vy = (t * 0x400) >> 12;
        g_MagicTurnWork->rotation.vz = 0;
    } else if ((frame -= 45) < 45) {
        t = MagicEaseCamera((frame << 12) / 45, 0x2FF);
        g_MagicTurnWork->rotation.vx = 0;
        g_MagicTurnWork->rotation.vy = ((t * 0x400) >> 12) + 0x400;
        g_MagicTurnWork->rotation.vz = (t * 0x200) >> 12;
    } else if ((frame -= 45) < 45) {
        t = MagicEaseCamera((frame << 12) / 45, -0x3FF);
        g_MagicTurnWork->rotation.vx = (t * 0x600) >> 12;
        g_MagicTurnWork->rotation.vy = ((t * 0x400) >> 12) + 0x800;
        g_MagicTurnWork->rotation.vz = (-(t * 0x300) >> 12) + 0x200;
    } else {
        frame -= 45;
        t = MagicEaseCamera((frame << 12) / 45, 0x2FF);
        g_MagicTurnWork->rotation.vx = (-(t * 0x600) >> 12) + 0x600;
        g_MagicTurnWork->rotation.vy = ((t * 0x400) >> 12) + 0xC00;
        g_MagicTurnWork->rotation.vz = ((t * 0x100) >> 12) - 0x100;
    }
    // Only the turn around the vertical axis is left.
    g_MagicTurnWork->rotation.vx = g_MagicTurnWork->rotation.vz = 0;
    RotMatrixYXZ(&g_MagicTurnWork->rotation, &g_MagicTurnWork->matrix);
    g_MagicTurnWork->matrix.t[0] = g_MagicTurnWork->matrix.t[1] = g_MagicTurnWork->matrix.t[2] = 0;
    CompMatrix(&g_MagicTurnWork->matrix, &g_MagicView, &g_MagicView);
}

// The whole summon, one act after another. Each file is asked for while the act before runs.
void MagicUpdateSequence(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    Vahamut0Planet* child;
    BattleEvent* event;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 5) {
            // not yet
        } else if ((frame -= 5) < 30) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA0_1;
                event->buffer = g_MagicFile;
            }
            if (frame == 28) {
                BattleWaitCdrom();
                BattleEnqueueLoadImage((RECT*)FILE_PART(g_MagicFile, 1), FILE_PART(g_MagicFile, 1) + 2);
                BattleEnqueueLoadImage((RECT*)FILE_PART(g_MagicFile, 2), FILE_PART(g_MagicFile, 2) + 2);
                BattleEnqueueLoadImage((RECT*)FILE_PART(g_MagicFile, 3), FILE_PART(g_MagicFile, 3) + 2);
            }
            if (frame == 0) {
                BattleScreenFlashIn(25);
            }
            if (frame == 29) {
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
                for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
                    g_MagicSavedFlags[i] = g_BattleModels[i].specialFlags;
                    g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
                }
            }
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x2A2, 0x2A3, 0x2A4);
            }
        } else if ((frame -= 30) < 20) {
            if (frame == 5) {
                BattleScreenFlashOut(15);
            }
            if (frame == 0) {
                child = (Vahamut0Planet*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawPlanet)];
                child->planetRot.vx = child->planetRot.vy = child->planetRot.vz = 0;
                child->cloudRot.vx = child->cloudRot.vy = child->cloudRot.vz = 0;
                BattleEffectRegister(MagicDrawSkyModel);
                BattleEffectRegister(MagicDrawStars);
            }
        } else if ((frame -= 20) < 180) {
            MagicTurnSpace(frame);
        } else if ((frame -= 180) < 30) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnSunrise);
            }
            if (frame == 5) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x2A5, 0x2A6, 0x2A7);
            }
        } else if ((frame -= 30) < 15) {
            // Nothing new starts in this act and the next six, only their lengths count.
        } else if ((frame -= 15) < 10) {
            // wait
        } else if ((frame -= 10) < 15) {
            // wait
        } else if ((frame -= 15) < 20) {
            // wait
        } else if ((frame -= 20) < 20) {
            // wait
        } else if ((frame -= 20) < 20) {
            // wait
        } else if ((frame -= 20) < 30) {
            // wait
        } else if ((frame -= 30) < 30) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnStreaks);
                BattleEffectRegister(MagicDrawFlareRing);
            }
        } else if ((frame -= 30) < 15) {
            // wait
        } else if ((frame -= 15) < 90) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnRings);
                BattleEffectRegister(MagicDrawMouthGlow);
                BattleEffectRegister(MagicSpawnSparks);
            }
            if (frame == 75) {
                BattleEffectRegister(MagicDrawBeamShaft);
            }
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x2A8, 0x2A9, 0x2AA);
            }
        } else if ((frame -= 90) < 55) {
            if (frame == 15) {
                BattleEffectRegister(MagicDrawShock);
                BattleEffectRegister(MagicDrawDarkDisc);
            }
            if (frame == 35) {
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA0_2;
                event->buffer = g_MagicHoleFile;
            }
            if (frame == 46) {
                BattleScreenFlashIn(6);
            }
            if (frame == 52) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(FILE_PART(g_MagicHoleFile, 1), 0, 0, 0);
            }
        } else if ((frame -= 55) < 70) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA0_3;
                event->buffer = g_MagicFile;
                BattleScreenFlashOut(6);
                BattleEffectRegister(MagicDrawCloudHole);
                BattleEffectRegister(MagicDrawCloudHoleBg);
                BattleEffectRegister(MagicDrawGleam);
            }
            if (frame == 25) {
                BattleEffectRegister(MagicDrawHoleGlow);
            }
            if (frame == 55) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(FILE_PART(g_MagicFile, 1), 0, 0, 0);
            }
            if (frame == 57) {
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA0_4;
                event->buffer = g_MagicFile;
            }
            if (frame == 10) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x2AB, 0x2AC, 0x2AD);
            }
        } else if ((frame -= 70) < 10) {
            if (frame == 0) {
                g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
                g_BattleStageTint.level = 0;
                g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
                BattleStartStageFade(0x1000, 10);
                for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
                    g_BattleModels[i].specialFlags = g_MagicSavedFlags[i];
                }
            }
            if (frame == 0) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(FILE_PART(g_MagicFile, 5), 0, 0, 0);
            }
            if (frame == 9) {
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
            }
        } else if ((frame -= 10) < 90) {
            if (frame == 0) {
                g_MagicParticles = (MagicParticle*)FILE_PART(g_MagicFile, 5);
                MagicClearParticles();
                BattleEffectRegister(MagicDrawColumn);
                BattleEffectRegister(MagicSpawnSmoke);
                BattleEffectRegister(MagicUpdateParticles);
            }
            if (frame == 1) {
                BattleEffectRegister(MagicDrawHitFlash);
                BattleEffectRegister(MagicDrawDome);
                BattleEffectRegister(MagicDrawWave);
                BattleEffectRegister(MagicSpawnWaveRings);
                BattleEffectRegister(MagicSpawnRays);
            }
            if (frame == 60) {
                BattleScreenFlashIn(15);
            }
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x2AE, 0x2AF, 0x2B0);
            }
        } else {
            BattleScreenFlashOut(15);
            g_BattleStageTint.level = 0;
            g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// How far the model goes in one frame, seen from itself.
#define SUMMON_STEP_X 40
#define SUMMON_STEP_Y -200
#define SUMMON_STEP_Z -360

// Bahamut comes flying out of the distance, turns around, waits above the planet until the shot and is seen once more
// from afar, where the shaft begins.
void MagicMoveSummon(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[EFFECT_MODEL_SLOT];
    BattleEvent* event;
    s32 frame;
    s32 flight;
    s32 t;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 264) {
            // not there yet
        } else if ((frame -= 264) < 25) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                ApplyMatrixSV(&g_MagicPlace, &g_MagicSummonPos, &g_MagicSummonWork->rotation);
                event->pos.vx = g_MagicSummonWork->rotation.vx + g_MagicPlace.t[0];
                event->pos.vy = g_MagicSummonWork->rotation.vy + g_MagicPlace.t[1];
                event->pos.vz = g_MagicSummonWork->rotation.vz + g_MagicPlace.t[2];
                event->u.rotY = g_MagicPlaceAngle.vy;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x10;
            }
            g_MagicSummonWork->rotation.vx = g_MagicSummonWork->rotation.vz = 0;
            g_MagicSummonWork->rotation.vy = 0x1000;
            if (frame >= 2) {
                RotMatrixYXZ(&g_MagicSummonWork->rotation, &g_MagicSummonWork->matrix);
                g_MagicSummonWork->rotation.vx = SUMMON_STEP_X;
                g_MagicSummonWork->rotation.vy = SUMMON_STEP_Y;
                g_MagicSummonWork->rotation.vz = SUMMON_STEP_Z;
                ApplyMatrixSV(&g_MagicSummonWork->matrix, &g_MagicSummonWork->rotation, &g_MagicSummonWork->rotation);
                g_MagicSummonPos.vx += g_MagicSummonWork->rotation.vx;
                g_MagicSummonPos.vy += g_MagicSummonWork->rotation.vy;
                g_MagicSummonPos.vz += g_MagicSummonWork->rotation.vz;
            }
            t = (frame << 12) / 25;
            g_BattleModels[EFFECT_MODEL_SLOT].scale = ((t * 0x1F0) >> 12) + 0x10;
        } else if ((frame -= 25) < 55) {
            flight = frame;
            if (frame == 0) {
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x200;
            }
            if (frame < 15) {
                MagicEaseCamera((frame << 12) / 15, -0x1FF); // not used, as the one below
            } else if ((frame -= 15) < 20) {
                t = (frame << 12) / 20;
                g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = g_MagicPlaceAngle.vy + (-(t * 0x800) >> 12);
            } else {
                frame -= 20;
                MagicEaseCamera((frame << 12) / 20, 0x1FF);
                g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = g_MagicPlaceAngle.vy - 0x800;
            }
            g_MagicSummonWork->rotation.vx = g_MagicSummonWork->rotation.vz = 0;
            g_MagicSummonWork->rotation.vy = model->rootRot.vy - g_MagicPlaceAngle.vy;
            RotMatrixYXZ(&g_MagicSummonWork->rotation, &g_MagicSummonWork->matrix);
            g_MagicSummonWork->rotation.vx = SUMMON_STEP_X;
            g_MagicSummonWork->rotation.vy = SUMMON_STEP_Y;
            g_MagicSummonWork->rotation.vz = SUMMON_STEP_Z;
            ApplyMatrixSV(&g_MagicSummonWork->matrix, &g_MagicSummonWork->rotation, &g_MagicSummonWork->rotation);
            t = 0x1000 - MagicEaseCamera((flight << 12) / 55, 0x2C0);
            g_MagicSummonPos.vx += (g_MagicSummonWork->rotation.vx * t) >> 12;
            g_MagicSummonPos.vy += (g_MagicSummonWork->rotation.vy * t) >> 12;
            g_MagicSummonPos.vz += (g_MagicSummonWork->rotation.vz * t) >> 12;
        } else if ((frame -= 55) < 50) {
            if (frame == 0) {
                g_MagicSummonPos.vx = 0;
                g_MagicSummonPos.vy = -9750;
                g_MagicSummonPos.vz = -10500;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x1000;
            }
        } else if ((frame -= 50) < 120) {
            if (frame == 0) {
                g_BattleModels[EFFECT_MODEL_SLOT].colorR = 0xFF;
                g_BattleModels[EFFECT_MODEL_SLOT].colorG = 0xFF;
                g_BattleModels[EFFECT_MODEL_SLOT].colorB = 0xFF;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x200;
            }
            g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = (((rsin((frame << 12) / 8) + 0x1000) / 2) * 0x400) >> 12;
            if (frame == 45) {
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x1000;
            }
        } else if ((frame -= 120) < 15) {
            if (frame == 0) {
                g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = 0;
            }
        } else if ((frame -= 15) < 35) {
            if (frame == 0) {
                g_MagicSummonPos.vx = 0;
                g_MagicSummonPos.vy = -10050;
                g_MagicSummonPos.vz = -10650;
                g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vx = 0x180;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0x200;
            }
            if (frame == 34) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
                effect->startFrame = EFFECT_DONE;
            }
        }
        ApplyMatrixSV(&g_MagicPlace, &g_MagicSummonPos, &g_MagicSummonWork->rotation);
        model->rootTrans.vx = g_MagicSummonWork->rotation.vx + g_MagicPlace.t[0];
        model->rootTrans.vy = g_MagicSummonWork->rotation.vy + g_MagicPlace.t[1];
        model->rootTrans.vz = g_MagicSummonWork->rotation.vz + g_MagicPlace.t[2];
        effect->frame++;
    }
}

// Places the scene as deep in the battlefield as the middle of the targets, turned to the side they stand on.
void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicFile, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPlaceAngle.vy = 0x800;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    g_MagicPlace.t[2] = center.vz;
    BattleEffectRegister(MagicUpdateSequence);
    BattleEffectRegister(MagicMoveSummon);
    rand();
    MagicSpawnCamera(g_MagicCameraPath, &g_MagicPlace, caster);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
