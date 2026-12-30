//! PSYQ=3.3 CC1=2.6.3
#include "kama.h"

#ifndef SICKLE_COUNT
#define SICKLE_COUNT 6
#define FOR_EACH_SICKLE for (i = 0; i < SICKLE_COUNT; i++)
#define SICKLE_DIRECTION (i % 2 == 0 ? 1 : -1)
#define EFFECT_SCALE 0x1800
#endif

#define CUTS_START 14
#define HIT_FRAME 17
#define ATTACK_FRAMES 40

// The sickles fly in a circle from the caster to the target and back. Of several every other one goes the other way
// round.
void MagicUpdatePath(void) {
    MagicSickleEffect* effect = CURRENT_EFFECT;
    MagicSickleEffect* child;
    SVECTOR unused[3]; // the original reserves this space
    SVECTOR distance;
    MATRIX unusedMatrix; // the original reserves this space
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        FOR_EACH_SICKLE {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            child->pos.vx = effect->pos.vx + rand() % 800 - 400;
            child->pos.vy = effect->pos.vy + rand() % 800 - 400;
            child->pos.vz = effect->pos.vz + rand() % 800 - 400;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSickle)];
            child->pos.vx = (effect->pos.vx + effect->turn.vx) / 2;
            child->pos.vy = (effect->pos.vy + effect->turn.vy) / 2;
            child->pos.vz = (effect->pos.vz + effect->turn.vz) / 2;
            child->turn.vx = 0;
            child->turn.vy = ratan2(effect->turn.vx - effect->pos.vx, effect->turn.vz - effect->pos.vz);
            child->turn.vz = rand() % 1024;
            distance.vx = effect->turn.vx - effect->pos.vx;
            distance.vy = effect->turn.vy - effect->pos.vy;
            distance.vz = effect->turn.vz - effect->pos.vz;
            child->radius =
                SquareRoot0(distance.vx * distance.vx + distance.vy * distance.vy + distance.vz * distance.vz) >> 1;
            child->phase = 0;
            child->phaseStep = SICKLE_DIRECTION;
        }
    }
    if (effect->frame == HIT_FRAME) {
        // Original bug, also below: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleSpawnKeyframeEffectOnUnitScaled(g_BattleHitActor, 9, EFFECT_SCALE);
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= CUTS_START && effect->frame < HIT_FRAME) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
            BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
            child->pos.vx += rand() % 1000 - 500;
            child->pos.vy += rand() % 1000 - 500;
            child->pos.vz += rand() % 1000 - 500;
            child->phaseStep = rand() % 5;
        }
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
