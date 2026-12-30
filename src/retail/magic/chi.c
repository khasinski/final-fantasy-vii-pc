//! PSYQ=3.3 CC1=2.6.3
#include "chi.h"
#include "hit_draw.h"

#define ATTACK_FRAMES 130
#define TARGET_DISTANCE 1500 // of the caster, from the edge of the target
s16 g_MagicRound;
s16 g_MagicHitDelay;
SVECTOR g_MagicTargetPos; // moved to the place beside the target
SVECTOR g_MagicBeside;    // the same place on the ground
s16 g_MagicTarget;
s16 g_MagicCaster;
s16 g_MagicTargets; // never read, like the center
SVECTOR g_MagicCenter;

// The caster is put beside a target, anywhere around it, before every hit.
void MagicUpdateDash(void) {
    MagicDashEffect* effect = CURRENT_EFFECT;
    BattleEvent* event;
    SVECTOR* targetPos;
    s16 angle;
    s16 distance;

    if (g_BattlePaused) {
        return;
    }
    if (g_MagicRound < ROUND_COUNT && effect->frame == g_MagicRoundFrames[g_MagicRound]) {
        g_MagicCaster = effect->caster;
        g_MagicTarget = g_BattleTargetSlots[g_MagicRound];
        targetPos = MODEL_POS(g_MagicTarget);
        g_MagicTargetPos.vx = targetPos->vx;
        g_MagicTargetPos.vy = targetPos->vy;
        g_MagicTargetPos.vz = targetPos->vz;
        angle = rand() % 4096;
        distance = g_BattleModels[g_MagicTarget].collisionRadius + TARGET_DISTANCE;
        g_MagicBeside.vx = g_MagicTargetPos.vx += (rsin(angle) * distance) >> 12;
        g_MagicBeside.vy = 0;
        g_MagicBeside.vz = g_MagicTargetPos.vz += (rcos(angle) * distance) >> 12;
        MODEL_POS(effect->caster)->vx = g_MagicBeside.vx;
        MODEL_POS(effect->caster)->vy = g_MagicBeside.vy;
        MODEL_POS(effect->caster)->vz = g_MagicBeside.vz;
        MODEL_ROTATION(effect->caster)->vx = 0;
        MODEL_ROTATION(effect->caster)->vy = angle;
        MODEL_ROTATION(effect->caster)->vz = 0;
        g_MagicHitDelay = g_MagicHitFrames[g_MagicRound] - g_MagicRoundFrames[g_MagicRound];
        BattleSpawnTrail(&g_BattleModels[g_MagicCaster].bones[g_BattleModels[g_MagicCaster].boneIndices[PART_HAND]],
                         200, 0x208020, 4, g_MagicRoundFrames[g_MagicRound + 1] - g_MagicRoundFrames[g_MagicRound]);
    }
    if (g_MagicHitDelay > 0 && --g_MagicHitDelay == 0) {
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = g_MagicTarget;
        event->u.hit = g_MagicRound;
        BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget),
                              &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBattleImpact)].pos);
        g_AkaoCmd.opcode = AKAO_PLAY_TWO_SOUNDS;
        g_AkaoCmd.params[0] = BattlePositionToStereoPan(&g_MagicBeside);
        g_AkaoCmd.params[1] = SFX_SHURIKEN_HIT;
        g_AkaoCmd.params[2] = 0x142;
        AkaoExec();
        g_MagicRound++;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDash)].caster = caster;
    g_BattleStageTint.color.b = g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.r = 0x40;
    BattleStartStageFade(0x1000, 10);
}
