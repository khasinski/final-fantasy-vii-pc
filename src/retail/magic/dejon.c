//! PSYQ=3.3 CC1=2.6.3
// The pillar of coloured light over a ground whose colours go round is the one of heart2.c, with fixed sizes. The
// targets that are hit shrink into it and are gone.
#define GROUND_SCALE 0x2500
#define PILLAR_SCALE 0x3000
#define SPARKLE_FRAMES 27
#define SPARKLE_ANGLE(frame) (((frame) << 11) / SPARKLE_FRAMES)
#include "heart2.c"
#include "dejon.h"

#define ATTACK_FRAMES 30
#define DYING_FRAME 20
#define SPARKLE_RANGE 5000

#include "dejon_dying.c"

void MagicUpdateAttack(void) {
    MagicHeartEffect* effect = CURRENT_EFFECT;
    MagicHeartEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGround)];
        child->pos = g_MagicCenter;
    }
    if (effect->frame >= 0 && effect->frame < ATTACK_FRAMES) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
            child->pos.vx = g_MagicCenter.vx + rand() % (SPARKLE_RANGE * 2) - SPARKLE_RANGE;
            child->pos.vy = -rand() % SPARKLE_RANGE;
            child->pos.vz = g_MagicCenter.vz + rand() % (SPARKLE_RANGE * 2) - SPARKLE_RANGE;
            child->velocity.vx = (g_MagicCenter.vx - child->pos.vx) / SPARKLE_FRAMES;
            child->velocity.vy = -child->pos.vy / SPARKLE_FRAMES;
            child->velocity.vz = (g_MagicCenter.vz - child->pos.vz) / SPARKLE_FRAMES;
            child->scale = rand() % 0xD00 + 0x500;
        }
    }
    if (effect->frame == 2) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos = g_MagicCenter;
        child->pos.vy = 0;
    }
    if (effect->frame == DYING_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargetMask >> i) & 1) {
                if ((g_BattleHitTargetMask >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDying)];
                    child->pos = g_BattleModels[i].rootTrans;
                    child->scale = g_BattleModels[i].scale;
                    child->target = i;
                    child->velocity.vx = (g_MagicCenter.vx - child->pos.vx) / DYING_FRAMES;
                    child->velocity.vy = (g_MagicCenter.vy - child->pos.vy) / DYING_FRAMES;
                    child->velocity.vz = (g_MagicCenter.vz - child->pos.vz) / DYING_FRAMES;
                }
            }
        }
    }
    if (effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
