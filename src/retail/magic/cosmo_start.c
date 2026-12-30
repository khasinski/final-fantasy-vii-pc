//! PSYQ=3.3 CC1=2.6.3
#include "cosmo.h"
#include "play_sound.h"

#define CHARGE_FRAME 20 // the orb starts to grow above the caster, inside its rings
#define SPARKS_FRAME 50
#define BURST_FRAME 135
#define BEAM_FRAME 140
#define PILLAR_FRAME 170 // the beam has gone out
#define HIT_FRAME 230
#define ATTACK_FRAMES 250

s16 g_MagicTargets;
SVECTOR g_MagicTargetCenter;

// An orb gathers strength above the caster and sends a beam towards the targets, where a pillar of light rises then.
void MagicUpdateAttack(void) {
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    MagicCosmoEffect* child;
    SVECTOR unused[6]; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == CHARGE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRings)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == CHARGE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCharge)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == SPARKS_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparks)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == BURST_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame >= PILLAR_FRAME && effect->frame < PILLAR_FRAME + 30 && effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
        child->pos.vx = g_MagicTargetCenter.vx;
        child->pos.vy = g_MagicTargetCenter.vy;
        child->pos.vz = g_MagicTargetCenter.vz;
    }
    if (effect->frame == BEAM_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        PLAY_SOUND_AT(&child->pos, AKAO_PLAY_SLOT2, 0x182);
    }
    if (effect->frame == PILLAR_FRAME) {
        BattleEffectRegister(MagicDrawFlash);
    }
    if (effect->frame == PILLAR_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos.vx = g_MagicTargetCenter.vx;
        child->pos.vy = g_MagicTargetCenter.vy;
        child->pos.vz = g_MagicTargetCenter.vz;
        PLAY_SOUND_AT(&child->pos, AKAO_PLAY_SLOT2, 0x20D);
        PLAY_SOUND_AT(&child->pos, AKAO_PLAY_SLOT1, 0x25A);
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 12);
        g_BattleMenuLocked = 0;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicCosmoEffect* effect;
    SVECTOR direction;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicTargetCenter);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_HEAD], &effect->pos);
    effect->pos.vy -= 1000;
    direction.vx = g_MagicTargetCenter.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_MagicTargetCenter.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBurstBasis);
    effect->caster = caster;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 16);
    PLAY_SOUND_AT(&effect->pos, AKAO_PLAY_SLOT2, 0x128);
    PLAY_SOUND_AT(&effect->pos, AKAO_PLAY_SLOT1, 0x1AA);
    g_BattleMenuLocked = 1;
}
