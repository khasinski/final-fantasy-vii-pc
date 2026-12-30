//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

// Meteor Strike: Tifa carries the target up and throws it down;
// a crown, two domes and waves rise where it hits the ground.
void MagicTifaMeteorStrike(void) {
    TifaBlastEffect* effect;
    TifaEffect* spawned;
    s32 size; // of a wave the height above the ground, then the divisor of the scale

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->blast;
    if (effect->frame == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaCarryTarget)];
        spawned->target.target = effect->target;
    }
    if (effect->frame == 9) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTifaChargePos), SFX_ITEM_THROW);
    } else if (effect->frame == 31) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTifaChargePos), 0x21);
    }
    if (effect->frame == 45) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFallShell)];
        size = g_BattleModels[effect->target].collisionRadius + 680;
        if (size > MAX_UNIT_RADIUS) {
            size = MAX_UNIT_RADIUS;
        }
        spawned->blast.scale = effect->scale = size;
        spawned->blast.target = effect->target;
        spawned->blast.duration = 5;
    }
    if (effect->frame == 50) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactDome)];
        spawned->blast.pos = g_MagicTargetHome;
        spawned->blast.pos.vy = 0;
        spawned->blast.scale = spawned->blast.scaleVel = (effect->scale << 12) / 2700;
        spawned->blast.rotY = rand() % 4096;
        spawned->blast.rotYVel = rand() % 180 + 262;
        spawned->blast.clut = 0;
        spawned->blast.duration = 18;
        spawned->blast.fadeStart = 12;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactDome)];
        spawned->blast.pos = g_MagicTargetHome;
        spawned->blast.pos.vy = 0;
        spawned->blast.scale = spawned->blast.scaleVel = (effect->scale << 12) / 3300;
        spawned->blast.rotY = rand() % 4096;
        spawned->blast.rotYVel = -(rand() % 180 + 262);
        spawned->blast.clut = CLUT_ROW; // the next palette
        spawned->blast.duration = 18;
        spawned->blast.fadeStart = 12;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactCrown)];
        spawned->blast.pos = g_MagicTargetHome;
        spawned->blast.pos.vy = 0;
        spawned->blast.scale = spawned->blast.scaleVel = (effect->scale << 12) / 3390;
        spawned->blast.duration = 18;
        spawned->blast.fadeStart = 12;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTargetHome), SFX_BLAST);
    }
    if (effect->frame >= 50 && effect->frame < 61 && (effect->frame & 1)) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwaveDamped)];
        spawned->blast.pos.vx = g_MagicTargetHome.vx;
        spawned->blast.pos.vz = g_MagicTargetHome.vz;
        size = (effect->frame - 50) * (rand() % 55 + 190) + 290;
        spawned->blast.pos.vy = -((effect->scale * size) / 800);
        size = rand() % 300 + 220 + (effect->frame - 50) * (rand() % 25);
        spawned->blast.scale = spawned->blast.scaleVel = ((effect->scale << 12) / size) / 4;
        spawned->blast.rotYVel = 5;
        spawned->blast.duration = 10;
        spawned->blast.fadeStart = 4;
    }
    if (effect->frame == 28 || effect->frame == 58) {
        BattleSpawnFootDust(g_MagicCaster);
        MagicSpawnFootSparkles(1);
        MagicSpawnFootSparkles(0);
    }
    if (effect->frame >= 49 && effect->frame < 57) {
        g_BattleWorldView.u.trans.vy = (effect->frame & 1) * 250;
    }
    if (effect->frame == 55) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 60) {
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
