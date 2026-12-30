//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"
#include "magic/event_files.h"

// The phases, one after the other
#define START_FRAMES 5
#define PIT_FRAMES 10
#define GROUND_FRAMES 30 // the ground sinks; at the end Alexander starts to rise
#define RISE_FRAMES 30
#define DEBRIS_FRAMES 30
#define SMOKE_FRAMES 40
#define WAIT_FRAMES 10
#define LANDING_FRAMES 35
#define JET_FRAMES 25
#define BEAM_FRAMES 30
#define BLAST_FRAMES 5
#define PILLAR_FRAMES 20
#define END_FRAMES 21 // the whiteout covers the screen

#define DARKEN_FRAME (START_FRAMES + PIT_FRAMES + GROUND_FRAMES + RISE_FRAMES + DEBRIS_FRAMES)

#define PUFFS_PER_RING 20
#define RUBBLE_COUNT 40
#define SWEEP_STEPS (SWEEP_FRAMES * 2)
#define SWEEP_SPEED (0xE00 / SWEEP_STEPS)

extern SVECTOR g_MagicFootPos[2];
extern SVECTOR* g_MagicCrackCenter;
extern u32 g_MagicPillarTexture[];

// The whole summon, from the pit in the ground to the hits.
void MagicUpdateAlexander(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    AlexEffect* child;
    BattleEvent* event;
    s32 frame;
    s32 i;
    s32 j;
    s32 angle;
    s32 distance;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == DARKEN_FRAME) {
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0x400, 50);
    }
    frame = effect->frame;
    if (frame < START_FRAMES) {
        // wait
    } else if ((frame -= START_FRAMES) < PIT_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawPit);
            BattleEffectRegister(MagicSpawnSwirlSmoke);
            BattleEffectRegister(MagicShakeCamera);
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x20D, 0x20E, 0x20F);
        }
    } else if ((frame -= PIT_FRAMES) < GROUND_FRAMES) {
        if (frame == GROUND_FRAMES - 2) {
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = 0;
            event->pos.vy = ALEX_START_DEPTH;
            event->pos.vz = g_MagicPlace.t[2];
            event->u.rotY = g_MagicPlaceAngle.vy + 0x800;
        }
        if (frame == GROUND_FRAMES - 1) {
            g_BattleModels[EFFECT_MODEL_SLOT].colorR = g_BattleModels[EFFECT_MODEL_SLOT].colorG =
                g_BattleModels[EFFECT_MODEL_SLOT].colorB = 0;
            g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = 0x1000;
            BattleEffectRegister(MagicRaiseAlexander);
        }
    } else if ((frame -= GROUND_FRAMES) < RISE_FRAMES) {
        // Alexander rises, see MagicRaiseAlexander.
    } else if ((frame -= RISE_FRAMES) < DEBRIS_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnDebris);
        }
        if (frame == 10) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x210, 0x211, 0x212);
        }
    } else if ((frame -= DEBRIS_FRAMES) < SMOKE_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister((void (*)(void))MagicSpawnFallingSmoke);
        }
    } else if ((frame -= SMOKE_FRAMES) < WAIT_FRAMES) {
        // wait
    } else if ((frame -= WAIT_FRAMES) < LANDING_FRAMES) {
        if (frame == 24) {
            // He comes down on his feet: a ring of dust around each of them.
            BattleEffectRegister(MagicJoltCamera);
            for (i = 0; i < PUFFS_PER_RING; i++) {
                for (j = 0; j < 2; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDampedSmoke)];
                    angle = (i << 12) / PUFFS_PER_RING + rand() % 204;
                    child->pos.vx = g_MagicFootPos[j].vx + ((rsin(angle) * 800) >> 12);
                    child->pos.vy = 0;
                    child->pos.vz = g_MagicFootPos[j].vz + ((rcos(angle) * 800) >> 12);
                    distance = rand() % 50 + 50;
                    child->vel.vx = (distance * rsin(angle)) >> 12;
                    child->vel.vy = -(rand() % 20 + 30);
                    child->vel.vz = (distance * rcos(angle)) >> 12;
                    child->scale = rand() % 0x2000 + 0x2000;
                }
            }
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x213, 0x214, 0x215);
        }
    } else if ((frame -= LANDING_FRAMES) < JET_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister((void (*)(void))MagicSpawnMouthSmoke);
        }
    } else if ((frame -= JET_FRAMES) < BEAM_FRAMES) {
        if (frame == 0) {
            // The flames of the pillar; the beams have no texture.
            BattleSetLoadTimToVram(g_MagicPillarTexture, 0, 0, 0);
        }
        if (frame == 1) {
            // The texture of the whiteout; it goes to the video memory at the end of the pillar.
            event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
            event->u.file = EVENT_FILE_ALEX1;
            event->buffer = g_MagicTexture;
        }
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicSweepBeam)];
            child->state = 0;
            angle = child->pos.vx = rand() & 0xFFF;
            child->vel.vx = SWEEP_SPEED;
            child->pos.vy = rand() % 0x800 - 0x400;
            child->vel.vy = -(rand() % 0x2000 + 0x1000) / SWEEP_STEPS;
            child->pos.vz = rand() % 0x100 + 0x180;
            child->scale = rand() % 1000 + 1000;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicSweepBeam)];
            child->state = 1;
            child->pos.vx = angle + (rand() & 0x7FF) + 0x400;
            child->vel.vx = SWEEP_SPEED;
            child->pos.vy = rand() % 0x800 - 0x400;
            child->vel.vy = (rand() % 0x2000 + 0x1000) / SWEEP_STEPS;
            child->pos.vz = -(rand() % 0x100 + 0x180);
            child->scale = rand() % 1000 + 1000;
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x216, 0x217, 0x218);
        }
    } else if ((frame -= BEAM_FRAMES) < BLAST_FRAMES) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlastDisc)];
            child->pos.vx = 0;
            child->pos.vy = 0;
            child->pos.vz = ALEX_TARGET_Z;
            BattleEffectRegister(MagicSpawnSpikes);
        }
    } else if ((frame -= BLAST_FRAMES) < PILLAR_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawPillar);
            for (i = 0; i < RUBBLE_COUNT; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRubble)];
                child->state = rand() % 3;
                angle = rand() & 0xFFF;
                distance = rand() % 4500 + 500;
                child->pos.vx = (distance * rsin(angle)) >> 12;
                child->pos.vy = 0;
                child->pos.vz = ((distance * rcos(angle)) >> 12) + ALEX_TARGET_Z;
                child->vel.vy = -(rand() % 600 + 100); // never read: the piece moves by `rise`
                child->rise = -(rand() % 600 + 200);
                child->scale = rand() % 0x200 + 80;
                child->spin.all = rand() & 0xFFFFFF; // rand() has only 15 bits: the third angle is always 0
            }
            for (i = 0; i < CRACK_COUNT; i++) {
                angle = rand() & 0xFFF;
                distance = rand() % 4500 + 500;
                g_MagicCrackCenter->vx = (distance * rsin(angle)) >> 12;
                g_MagicCrackCenter->vz = ((distance * rcos(angle)) >> 12) + ALEX_TARGET_Z;
                for (j = 0; j < 3; j++) {
                    angle += rand() % 0x500 + 0x200;
                    g_MagicCracks[i][j].vx = g_MagicCrackCenter->vx + ((rsin(angle) * 1000) >> 12);
                    g_MagicCracks[i][j].vy = 0;
                    g_MagicCracks[i][j].vz = g_MagicCrackCenter->vz + ((rcos(angle) * 1000) >> 12);
                }
            }
            BattleEffectRegister(MagicDrawCracks);
        }
        if (frame == PILLAR_FRAMES - 1) {
            BattleWaitCdrom();
            BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
        }
    } else if ((frame -= PILLAR_FRAMES) < END_FRAMES) {
        if (frame == 0) {
            BattleEffectRegister(MagicDrawWhiteout);
        }
        if (frame == 2) {
            BattleScreenFlashIn(10);
        }
        if (frame == 19) {
            BattleStartStageFade(0, 1);
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
        }
    } else {
        g_BattleStageHideFlags = 0;
        BattleScreenFlashOut(8);
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
        effect->state = EFFECT_DONE;
    }
    effect->frame++;
}
