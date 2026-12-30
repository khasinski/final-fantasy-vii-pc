//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"

#define DARKEN_FRAMES 4
#define BURST_FRAMES 20
#define ROCKS 10

// The comet falls from behind the caster and strikes the target, which `startFrame` holds, fifteen frames later.
void MagicUpdateTarget(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MagicCometEffect* child;
    VECTOR direction;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame == 0) {
        BattleStartStageFade(2048, DARKEN_FRAMES);
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    }
    frame -= DARKEN_FRAMES;
    if (frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawComet)];
        child->pos.vx = g_BattleModels[g_MagicCaster].rootTrans.vx +
                        ((rsin(g_BattleModels[g_MagicCaster].rootRot.vy) * 2000) >> 12);
        child->pos.vy = -5000;
        child->pos.vz = g_BattleModels[g_MagicCaster].rootTrans.vz +
                        ((rcos(g_BattleModels[g_MagicCaster].rootRot.vy) * 2000) >> 12);
        direction.vx = child->velocity.vx = (effect->pos.vx - child->pos.vx) / COMET_FRAMES;
        direction.vy = child->velocity.vy = -child->pos.vy / COMET_FRAMES;
        direction.vz = child->velocity.vz = (effect->pos.vz - child->pos.vz) / COMET_FRAMES;
        VectorNormal(&direction, &direction);
        child->pos.vx -= (direction.vx * 300) >> 12;
        child->pos.vy -= (direction.vy * 300) >> 12;
        child->pos.vz -= (direction.vz * 300) >> 12;
        BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, AKAO_PAN_CENTER, 0x4C, 0x4D);
    }
    if (frame == COMET_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrater)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
        for (i = 0; i < ROCKS; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            child->pos = effect->pos;
            child->pos.vy = 0;
            child->velocity.vx = rand() % 500 - 250;
            child->velocity.vy = -(rand() % 200 + 300);
            child->velocity.vz = rand() % 500 - 250;
            child->spin[0] = (rand() & 63) - 32;
            child->spin[1] = (rand() & 63) - 32;
            child->spin[2] = (rand() & 63) - 32;
            child->scale = rand() % 3072 + 512;
            child->startFrame = 0;
            child->shape = rand() & 1;
        }
        BattleScreenFlashIn(1);
    }
    if (frame == COMET_FRAMES + 1) {
        BattleScreenFlashOut(8);
    }
    if (frame == COMET_FRAMES) {
        BattleQueueTargetImpact(effect->startFrame);
    }
    if (frame >= COMET_FRAMES && frame < COMET_FRAMES + BURST_FRAMES) {
        for (i = 0; i < 1; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            child->pos.vx = effect->pos.vx + (rand() % 2000 - 1000);
            child->pos.vy = -(rand() % 1000);
            child->pos.vz = effect->pos.vz + (rand() % 2000 - 1000);
        }
    }
    if (frame == COMET_FRAMES + BURST_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
