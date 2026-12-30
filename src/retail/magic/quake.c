//! PSYQ=3.3 CC1=2.6.3

#include "quake.h"
#include "play_sound.h"

#ifdef QUAKE_SHOCKWAVE
#define QUAKE_FRAMES 30
#define QUAKE_SOUND SFX_BLAST
s16 g_MagicFlashLevel;
#else
#define QUAKE_FRAMES 35
#define QUAKE_SOUND 0x14
#endif

// Start the crack at the caster. As it arrives, debris flies up and puffs appear around the target and the camera
// shakes.
void MagicUpdatePath(void) {
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    MagicQuakeEffect* child;
    s16 angle;
    s16 i;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;

#ifdef QUAKE_SHOCKWAVE
    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashLevel, 0, 0);
#endif
    if (!g_BattlePaused) {
#ifdef QUAKE_SHOCKWAVE
        if (effect->frame < 16) {
            g_MagicFlashLevel += 4;
        }
        if (effect->frame >= 15) {
            g_MagicFlashLevel -= 4;
        }
#endif
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateCrack)];
            child->pos.vx = g_MagicPathStart.vx;
            child->pos.vy = 0;
            child->pos.vz = g_MagicPathStart.vz;
            child->velocity.vx = (effect->velocity.vx - g_MagicPathStart.vx) / 10;
            child->velocity.vz = (effect->velocity.vz - g_MagicPathStart.vz) / 10;
            child->velocity.vy = 0;
#ifdef QUAKE_SHOCKWAVE
            PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0x173);
#endif
        }
        if (effect->frame == 10) {
            for (i = 0; i < 8; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
                child->pos.vx = effect->velocity.vx + rand() % 400 - 200;
                child->pos.vz = effect->velocity.vz + rand() % 400 - 200;
                child->pos.vy = 0;
                angle = rand() % 4096;
                child->velocity.vx = (rcos(angle) * 100) >> 12;
                child->velocity.vz = (rsin(angle) * 100) >> 12;
                child->velocity.vy = -rand() % 200 - 100;
                child->picture = rand() % DEBRIS_KINDS;
            }
#ifdef QUAKE_SHOCKWAVE
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
#endif
            PLAY_SOUND(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, QUAKE_SOUND);
        }
        if (effect->frame >= 7 && effect->frame < 14) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
            child->pos.vx = effect->velocity.vx + rand() % 1200 - 600;
            child->pos.vy = effect->velocity.vy + rand() % 1200 - 600;
            child->pos.vz = effect->velocity.vz + rand() % 1200 - 600;
            child->picture = 0;
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawSequence)];
            child->pos.vx = effect->velocity.vx + rand() % 1600 - 800;
            child->pos.vy = effect->velocity.vy + rand() % 1600 - 800;
            child->pos.vz = effect->velocity.vz + rand() % 1600 - 800;
            child->picture = 1;
            g_BattleCameraTarget.vy += 32 - effect->frame % 2 * 64;
        }
        if (effect->frame == 12) {
            BattleQueueTargetImpact(effect->target);
        }
        if (++effect->frame == QUAKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
