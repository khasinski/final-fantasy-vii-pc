//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "deadsef.h"
#include "summon_camera.h"

#define DARK_FRAMES 10
#define LIGHT_FRAME 60
#define SPLIT_FRAME 200 // from here on the shards are drawn in place of the actor
#define WHITE_FRAME 450 // of the shards
#define PULSES 3        // of the actor's colour before he splits

extern s16 g_MagicCameraScript[];
extern MATRIX g_MagicCameraView;

void MagicUpdateSequence(void) {
    MagicEffectSlot* effect = CURRENT_EFFECT;
    s32 frame;
    s32 i;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < SPLIT_FRAME) {
            if (frame == 0) {
                g_BattleStageTint.color.r = 0;
                g_BattleStageTint.color.g = 0;
                g_BattleStageTint.color.b = 0;
                BattleStartStageFade(0x400, DARK_FRAMES);
                g_BattleActorStates[DEAD_ACTOR].flags |= ACTOR_FROZEN;
                BattleEffectRegister(MagicUpdateFlicker);
                g_BattleModels[DEAD_ACTOR].colorR = 0xFF;
                g_BattleModels[DEAD_ACTOR].colorG = 0xFF;
                g_BattleModels[DEAD_ACTOR].colorB = 0xFF;
                g_BattleModels[DEAD_ACTOR].blendAlpha = 0;
            }
            if (frame == LIGHT_FRAME) {
                BattleEffectRegister(MagicAddRays);
                BattleEffectRegister(MagicAddFlashes);
            }
            if (frame == SPLIT_FRAME - 1) {
                MagicSplitActor();
                g_BattleModels[DEAD_ACTOR].specialFlags |= BATTLE_MODEL_INACTIVE;
                g_BattleActorStates[DEAD_ACTOR].flags &= ~ACTOR_FROZEN;
            }
            g_BattleModels[DEAD_ACTOR].blendAlpha =
                ((rsin((frame << 12) * PULSES / SPLIT_FRAME + 0xC00) + 0x1000) / 2 * 2048) >> 12;
        } else if ((frame -= SPLIT_FRAME) < SHARDS_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawShards);
            }
            if (frame == WHITE_FRAME) {
                BattleDetachedRegister(MagicDrawWhite);
            }
        } else {
            g_BattleModels[DEAD_ACTOR].specialFlags =
                (g_BattleModels[DEAD_ACTOR].specialFlags & ~BATTLE_MODEL_INACTIVE) | BATTLE_MODEL_HIDDEN;
            for (i = 0; i < NUM_PARTY; i++) {
                g_BattleModels[i].specialFlags =
                    (g_BattleModels[i].specialFlags & ~BATTLE_MODEL_INACTIVE) | BATTLE_MODEL_HIDDEN;
            }
            g_BattleMenuLocked = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicStart(s32 unusedTargets, s32 unusedCaster) {
    s32 i;

    BattleGetPartPosition(DEAD_ACTOR, FIRST_BONE(DEAD_ACTOR), &g_MagicActorPos);
    g_MagicLight.vx = g_MagicActorPos.vx;
    g_MagicLight.vy = g_MagicActorPos.vy;
    g_MagicCameraView.t[0] = g_MagicActorPos.vx;
    g_MagicCameraView.t[1] = g_MagicActorPos.vy;
    g_MagicLight.vz = g_MagicActorPos.vz;
    g_MagicCameraView.t[2] = g_MagicActorPos.vz;
    BattleEffectRegister(MagicUpdateSequence);
    for (i = 0; i < NUM_PARTY; i++) {
        g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
    }
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicCameraView, 0);
    g_BattleMenuLocked = 1;
    BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, AKAO_PAN_CENTER, 0x2DA, 0x2DB);
}
