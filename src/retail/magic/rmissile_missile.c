//! PSYQ=3.3 CC1=2.6.3
#include "rmissile.h"
#include "targets.h"

#include "missile_draw.c"

// Two missiles fly from the caster to the target and go off there.
void MagicUpdateAttack(void) {
    MagicMissileEffect* effect = CURRENT_EFFECT;
    MagicMissileEffect* child;
    SVECTOR rotation; // unused, like the three below: left over, MagicUpdatePath in mizu.c has them for its water
    SVECTOR speed;
    SVECTOR path;
    MATRIX matrix;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 6 && effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMissile)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy - effect->frame * 30;
        child->pos.vz = effect->pos.vz;
        child->yaw = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->drop = MISSILE_DROP;
        BattlePlaySoundAtActor(SFX_MATRA_MAGIC, effect->caster, AKAO_PAN_CENTER);
    }
    if (effect->frame == 50) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == MISSILE_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWhirl)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->velocity.vz;
        child->picture = 0;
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
            child->picture = rand() % 7;
        }
        BattlePlaySoundAtActor(0x176, effect->target, AKAO_PAN_CENTER);
    }
    if (++effect->frame == 60) {
        effect->startFrame = EFFECT_DONE;
    }
}
