//! PSYQ=3.3
#include "combat.h"

#define CONDOR_HURT_TIME 40 // area attacks require both a clear flag and an expired timer

static inline void CondorAddPopup(CondorUnit* unit, u8 value) {
    s16 slot;

    slot = CondorFreePopup();
    if (slot != CONDOR_NO_POPUP) {
        g_CondorPopups[slot].timer = 1;
        g_CondorPopups[slot].value = value;
        g_CondorPopups[slot].x = unit->pos.vx;
        g_CondorPopups[slot].y = unit->pos.vy;
        CondorInitPopupDigits(slot, value);
    }
}

// Takes the damage from the points of a unit and lets it fall when none are left.
void CondorApplyDamage(CondorUnit* target) {
    u8 damage;
    s16 remainingHp;

    damage = target->damage;
    target->anim = CONDOR_ANIM_HURT;
    CondorResetUnitAnim(target);
    CondorAddPopup(target, damage);
    remainingHp = target->hp;
    remainingHp -= damage;
    if (remainingHp < 0) {
        remainingHp = 0;
    }
    target->hp = remainingHp;
    if (g_CondorCurUnit != -1) {
        CondorDrawUnitHpText();
    }
    if (remainingHp == 0) {
        CondorKillUnit(target);
    } else {
        CondorPlayUnitSound(CONDOR_SOUND_HIT, target->pos.vx);
    }
}

// Projectiles preserve a running timer. Arrows can hit a hurt enemy,
// while shots at allies skip units with the hurt flag still set.
static inline void CondorProjectileHit(CondorUnit* weapon, CondorUnit* target) {
    target->flags |= CONDOR_UNIT_HURT;
    if (target->hitTimer == 0) {
        target->hitTimer = CONDOR_HURT_TIME;
    }
    target->stepTimer = 0;
    target->damage = CondorCalcDamage(weapon, target);
    CondorApplyDamage(target);
}

// An arrow hurts the first enemy that it meets, and the result is 1. Everything else hurts all that
// are not hurt already, and the result is 0.
s16 CondorHitEnemies(CondorUnit* weapon) {
    CondorUnit* target;
    s16 i;

    CondorFindOverlaps(weapon, CONDOR_ALLIES, CONDOR_FIGHTERS);
    if (g_CondorHitCount == 0) {
        return 0;
    }
    for (i = 0; i < g_CondorHitCount; i++) {
        target = g_CondorHits[i].unit;
        switch (weapon->frame) {
        case CONDOR_FRAME_ARROW:
        case CONDOR_FRAME_ARROW + 1:
            CondorProjectileHit(weapon, target);
            return 1;
        default:
            // Area damage starts a fresh timer. Unlike a projectile,
            // it continues through every eligible overlap.
            if (!(target->flags & CONDOR_UNIT_HURT) && target->hitTimer == 0) {
                target->flags |= CONDOR_UNIT_HURT;
                target->hitTimer = CONDOR_HURT_TIME;
                target->stepTimer = 0;
                target->damage = CondorCalcDamage(weapon, target);
                CondorApplyDamage(target);
            }
            break;
        }
    }
    return 0;
}

// Hurts the first soldier that it touches and that is not hurt already. The result is 1 if there was one.
s16 CondorHitAllies(CondorUnit* weapon) {
    s16 i;
    CondorUnit* target;

    CondorFindOverlaps(weapon, 0, CONDOR_ALLIES);
    if (g_CondorHitCount == 0) {
        return 0;
    }
    for (i = 0; i < g_CondorHitCount; i++) {
        target = g_CondorHits[i].unit;
        if (!(target->flags & CONDOR_UNIT_HURT)) {
            CondorProjectileHit(weapon, target);
            return 1;
        }
    }
    return 0;
}
