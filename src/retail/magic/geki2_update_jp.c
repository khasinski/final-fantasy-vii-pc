//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"
#include "targets.h"
#include "hit_draw.h"

// The first Japanese release. It is a source of its own next to geki2_update.c, because the two attacks share only
// their frame: this one draws other things, at other times and in another order.
#define BREAK_FRAME 5
#define SPREAD_END 20 // until then rocks, stones and dust appear, further and further away
#define SHOCK_FRAME 25
#define IMPACTS_START 26
#define IMPACTS_END 33
#define DUST_START 34
#define DUST_END 43
#define HIT_FRAME 35
#define ATTACK_FRAMES 55

#define IS_TARGET(slot) ((g_MagicTargets >> (slot)) & 1)

void MagicUpdateQuake(void) {
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    MagicQuakeEffect* child;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;
    s16 stoneRadius;
    s16 radius;
    s16 angle;
    s16 i;
    s16 j;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < BREAK_FRAME && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFocus)];
        child->pos.vx = 0;
        child->pos.vy = -800;
        child->pos.vz = 0;
    }
    if (effect->frame == BREAK_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDome)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
    }
    if (effect->frame >= BREAK_FRAME && effect->frame < SPREAD_END && effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = 0;
        child->pos.vy = 0;
        child->pos.vz = 0;
    }
    if (effect->frame >= BREAK_FRAME && effect->frame < SPREAD_END) {
        stoneRadius = effect->frame * 360;
        radius = effect->frame * 360;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
        angle = rand() % 4096;
        child->pos.vx = (rcos(angle) * stoneRadius) >> 12;
        child->pos.vz = (rsin(angle) * stoneRadius) >> 12;
        child->pos.vy = 0;
        child->kind = rand() % 4;
        child->angle = rand() % 4096;
        // A mistake of the original: the loop places the same stone twice.
        child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawStone)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * stoneRadius) >> 12;
            child->pos.vz = (rsin(angle) * stoneRadius) >> 12;
            child->pos.vy = 0;
            child->kind = rand() % 6;
        }
        for (i = 0; i < 4; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
        }
        g_BattleCameraTarget.vy += 32 - effect->frame % 2 * 64;
    }
    if (effect->frame == SHOCK_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (IS_TARGET(i)) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vy = 0;
                for (j = 0; j < 8; j++) {
                    child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawDebris)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    MagicRandomOffset(-200, 100, &child->velocity);
                    child->kind = rand() % 6;
                }
            }
        }
        // A mistake of the original: nothing sets the target, so the slot still holds what another effect left there.
        BattlePlaySoundAtActor(SFX_BLAST, effect->target, AKAO_PAN_CENTER);
    }
    if (effect->frame >= IMPACTS_START && effect->frame < IMPACTS_END) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (IS_TARGET(i)) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vx += rand() % 1200 - 600;
                child->pos.vy += -rand() % 500;
                child->pos.vz += rand() % 1200 - 600;
            }
        }
    }
    if (effect->frame >= DUST_START && effect->frame < DUST_END) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (IS_TARGET(i)) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vx += rand() % 1200 - 600;
                child->pos.vy += rand() % 1200 - 600;
                child->pos.vz += rand() % 1200 - 600;
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
        BattleStartStageFade(0, 16);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
