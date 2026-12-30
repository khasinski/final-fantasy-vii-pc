//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "knights.h"
#include "magic/event_files.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 sounds[3];
    s16 pad0A[11];
} HOST_SLOT KnightSequenceEffect;

extern KnightSequenceEffect g_BattleEffectSlots[];
extern SVECTOR g_MagicPlaceAngle;
extern u32* g_MagicKnightFiles[2]; // one is shown while the other is loaded
extern s32 g_MagicKnightSlot;
u8 g_MagicTunnelPrims[2][HOST_PACKETS(0x5A00)];
extern s32 g_MagicTunnelPage;
extern s16 g_MagicKnightsCamera[];

void MagicLoadKnightFile(s32 file, u32* dest) {
    BattleEvent* event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);

    event->u.file = file;
    event->buffer = dest;
}

void MagicPlayDelayedSounds(void) {
    KnightSequenceEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == effect->startFrame) {
            BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, effect->sounds[0]);
            BattleAkaoCommand(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, effect->sounds[1]);
            if (effect->sounds[2] != 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT0, AKAO_PAN_CENTER, effect->sounds[2]);
            }
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicDelaySounds(s16 delay, s16 soundA, s16 soundB, s16 soundC) {
    KnightSequenceEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicPlayDelayedSounds)];

    effect->startFrame = delay;
    effect->sounds[0] = soundA;
    effect->sounds[1] = soundB;
    effect->sounds[2] = soundC;
}

// Odd knights use file and model A, even knights use B. MagicStartKnight waits for the queued read
// and gives the model to the new callback. Only then can we switch slots for the following read.
#define START_KNIGHT(update)                                                                                           \
    MagicStartKnight(                                                                                                  \
        (s32*)g_MagicKnightFiles[g_MagicKnightSlot], &g_MagicKnightModels[g_MagicKnightSlot], (void (*)())update                   \
    );                                                                                                                 \
    g_MagicKnightSlot ^= 1

#define LOAD_KNIGHT(number) \
    MagicLoadKnightFile(EVENT_FILE_KNIGHT2 + (number) - 1, g_MagicKnightFiles[g_MagicKnightSlot])

// Frame numbers below count unpaused updates from effect->frame == 0. Each subtraction starts a new
// phase at zero. Empty phases let the other effects run, and a zero-length phase takes no time.
// BattleEffectRegister places children later in the same pass of BattleEffectUpdate. Each knight
// starts at local frame 0 on the frame shown here. Hit times mark the call to MagicQueueKnightDamage.
void MagicUpdateKnights(void) {
    KnightSequenceEffect* effect;
    s32 frame;
    s32 i;
    s32 extraFallingMask;

    // Keep the draw buffers and view current even when the sequence clock stops.
    g_MagicTunnelDrawn = 0;
    g_MagicTunnelPrim = g_MagicTunnelPrims[g_MagicTunnelPage];
    g_MagicTunnelPage ^= 1;
    effect = CURRENT_EFFECT;
    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;

        // Opening, 0..54. The ground gives way at 15 and the pillar rises at 25.
        if (frame < 5) { // 0..4. Opening delay.
        } else if ((frame -= 5) < 20) {
            if (frame == 10) {
                BattleEffectRegister(MagicUpdatePortal);
                BattleEffectRegister(MagicSpawnDebris);
                MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnFallingTarget);
                extraFallingMask = g_MagicFallingUnits & ~g_MagicTargets;
                if (extraFallingMask != 0) {
                    MagicAnimationRegister(extraFallingMask, 0, 0, MagicSpawnFallingTarget);
                }
                MagicSpawnShake(50, 0, 10, 30);
                BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x2B1);
                BattleAkaoCommand(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, 0x2B2);
                BattleAkaoCommand(AKAO_PLAY_SLOT0, AKAO_PAN_CENTER, 0x2B3);
            }
        } else if ((frame -= 20) < 30) {
            if (frame == 0) {
                BattleEffectRegister(MagicUpdatePillar);
            }
        } else if ((frame -= 30) < 30) {
            // 55..84. Load the scene during the fade, upload at 83, hide the battlefield at 84.
            if (frame == 0) {
                g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
                BattleStartStageFade(0x1000, 30);
            }
            if (frame == 29) {
                g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
                for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
                    if (!((g_MagicFallingUnits >> i) & 1)) {
                        g_BattleModels[i].specialFlags |= BATTLE_MODEL_HIDDEN;
                    }
                }
            }
            if (frame == 0) {
                MagicLoadKnightFile(EVENT_FILE_KNIGHT1, g_MagicKnightFileA);
            }
            if (frame == 28) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(g_MagicKnightFileA, 0, 0, 0);
            }
        } else if ((frame -= 30) < 25) {
            // 85..109. Enter the tunnel and reuse file A for the first knight at 86.
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelA);
                MagicDelaySounds(20, 0x2B4, 0x2B5, 0x2D2);
            }
            if (frame == 1) {
                LOAD_KNIGHT(1);
            }
        } else if ((frame -= 25) < 5) { // 110..114. Let the tunnel open before knight 1.
        } else if ((frame -= 5) < 5) {
            if (frame == 0) {
                // 115. Knight 1 circles in and cuts at 165.
                START_KNIGHT(MagicUpdateFirstKnight);
            }
        } else if ((frame -= 5) < 49) {
            if (frame == 1) {
                LOAD_KNIGHT(2);
            }
        } else if ((frame -= 49) < 0) { // No gap before knight 2.
        } else if ((frame -= 0) < 32) {
            if (frame == 0) {
                // 169. Knight 2 strikes at 219 as he passes the targets.
                START_KNIGHT(MagicUpdateKnight2);
                MagicDelaySounds(20, 0x2B6, 0x2B7, 0);
            }
        } else if ((frame -= 32) < 27) {
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelB);
            }
            if (frame == 1) {
                LOAD_KNIGHT(3);
            }
        } else if ((frame -= 27) < 33) {
            if (frame == 0) {
                // 228. MagicCastKnight3 starts at 254 and hits at 274, after knight 4 has entered.
                START_KNIGHT(MagicUpdateKnight3);
                MagicDelaySounds(5, 0x2B8, 0x2B9, 0x2D3);
            }
        } else if ((frame -= 33) < 11) {
            if (frame == 1) {
                LOAD_KNIGHT(4);
            }
        } else if ((frame -= 11) < 34) {
            if (frame == 0) {
                // 272. Knight 4 hits at 324 on the straight part of his path.
                START_KNIGHT(MagicUpdateKnight4);
                MagicDelaySounds(35, 0x2BA, 0x2BB, 0);
            }
        } else if ((frame -= 34) < 30) {
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelRays);
            }
            if (frame == 1) {
                LOAD_KNIGHT(5);
            }
        } else if ((frame -= 30) < 0) { // No gap before knight 5.
        } else if ((frame -= 0) < 35) {
            if (frame == 0) {
                // 336. Knight 5 hits at 371, one frame before the read for knight 6.
                START_KNIGHT(MagicUpdateKnight5);
                MagicDelaySounds(0, 0x2BC, 0x2BD, 0);
            }
        } else if ((frame -= 35) < 16) {
            if (frame == 1) {
                LOAD_KNIGHT(6);
            }
        } else if ((frame -= 16) < 5) {
            if (frame == 0) {
                // 387. Knight 6 hits at 401 with two slash rings per target.
                START_KNIGHT(MagicUpdateKnight6);
                MagicDelaySounds(0, 0x2BE, 0x2BF, 0);
            }
        } else if ((frame -= 5) < 37) {
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelMist);
            }
            if (frame == 1) {
                LOAD_KNIGHT(7);
            }
        } else if ((frame -= 37) < 6) {
            if (frame == 0) {
                // 429. MagicCastKnight7 flashes at 459, spawns the burst at 469 and hits at 479.
                START_KNIGHT(MagicUpdateKnight7);
                MagicDelaySounds(0, 0x2C0, 0x2C1, 0x2D4);
            }
        } else if ((frame -= 6) < 58) {
            if (frame == 1) {
                LOAD_KNIGHT(8);
            }
        } else if ((frame -= 58) < 7) {
            if (frame == 0) {
                // 493. Knight 8 starts both sword trails at 498 and hits at 519.
                START_KNIGHT(MagicUpdateKnight8);
                MagicDelaySounds(10, 0x2C2, 0x2C3, 0);
            }
        } else if ((frame -= 7) < 36) {
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelPulse);
            }
            if (frame == 1) {
                LOAD_KNIGHT(9);
            }
        } else if ((frame -= 36) < 8) {
            if (frame == 0) {
                // 536. MagicCastKnight9 releases the rocks at 607 and hits at 637, after the knight leaves.
                START_KNIGHT(MagicUpdateKnight9);
                MagicDelaySounds(0, 0x2C4, 0x2C5, 0);
            }
        } else if ((frame -= 8) < 108) {
            if (frame == 1) {
                LOAD_KNIGHT(10);
            }
            if (frame == 0) {
                BattleEffectRegister(MagicStartTunnelCore);
            }
        } else if ((frame -= 108) < 0) { // No gap before knight 10.
        } else if ((frame -= 0) < 9) {
            if (frame == 0) {
                // 652. Knight 10 hits at 703 on his way through the centre of the orbit.
                START_KNIGHT(MagicUpdateKnight10);
                MagicDelaySounds(15, 0x2C6, 0x2C7, 0);
            }
        } else if ((frame -= 9) < 57) {
            if (frame == 1) {
                LOAD_KNIGHT(11);
            }
            if (frame == 0) {
                BattleEffectRegister(MagicStartOutwardRays);
            }
        } else if ((frame -= 57) < 0) { // No gap before knight 11.
        } else if ((frame -= 0) < 10) {
            if (frame == 0) {
                // 718. Knight 11 hits at 774 with two rings per target and one in the scene.
                START_KNIGHT(MagicUpdateKnight11);
                MagicDelaySounds(20, 0x2C8, 0x2C9, 0);
            }
        } else if ((frame -= 10) < 51) {
            if (frame == 1) {
                LOAD_KNIGHT(12);
            }
        } else if ((frame -= 51) < 0) { // No gap before knight 12.
        } else if ((frame -= 0) < 11) {
            if (frame == 0) {
                // 779. Knight 12 hits at 835. His attack ends at 850, leaving 45 frames before Arthur.
                START_KNIGHT(MagicUpdateKnight12);
                MagicDelaySounds(30, 0x2CA, 0x2CB, 0);
            }
        } else if ((frame -= 11) < 60) { // 790..849. Knight 12 finishes his attack.
        } else if ((frame -= 60) < 15) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x2CC);
                BattleAkaoCommand(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, 0x2CD);
                BattleAkaoCommand(AKAO_PLAY_SLOT0, AKAO_PAN_CENTER, 0x2CE);
            }
        } else if ((frame -= 15) < 15) { // 865..879. Delay the read for Arthur.
        } else if ((frame -= 15) < 15) {
            if (frame == 1) {
                LOAD_KNIGHT(13);
            }
        } else if ((frame -= 15) < ARTHUR_RISE_FRAMES) {
            if (frame == 0) {
                // 895. Arthur's eyes flash at 948. The blade lights up at 1005 and hits at 1007.
                START_KNIGHT(MagicUpdateArthur);
                MagicDelaySounds(5, 0x2CF, 0x2D0, 0x2D1);
            }
        } else if ((frame -= ARTHUR_RISE_FRAMES) < ARTHUR_HOLD_FRAMES) {   // 943..960. Hold the sword aloft.
        } else if ((frame -= ARTHUR_HOLD_FRAMES) < ARTHUR_STRIKE_FRAMES) { // 961..1014. Arthur strikes.
        } else if ((frame -= ARTHUR_STRIKE_FRAMES) < 10) {                 // 1015..1024. Keep the stage hidden.
        } else if ((frame -= 10) < 5) {                                    // 1025..1029.
        } else if ((frame -= 5) < 5) {                                     // 1030..1034.
        } else if ((frame -= 5) < 5) {                                     // 1035..1039.
        } else if ((frame -= 5) < 10) {
            if (frame == 0) {
                // 1040. Reveal the stage. MagicDrawShatter draws the falling units in its own
                // ordering table while the dome shakes (1040..1069) and breaks apart (1070..1114).
                g_BattleStageTint.level = 0;
                g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
                for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
                    if (!((g_MagicFallingUnits >> i) & 1)) {
                        g_BattleModels[i].specialFlags = (g_BattleModels[i].specialFlags & ~BATTLE_MODEL_HIDDEN) |
                                                         (g_MagicSavedFlags[i] & BATTLE_MODEL_HIDDEN);
                    }
                }
                BattleEffectRegister(MagicDrawShatter);
            }
        } else if ((frame -= 10) < 10) { // 1050..1059. The dome is shaking.
        } else if ((frame -= 10) < 10) { // 1060..1069.
        } else if ((frame -= 10) < SHARD_FLIGHT_FRAMES) {
            if (frame == 10) {
                BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x2D8);
            }
        } else if ((frame -= SHARD_FLIGHT_FRAMES) < 15) {
            // 1115..1129. Read the final textures at 1116 and send them to VRAM at 1128.
            if (frame == 1) {
                MagicLoadKnightFile(EVENT_FILE_KNIGHT15, g_MagicKnightFileA);
            }
            if (frame == 13) {
                BattleWaitCdrom();
                BattleSetLoadTimToVram(g_MagicKnightFileA, 0, 0, 0);
            }
        } else {
            // 1130. The fade continues after the sequence slot is released.
            BattleDetachedRegister(BattleFadeInAfterSummon);
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// Units sharing a target's X and Z follow it through the portal, even if their heights differ.
// Only the falling animation gets the extra units. The attack mask remains unchanged.
void MagicStart(s32 targetMask, s32 caster) {
    s16 targets = targetMask;
    SVECTOR center;
    s32 targetSlot;
    s32 otherSlot;

    // The file starts with the number and the offsets of its parts, in words: a TIM and three images, each of them a
    // RECT with its pixels behind it.
    BattleSetLoadTimToVram(&g_MagicKnightFileA[g_MagicKnightFileA[1]], 0, 0, 0);
    BattleEnqueueLoadImage((RECT*)&g_MagicKnightFileA[g_MagicKnightFileA[2]],
                           &g_MagicKnightFileA[g_MagicKnightFileA[2] + 2]);
    BattleEnqueueLoadImage((RECT*)&g_MagicKnightFileA[g_MagicKnightFileA[3]],
                           &g_MagicKnightFileA[g_MagicKnightFileA[3] + 2]);
    BattleEnqueueLoadImage((RECT*)&g_MagicKnightFileA[g_MagicKnightFileA[4]],
                           &g_MagicKnightFileA[g_MagicKnightFileA[4] + 2]);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPlaceAngle.vy = 0x800;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    g_MagicPlace.t[2] = center.vz;
    g_MagicFallingUnits = g_MagicTargets;
    g_MagicFollowers = 0;
    for (targetSlot = START_ENEMY; targetSlot < NUM_BATTLE_ACTOR; targetSlot++) {
        g_MagicSavedFlags[targetSlot] = g_BattleModels[targetSlot].specialFlags;
        if (((g_MagicTargets >> targetSlot) & 1) && !((g_MagicFollowers >> targetSlot) & 1)) {
            for (otherSlot = START_ENEMY; otherSlot < NUM_BATTLE_ACTOR; otherSlot++) {
                if (targetSlot != otherSlot &&
                    g_BattleModels[targetSlot].rootTrans.vx == g_BattleModels[otherSlot].rootTrans.vx &&
                    g_BattleModels[targetSlot].rootTrans.vz == g_BattleModels[otherSlot].rootTrans.vz) {
                    g_MagicLeaders[otherSlot] = targetSlot;
                    g_MagicFallingUnits |= 1 << otherSlot;
                    g_MagicFollowers |= 1 << otherSlot;
                }
            }
        }
    }
    BattleEffectRegister(MagicUpdateKnights);
    // camera_knights.c reserves effect slot 99 for the camera script in knights_attack_data.c.
    MagicSpawnCamera(g_MagicKnightsCamera, &g_MagicPlace, caster);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
    // Left from a debugging print.
    ((void (*)())SysNop)(MODEL_POS(4), MODEL_POS(5));
}
