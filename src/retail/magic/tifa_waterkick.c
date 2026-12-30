//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"

// Waterkick: the kick with its trail, the hit and the sparks.
void MagicTifaWaterkick(void) {
    TifaHitEffect* effect;
    TifaEffect* spawned;
    TifaDrawCtx* ctx;
    s32 i;
    s32 count;
    s32 size;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->hit;
    ctx = TIFA_CTX;
    if (effect->frame == 6) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitBurstA)];
        spawned->hit.pos = effect->pos;
        spawned->hit.pos.vx += rand() % 100 - 50;
        spawned->hit.pos.vy += rand() % 100 - 50;
        spawned->hit.pos.vz += rand() % 100 - 50;
        i = 0x1400; // the size: the registers show that the original has it in the counter of the loops below
        count = rand() % 0x800 + 0x1100;
        spawned->hit.scale = (i * count) >> 12;
        spawned->hit.palette = 1;
        count = rand() % 4 + 6;
        for (i = 0; i < count; i++) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitBurstB)];
            spawned->hit.pos = effect->pos;
            spawned->hit.pos.vx += rand() % 700 - 350;
            spawned->hit.pos.vy += rand() % 700 - 350;
            spawned->hit.pos.vz += rand() % 700 - 350;
            size = 0xDC0;
            spawned->hit.scale = (size * (rand() % 0x500 + 0xA00)) >> 12;
            spawned->hit.palette = 1;
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x125);
    }
    if (effect->frame == 5) {
        ctx->center.vx = 0;
        ctx->center.vy = 200;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_KICKING_FOOT].m, &ctx->center, &g_MagicBurstPos);
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &effect->pos);
        effect->pos.vy = g_MagicBurstPos.vy - 320;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitSparks)];
        spawned->sparks.pos = effect->pos;
        spawned->sparks.size = 50;
        spawned->sparks.speed = 270;
        spawned->sparks.spawnFrames = 3;
        spawned->sparks.spawnCount = 20;
        spawned->sparks.duration = 10;
        spawned->sparks.sparkDuration = 6;
        for (i = SPARK_COUNT - 1; i >= 0; i--) {
            g_MagicSparks[i].active = 0;
        }
    }
    if (effect->frame == 6) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaFlashRing)];
        spawned->blast.pos = effect->pos;
        spawned->blast.scale = spawned->blast.scaleVel = 0xB75;
        spawned->blast.duration = 9;
        spawned->blast.fadeStart = 5;
    }
    if (effect->frame == 8) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaFlashRing)];
        spawned->blast.pos = effect->pos;
        spawned->blast.scale = spawned->blast.scaleVel = 0x898;
        spawned->blast.duration = 7;
        spawned->blast.fadeStart = 3;
    }
    if (effect->frame == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWaterkickTrail)];
        spawned->trail.duration = 7;
        spawned->trail.trail = g_MagicNextTrail;
        MagicNewTrail(20);
        MagicNewTrail(20);
        MagicNewTrail(20);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), 0xE7);
    }
    if (effect->frame == 6) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 16) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
