//! PSYQ=3.3 CC1=2.6.3
#define FLIGHT_FRAMES 20
#include "napalm.h"
#include "targets.h"
#include "hit_draw.h"

#define LAUNCH_FRAME 10
#define UPDATE_FRAMES 60

void MagicUpdatePath(void) {
    SVECTOR rotation; // unused, like the three below: left over, MagicUpdatePath in mizu.c has them for its water
    SVECTOR speed;
    SVECTOR path;
    MATRIX matrix;
    MagicNapalmEffect* effect = CURRENT_EFFECT;
    MagicNapalmEffect* child;
    s16 heading;
    s32 turn;
    s16 angle;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame < LAUNCH_FRAME) {
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                angle = rand() % 0x1000;
                child->velocity.vx = rcos(angle) * 80 >> 12;
                child->velocity.vz = rsin(angle) * 80 >> 12;
                child->velocity.vy = -rand() % 80;
                child->type = PUFF_LAUNCH;
            }
        }
        if (effect->frame == 5) {
            heading = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSpark)];
                child->pos.vx = effect->pos.vx;
                child->pos.vy = effect->pos.vy;
                child->pos.vz = effect->pos.vz;
                turn = heading - 300 + i * 600;
                child->velocity.vx = rsin(turn) * 150 >> 12;
                child->velocity.vz = rcos(turn) * 150 >> 12;
                child->velocity.vy = -rand() % 200 - 200;
            }
        }
        if (effect->frame == LAUNCH_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMissile)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
            child->velocity.vy = -300;
            child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        }
        if (effect->frame == 50) {
            BattleQueueTargetImpact(effect->target);
        }
        if (effect->frame == LAUNCH_FRAME + FLIGHT_FRAMES) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawExplosion)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = -300;
            child->pos.vz = effect->velocity.vz;
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
                child->pos.vx = effect->velocity.vx;
                child->pos.vz = effect->velocity.vz;
                child->pos.vy = 0;
                MagicRandomOffset(-250, 100, &child->velocity);
                child->type = rand() % 7;
            }
            BattleStartStageFade(0x1000, 10);
            g_BattleStageTint.color.r = 0x20;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.b = 0;
            BattlePlaySoundAtActor(0x176, effect->target, AKAO_PAN_CENTER);
        }
        effect->frame++;
        if (effect->frame == UPDATE_FRAMES) {
            BattleStartStageFade(0, 10);
            effect->startFrame = EFFECT_DONE;
        }
    }
}
