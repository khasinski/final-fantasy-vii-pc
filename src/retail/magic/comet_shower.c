//! PSYQ=3.3 CC1=2.6.3

#include "cometeo.h"

#define BURST_FRAMES 15
#define ROCKS 5

#define DARKEN_FRAMES 8
#define SHOWER_FRAMES 60
#define COMET_INTERVAL 10
#define FIRST_HIT_FRAME 20 // then a hit every eight frames

// One comet of the shower, from the sky behind the caster down to its own spot.
void MagicUpdateComet(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MagicCometEffect* child;
    VECTOR direction;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawComet)];
        child->pos.vx = g_BattleModels[g_MagicCaster].rootTrans.vx +
                        ((rsin(g_BattleModels[g_MagicCaster].rootRot.vy) * 3000) >> 12);
        child->pos.vy = -6000;
        child->pos.vz = g_BattleModels[g_MagicCaster].rootTrans.vz +
                        ((rcos(g_BattleModels[g_MagicCaster].rootRot.vy) * 3000) >> 12);
        direction.vx = child->velocity.vx = (effect->pos.vx - child->pos.vx) / COMET_FRAMES;
        direction.vy = child->velocity.vy = (effect->pos.vy - child->pos.vy) / COMET_FRAMES;
        direction.vz = child->velocity.vz = (effect->pos.vz - child->pos.vz) / COMET_FRAMES;
        VectorNormal(&direction, &direction);
        child->pos.vx -= (direction.vx * 500) >> 12;
        child->pos.vy -= (direction.vy * 500) >> 12;
        child->pos.vz -= (direction.vz * 500) >> 12;
    }
    if (effect->frame == COMET_FRAMES - 1) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrater)];
        child->pos = effect->pos;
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
            child->scale = rand() % 3584 + 512;
            child->startFrame = 0;
            child->shape = rand() & 1;
        }
    }
    if (effect->frame >= COMET_FRAMES && effect->frame < COMET_FRAMES + BURST_FRAMES) {
        for (i = 0; i < 1; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            child->pos.vx = effect->pos.vx + (rand() % 2560 - 1280);
            child->pos.vy = effect->pos.vy - rand() % 1280;
            child->pos.vz = effect->pos.vz + (rand() % 2560 - 1280);
        }
    }
    if (effect->frame == COMET_FRAMES + BURST_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Darken the stage, drop a comet every ten frames and walk down the hit list.
void MagicUpdateShower(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MagicCometEffect* child;
    BattleEvent* event;
    s32 frame;
    s32 target;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame == 0) {
        BattleStartStageFade(2048, DARKEN_FRAMES);
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    } else {
        frame -= DARKEN_FRAMES;
        if (frame >= 0) {
            if (frame - FIRST_HIT_FRAME >= 0 && ((frame - FIRST_HIT_FRAME) & 7) == 0) {
                target = g_BattleTargetSlots[effect->startFrame];
                if (target != TARGET_LIST_END) {
                    event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
                    event->target = target;
                    event->u.hit = effect->startFrame;
                    effect->startFrame++;
                }
            }
            if (frame < SHOWER_FRAMES) {
                if (frame % COMET_INTERVAL == 0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateComet)];
                    child->pos.vx = g_MagicCenter.vx + rand() % 6000 - 3000;
                    child->pos.vy = 0;
                    child->pos.vz = g_MagicCenter.vz + rand() % 6000 - 3000;
                }
            } else {
                effect->startFrame = EFFECT_DONE;
            }
        }
    }
    effect->frame++;
}
