//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"
#include "magic/event_files.h"

extern SVECTOR g_MagicPlaceAngle;
u8 g_MagicSavedFlags[NUM_BATTLE_ACTOR];
extern s32 g_MagicShadowsHidden;
extern SVECTOR g_MagicSummonPos;
BattleModel* g_MagicSummonModel;
extern SVECTOR* g_MagicSummonWork;
extern u32 g_MagicTextures[];
extern s16 g_MagicPathA[];
extern s16 g_MagicPathB[];

// Hides the shadows of the targets for their flight, and at the second call puts the old flags back.
void MagicToggleTargetFlags(void) {
    s32 i;

    if (g_MagicShadowsHidden == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                g_MagicSavedFlags[i] = g_BattleModels[i].specialFlags;
                g_BattleModels[i].specialFlags |= BATTLE_MODEL_NO_SHADOW;
            }
        }
    } else {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                g_BattleModels[i].specialFlags = g_MagicSavedFlags[i];
            }
        }
    }
    g_MagicShadowsHidden ^= 1;
}

// The dragon comes down above the land, stays, and draws back when it shoots the beam.
void MagicMoveSummon(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    BattleEvent* event;
    s32 frame;
    s32 t;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 207) {
            effect->frame++;
            return;
        } else if ((frame -= 207) < 110) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                ApplyMatrixSV(&g_MagicPlace, &g_MagicSummonPos, g_MagicSummonWork);
                event->pos.vx = g_MagicSummonWork->vx + g_MagicPlace.t[0];
                event->pos.vy = g_MagicSummonWork->vy + g_MagicPlace.t[1];
                event->pos.vz = g_MagicSummonWork->vz + g_MagicPlace.t[2];
                event->u.rotY = g_MagicPlaceAngle.vy + 0x800;
            }
            t = MagicEaseCamera((frame << 12) / 110, 0x3E0);
            g_MagicSummonPos.vy = ((t * 11200) >> 12) - 10000;
        } else if ((frame -= 110) < 112) {
            // stays there
        } else if ((frame -= 112) < 15) {
            t = MagicEaseCamera((frame << 12) / 15, 0x1C0);
            g_MagicSummonPos.vx = 0;
            g_MagicSummonPos.vy = 1200;
            g_MagicChargePos.vx = 0;
            g_MagicChargePos.vy = -1500;
            g_MagicChargePos.vz = (g_MagicSummonPos.vz = (-(t * 8000) >> 12) - 10000) + 2500;
        } else if ((frame -= 15) < 75) {
            if (frame == 74) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        ApplyMatrixSV(&g_MagicPlace, &g_MagicSummonPos, g_MagicSummonWork);
        g_MagicSummonModel->rootTrans.vx = g_MagicSummonWork->vx + g_MagicPlace.t[0];
        g_MagicSummonModel->rootTrans.vy = g_MagicSummonWork->vy + g_MagicPlace.t[1];
        g_MagicSummonModel->rootTrans.vz = g_MagicSummonWork->vz + g_MagicPlace.t[2];
        effect->frame++;
    }
}

// The whole attack, one act after another
void MagicUpdateSequence(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    BattleEvent* event;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 5) {
            if (frame == 0) {
                g_BattleStageTint.level = 0;
            }
            if (frame == 4) {
                MagicCopyGround();
            }
        } else if ((frame -= 5) < 10) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnBolts);
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA2_1;
                event->buffer = g_MagicTextures;
                MagicSpawnShake(50, 0, 20, 0);
            }
            if (frame == 5) {
                g_BattleStageTint.color.r = 0;
                g_BattleStageTint.color.g = 0;
                g_BattleStageTint.color.b = 0;
                BattleStartStageFade(0x800, 25);
            }
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x288, 0x289, 0x28A);
            }
        } else if ((frame -= 10) < 10) {
            if (frame == 9) {
                MagicAnimationRegister(ENEMY_TEAM_MASK, 0, 0, MagicStartFighter);
                MagicToggleTargetFlags();
            }
        } else if ((frame -= 10) < 25) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawGround);
                BattleEffectRegister(MagicSpawnDust);
                BattleEffectRegister(MagicSpawnRocks);
                MagicSpawnShake(100, 0, 45, 0);
            }
        } else if ((frame -= 25) < 20) {
            if (frame == 18) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
            }
        } else if ((frame -= 20) < CLIMB_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawSkyPlane);
                BattleEffectRegister(MagicDrawFlareOverlay);
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_VAHA2_2;
                event->buffer = g_MagicTextures;
            }
            if (frame == 15) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlares)];
                child->pos.vx = 9600;
                child->pos.vy = -20000;
                child->pos.vz = 0;
                child->velocity.vx = child->velocity.vy = child->velocity.vz = 0;
                child->scale = 0x1F00;
            }
            if (frame == 30) {
                BattleEffectRegister(MagicSpawnShafts);
            }
            if (frame == 80) {
                BattleScreenFlashIn(10);
            }
            if (frame == 90) {
                g_BattleStageTint.level = 0;
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
            }
            if (frame == 98) {
                // The file starts with a count and the offsets of its two textures, in words.
                BattleWaitCdrom();
                BattleSetLoadTimToVram(&g_MagicTextures[g_MagicTextures[1]], 0, 0, 0);
                BattleSetLoadTimToVram(&g_MagicTextures[g_MagicTextures[2]], 0, 0, 0);
            }
        } else if ((frame -= CLIMB_FRAMES) < 55) {
            if (frame == 0) {
                BattleScreenFlashOut(15);
                BattleEffectRegister(MagicDrawTerrainPatch);
                BattleEffectRegister(MagicDrawSky);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x28B, 0x28C, 0x28D);
            }
        } else if ((frame -= 55) < BRIGHT_FRAMES - 55) {
            // the dragon comes down and stays
        } else if ((frame -= BRIGHT_FRAMES - 55) < DARKEN_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnEnergyOrbs);
                BattleEffectRegister(MagicDrawChargeBall);
                BattleEffectRegister(MagicSpawnRays);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x28E, 0x28F, 0x290);
            }
        } else if ((frame -= DARKEN_FRAMES) < 15) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawBeam);
            }
        } else if ((frame -= 15) < 45) {
            if (frame == 0) {
                BattleEffectRegister(MagicSpawnDebris);
            }
        } else if ((frame -= 45) < BREAK_FRAMES) {
            // the beam covers the picture
        } else if ((frame -= BREAK_FRAMES) < FALL_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawImpact);
                BattleEffectRegister(MagicSpawnFallingRocks);
                BattleEffectRegister(MagicSpawnFallRays);
            }
            if (frame == 20) {
                BattleScreenFlashIn(10);
            }
            if (frame == 39) {
                g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
                MagicToggleTargetFlags();
            }
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x291, 0x292, 0x293);
            }
        } else if ((frame -= FALL_FRAMES) < 1) {
            if (frame == 0) {
                BattleScreenFlashOut(10);
            }
        } else {
            ((void (*)())SysNop)(g_BattleModels[START_ENEMY].specialFlags); // left from debugging
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame++;
    }
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPlaceAngle.vy = 0x800;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    g_MagicPlace.t[2] = center.vz;
    // Reused as the slight tilt of the beam
    center.vx = -21;
    center.vy = center.vz = 0;
    RotMatrixYXZ(&center, &g_MagicBeamMatrix);
    g_MagicBeamMatrix.t[0] = g_MagicChargePos.vx;
    g_MagicBeamMatrix.t[1] = g_MagicChargePos.vy;
    g_MagicBeamMatrix.t[2] = g_MagicChargePos.vz;
    BattleEffectRegister(MagicMoveSummon);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicPathA, &g_MagicPlace, caster);
    } else {
        MagicSpawnCamera(g_MagicPathB, &g_MagicPlace, caster);
    }
    BattleEffectRegister(MagicUpdateSequence);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
    ((void (*)())SysNop)(g_BattleModels[START_ENEMY].specialFlags); // left from debugging
}
