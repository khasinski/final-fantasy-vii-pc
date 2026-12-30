//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"
#include "summon_camera.h"

#define PAGE_SIZE 0x8000
#define HITS 10
#define HIT_INTERVAL 9
#define HIT_FRAMES (HITS * HIT_INTERVAL) // shared out among the targets
#define TRAIL_FRAME 30
#define BEAM_DELAY 15 // the beam still points where the weapon does, CHARGE_FRAMES in catastro_sequence.c

typedef struct {
    s16 target;
    s16 hit; // number of the hit, as in g_BattleTargetSlots
} MagicTargetEntry;

extern MATRIX* g_MagicWeaponMatrix;
extern SVECTOR g_MagicWeaponEnd;
MagicCatastroEffect* g_MagicRippleEffect; // never read
s32 g_MagicHitCount;
MagicTargetEntry g_MagicTargetOrder[HITS];
u8 g_MagicPages[2][HOST_PACKETS(PAGE_SIZE)];
SVECTOR g_MagicSceneAngles;
extern s16 g_MagicCameraScript[];

// Runs the phases beside MagicMoveCaster, and keeps the start of the beam at the end of the weapon.
void MagicUpdateSequence(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    MagicCatastroEffect* flare;
    BattleEvent* event;
    s32 frame;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[g_MagicCaster].bones[0].m,
                                g_MagicWeaponMatrix);
    ApplyMatrixSV(g_MagicWeaponMatrix, &g_MagicWeaponEnd, &g_MagicBeamStart);
    g_MagicBeamStart.vx += g_MagicWeaponMatrix->t[0];
    g_MagicBeamStart.vy += g_MagicWeaponMatrix->t[1];
    g_MagicBeamStart.vz += g_MagicWeaponMatrix->t[2];
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < PHASE_DRAW) {
            if (frame == 0) {
                g_BattleStageTint.color.r = 0x40;
                g_BattleStageTint.color.g = 0x10;
                g_BattleStageTint.color.b = 0;
                BattleStartStageFade(0x500, 10);
            }
            if (frame == TRAIL_FRAME) {
                BattleEffectRegister(MagicAddTrail);
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(g_MagicCaster)), 0x18C);
            }
        } else if ((frame -= PHASE_DRAW) < PHASE_JUMP) {
            // jump phase
        } else if ((frame -= PHASE_JUMP) < PHASE_WAIT) {
            if (frame == 0) {
                g_MagicRippleEffect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRipple)];
            }
        } else if ((frame -= PHASE_WAIT) < PHASE_BEAM) {
            if (frame == 0) {
                BattleEffectRegister(MagicUpdateBeam);
                flare = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlare)];
                flare->pos = g_MagicBeamStart;
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicBeamStart), 0x182);
            }
            if (frame == BEAM_DELAY) {
                BattleEffectRegister(MagicShakeScreen);
            }
            if (frame >= BEAM_DELAY) {
                frame -= BEAM_DELAY;
                if (frame % HIT_INTERVAL == HIT_INTERVAL / 2 && g_MagicHitCount < HITS) {
                    event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
                    event->target = g_MagicTargetOrder[g_MagicHitCount].target;
                    event->u.hit = g_MagicTargetOrder[g_MagicHitCount].hit;
                    g_MagicHitCount++;
                }
            }
        } else if ((frame -= PHASE_BEAM) < PHASE_LAND) {
            if (frame == 0) {
                BattleEffectRegister(MagicFadeStage);
            }
        } else if ((frame -= PHASE_LAND) < 10) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(g_MagicCaster)), 0x38);
            }
        } else {
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// The effect flips the pages itself: its frame is the number of the page to use next.
void MagicFlipPage(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;

    g_MagicPrimBuffer = g_MagicPages[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
        g_BattleMenuLocked = 0;
    }
}

// The beam goes from one actor to the next, so the hits have to be sorted by the actor.
void MagicSortTargets(void) {
    s32 target;
    s32 count;
    s32 i;

    count = 0;
    for (target = 0; target < NUM_BATTLE_ACTOR; target++) {
        for (i = 0; i < HITS; i++) {
            if (g_BattleTargetSlots[i] == target) {
                g_MagicTargetOrder[count].target = target;
                g_MagicTargetOrder[count].hit = i;
                count++;
            }
        }
    }
}

void MagicStart(s32 targets, s32 caster) {
    s32 time;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    g_MagicHitTargets = targets;
    g_MagicCaster = caster;
    BattleEntityGetCenter(targets, &g_MagicBeamTarget);
    if (g_MagicBeamTarget.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicSceneAngles.vy = 0x800;
    }
    RotMatrixYXZ(&g_MagicSceneAngles, &g_MagicScene);
    g_MagicScene.t[0] = 0;
    g_MagicScene.t[1] = 0;
    g_MagicScene.t[2] = g_MagicBeamTarget.vz;
    time = HIT_FRAMES / BattleCountSetBits(targets);
    // For each target: first straight to it, then in a bend towards the next.
    g_MagicMoveTime = time;
    g_MagicReachTime = time / 2;
    g_MagicBendTime = time - time / 2;
    MagicSortTargets();
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSequence)].pos = g_MagicBeamTarget; // not read
    BattleEffectRegister(MagicMoveCaster);
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicScene, caster);
    g_BattleMenuLocked = 1;
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
