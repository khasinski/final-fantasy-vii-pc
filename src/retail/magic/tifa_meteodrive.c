//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

// Meteodrive: Tifa turns the target head down and drives it into the ground. First dust at a foot, then a wave,
// bursts and a shaking picture at the impact.
void MagicTifaMeteodrive(void) {
    TifaBlastEffect* effect;
    TifaEffect* spawned;
    s32 radius;
    s32 diameter;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->blast;
    if (effect->frame == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaThrowTarget)];
        spawned->target.target = effect->target;
    }
    if (effect->frame == 36) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTifaChargePos), 0xE7);
    }
    if (effect->frame == 42) {
        i = g_BattleModels[effect->target].collisionRadius + 320; // the size of the wave
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
        spawned->blast.pos = g_MagicTifaChargePos;
        spawned->blast.pos.vy = 0;
        spawned->blast.scale = spawned->blast.scaleVel = (i << 12) / 3600;
        spawned->blast.duration = 10;
        spawned->blast.fadeStart = 6;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTifaChargePos), 0x14);
    }
    if (effect->frame >= 42 && effect->frame < 44) {
        radius = g_BattleModels[effect->target].collisionRadius + 320;
        diameter = radius * 2;
        size = radius >> 1;
        if (size < 320) {
            size = 320;
        }
        for (i = 0; i < 6; i++) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitBurstB)];
            spawned->hit.pos.vx = g_MagicTifaChargePos.vx + rand() % diameter - radius;
            spawned->hit.pos.vy = -(rand() % radius);
            spawned->hit.pos.vz = g_MagicTifaChargePos.vz + rand() % diameter - radius;
            spawned->hit.scale = (size * ((rand() % 0xA00 + 0x800) << 4)) >> 12;
            spawned->hit.palette = 0;
        }
    }
    if (effect->frame == 34) {
        BattleSpawnFootDust(g_MagicCaster);
        MagicSpawnFootSparkles(1);
    }
    if (effect->frame >= 43 && effect->frame < 47) {
        g_BattleWorldView.u.trans.vy = (effect->frame & 1) * 160;
    }
    if (effect->frame == 43) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 47) {
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
