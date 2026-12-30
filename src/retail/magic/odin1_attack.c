//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"
#include "summon_camera.h"
#include "magic/event_files.h"

s32 g_MagicVictim;
extern u32 g_MagicTim[];
s32 g_MagicBeamAngle;
extern SVECTOR g_MagicRingPos[4];
extern s16 g_MagicRingScales[4];

extern s16 g_MagicCameraScriptB[];
extern s16 g_MagicCameraScriptA[];

// The whole attack, one act after another.
void MagicUpdateAttack(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicOdinEffect* child;
    BattleEvent* event;
    s32 frame;
    s32 i;
    s32 angle;
    s32 distance;

    CompMatrix(&g_BattleWorldView.m, &g_MagicStageMatrix, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < 5) {
        // wait
    } else if ((frame -= 5) < 65) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawPortal);
            BattleEffectRegister(MagicUpdateRain);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLightning)];
            child->startFrame = 0;
        }
        if (frame == 15) {
            BattleEffectRegister(MagicUpdateSwirl);
            BattleStartStageFade(0xFF0, 110);
            g_BattleStageTint.color.r = 16;
            g_BattleStageTint.color.g = 16;
            g_BattleStageTint.color.b = 0;
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x253, 0x254, 0x255);
        }
    } else if ((frame -= 65) < 15) {
        // wait
    } else if ((frame -= 15) < 15) {
        if (frame == 14) {
            BattleEffectRegister(MagicUpdateRider);
        }
    } else if ((frame -= 15) < 15) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawSpear);
            BattleEffectRegister(MagicUpdateMist);
        }
    } else if ((frame -= 15) < 15) {
        // wait
    } else if ((frame -= 15) < 60) {
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnDust);
            BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, AKAO_PAN_CENTER, 0x256, 0x257);
        }
    } else if ((frame -= 60) < 15) {
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x258, 0x259, 0x25A);
        }
    } else if ((frame -= 15) < 25) {
        // wait
    } else if ((frame -= 25) < 20) {
        // wait
    } else if ((frame -= 20) < 12) {
        if (frame == 11) {
            MagicStartZoom(0x80, 0x80, 18);
        }
    } else if ((frame -= 12) < 18) {
        if (frame == 0) {
            event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
            event->u.file = EVENT_FILE_ODIN1;
            event->buffer = g_MagicTim;
        }
        if (frame == 17) {
            BattleSetLoadTimToVram(g_MagicTim, 0, 0, 0);
            g_BattleProjection = 0x200;
        }
    } else if ((frame -= 18) < 20) {
        if (frame == 0) {
            BattleEffectRegister(MagicUpdateMorph);
            g_MagicMorphLevel = 0;
        }
    } else if ((frame -= 20) < 15) {
        g_MagicMorphLevel = (frame << 12) / 15;
        g_MagicMorphLevel = rsin(rsin(rsin(rsin(g_MagicMorphLevel / 4) / 4) / 4) / 4);
        g_MagicBeamTilt = ((g_MagicMorphLevel * -0x100) >> 12) + 0x400;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->startFrame = frame;
        child->pos.vx = 0;
        child->pos.vy = -22000;
        child->pos.vz = 0;
        child->rotation.vx = 0;
        child->rotation.vy = g_MagicBeamAngle += (rand() & 0x7FF) + 0x400;
        child->rotation.vz = 0x380; // not used: MagicDrawBeam takes g_MagicBeamTilt
        child->scale = 0x1000;
        child->width = rand() % 200 + 100; // not used
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x25B, 0x25C, 0x25D);
        }
    } else if ((frame -= 15) < 25) {
        if (frame == 0) {
            BattleEffectRegister(MagicUpdateFade);
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
        child->startFrame = frame;
        child->pos.vx = 0;
        child->pos.vy = -9000;
        child->pos.vz = ODIN_DISTANCE;
        child->rotation.vx = 0;
        child->rotation.vy = g_MagicBeamAngle += (rand() & 0x7FF) + 0x400;
        child->rotation.vz = (rand() & 0x7F) + 640;
        child->scale = 0x4000;
        child->width = rand() % 200 + 100;
        if (frame == 24) {
            MagicStartZoom(0x100, 0x100, 15);
        }
    } else if ((frame -= 25) < 15) {
        if (frame == 14) {
            g_BattleProjection = 0x200;
        }
    } else if ((frame -= 15) < 10) {
        if (frame == 0) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
                child->pos = g_MagicRingPos[i];
                child->rotation.vx = 0;
                child->rotation.vy = rand() & 0xFFF;
                child->rotation.vz = 0;
                child->scale = g_MagicRingScales[i];
            }
        }
    } else if ((frame -= 10) < 30) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawShockwave);
            g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlare)].pos = effect->pos;
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplash)];
                child->pos.vx = 0;
                child->pos.vy = 0;
                child->pos.vz = ODIN_DISTANCE;
                angle = (i << 12) / 20 + rand() % 204;
                distance = rand() % 200 + 200;
                child->rotation.vx = (rsin(angle) * distance) >> 12;
                child->rotation.vy = 0;
                child->rotation.vz = (rcos(angle) * distance) >> 12;
                child->scale = 0x4000;
            }
            MagicSpawnShake(200, 0, 0, 10);
            BattleQueueTargetImpact(g_MagicVictim);
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x25E, 0x25F, 0x260);
        }
    } else {
        g_BattleStageHideFlags = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR pos;
    s32 i;

    BattleSetLoadTimToVram(g_MagicTim, 0, 0, 0);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((targets >> i) & 1) {
            g_MagicVictim = i;
            break;
        }
    }
    BattleGetPartPosition(g_MagicVictim, FIRST_BONE(g_MagicVictim), &pos);
    if (pos.vz > g_BattleModels[caster].rootTrans.vz) {
        g_MagicStageMatrix.t[2] = pos.vz - ODIN_DISTANCE;
    } else {
        g_MagicStageRotation.vy = 0x800;
        g_MagicStageMatrix.t[2] = pos.vz + ODIN_DISTANCE;
    }
    g_MagicStageMatrix.t[0] = pos.vx;
    RotMatrixYXZ(&g_MagicStageRotation, &g_MagicStageMatrix);
    MagicGetVertexDeltas(g_MagicUpperCloudsModel, g_MagicUpperCloudsShape, g_MagicUpperCloudsDeltas);
    MagicGetVertexDeltas(g_MagicLowerCloudsModel, g_MagicLowerCloudsShape, g_MagicLowerCloudsDeltas);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)].pos = pos;
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScriptA, &g_MagicStageMatrix, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScriptB, &g_MagicStageMatrix, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
