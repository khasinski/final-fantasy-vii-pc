//! PSYQ=3.3
#include "combat.h"
#include "line.h"
#include "notice.h"

// What the units do by themselves.

static inline void CondorTurnTo(CondorUnit* unit, CondorUnit* other) {
    unit->flags |= CONDOR_UNIT_DUEL;
    CondorStartLine(unit->pos.vx, unit->pos.vy, other->pos.vx, other->pos.vy);
    unit->vel.vx = g_CondorLineStepX;
    unit->vel.vy = g_CondorLineStepY;
    unit->dir = CondorDirToAngle(&unit->vel);
}

// Starts a fight if the unit has walked into one of the other side.
void CondorCheckMeleeStart(CondorUnit* unit, s32 index) {
    CondorUnit* other;
    s16 hit;
    s32 known;

    hit = -1;
    if (unit->type < CONDOR_ENEMY) {
        if (CondorIsFighter(unit)) {
            hit = CondorFindOverlaps(unit, CONDOR_ALLIES, CONDOR_FIGHTERS);
        }
    } else {
        hit = CondorFindOverlaps(unit, 0, CONDOR_ALLIES);
    }
    if (hit != -1) {
        other = &g_CondorUnits[hit];
        known = (unit->flags | other->flags) & CONDOR_UNIT_DUEL;
        if (CondorIsFighter(unit)) {
            CondorTurnTo(unit, other);
            if (unit->opponent == CONDOR_NO_UNIT) {
                unit->opponent = hit;
            }
        }
        if (CondorIsFighter(other)) {
            CondorTurnTo(other, unit);
            if (other->opponent == CONDOR_NO_UNIT) {
                other->opponent = index;
            }
        }
        if (unit->type < CONDOR_ENEMY) {
            g_CondorFocusUnit = index;
            g_CondorGoal.x = unit->pos.vx;
            g_CondorGoal.y = unit->pos.vy;
            hit = unit - g_CondorUnits;
        } else {
            g_CondorFocusUnit = hit;
            g_CondorGoal.x = other->pos.vx;
            g_CondorGoal.y = other->pos.vy;
            hit = other - g_CondorUnits;
        }
        if (known == 0) {
            CondorShowNotice(CONDOR_NOTICE_FIGHT, CONDOR_TEXT_FIGHT, hit);
        }
    }
}

// The closest soldier around a place in front of the enemy, -1 for none. It looks once in 1 to 8 steps, by the place of
// the enemy in g_CondorUnits.
static inline s16 CondorLookAround(CondorUnit* unit) {
    CondorUnit reach;
    s16 hit;

    if (unit->waitTimer == 0) {
        unit->waitTimer = (unit - g_CondorUnits + 20) & 7;
        if (unit->opponent == CONDOR_NO_UNIT) {
            setVector(&reach.pos, unit->pos.vx, unit->pos.vy - unit->sight * 4, unit->pos.vz);
            reach.width = reach.height = unit->sight * 16;
            hit = CondorFindInReach(&reach, 0, CONDOR_ALLIES);
            if (hit != -1) {
                return hit;
            }
        }
    } else {
        unit->waitTimer--;
    }
    return -1;
}

// The one that has lost the most, -1 if all are well.
static inline s16 CondorFindMostHurt(CondorHit* list, s16 count) {
    CondorHit* hits;
    CondorUnit* unit;
    s16 best;
    s16 most;
    s16 lost;
    s16 i;

    best = -1;
    if (count == 0) {
        return -1;
    }
    g_CondorWoundedCount = 0;
    most = 0;
    hits = list;
    for (i = 0; i < count; hits++, i++) {
        unit = hits->unit;
        lost = unit->maxHp - unit->hp;
        if (lost != 0) {
            g_CondorWounded[g_CondorWoundedCount].unit = unit;
            g_CondorWounded[g_CondorWoundedCount].index = hits->index;
            g_CondorWoundedCount++;
            if (lost >= most) {
                most = lost;
                best = hits->index;
            }
        }
    }
    return best;
}

// Lists the soldiers of the kind that this kind of enemy beats.
static inline s16 CondorFindPrey(CondorUnit* unit, CondorHit* list, s16 count) {
    CondorHit* hits;
    CondorUnit* other;
    s16 type;
    s16 result;
    s16 i;

    if (count == 0) {
        return -1;
    }
    hits = list;
    g_CondorPreyCount = 0;
    result = -1;
    switch (unit->type) {
    case CONDOR_WYVERN:
        type = CONDOR_DEFENDER;
        break;
    case CONDOR_BEAST:
        type = CONDOR_SHOOTER;
        break;
    case CONDOR_BARBARIAN:
        type = CONDOR_ATTACKER;
        break;
    default:
        type = 0;
        break;
    }
    for (i = 0; i < count; i++) {
        other = hits->unit;
        hits++;
        if (other->type == type) {
            g_CondorPrey[g_CondorPreyCount].unit = other;
            g_CondorPrey[g_CondorPreyCount].index = type; // so CondorFindMostHurt gives a kind instead of a number
            g_CondorPreyCount++;
            result = g_CondorPreyCount;
        }
    }
    return result;
}

// Picks whom an enemy goes for, -1 for none.
s16 CondorFindTarget(CondorUnit* unit) {
    s16 hit;
    s16 best;
    s32 place;
    s32 path;

    switch (unit->targeting) {
    case CONDOR_TARGET_CLOSEST:
        hit = CondorLookAround(unit);
        break;
    case CONDOR_TARGET_WEAKEST:
        hit = CondorLookAround(unit);
        if (hit != -1) {
            best = CondorFindMostHurt(g_CondorHits, g_CondorHitCount);
            if (best != -1) {
                hit = best;
            }
        }
        break;
    case CONDOR_TARGET_PREY:
        hit = CondorLookAround(unit);
        if (hit != -1) {
            best = CondorFindPrey(unit, g_CondorHits, g_CondorHitCount);
            if (best != -1) {
                best = CondorFindMostHurt(g_CondorPrey, g_CondorPreyCount);
                if (best != -1) {
                    hit = best;
                }
            } else {
                best = CondorFindMostHurt(g_CondorHits, g_CondorHitCount);
                if (best != -1) {
                    hit = best;
                }
            }
        }
        break;
    case CONDOR_TARGET_LAST_ONE:
        if (g_CondorEnemyCount == 1) {
            unit->actionFlags = CONDOR_MOVES;
            unit->state = CONDOR_WALKS;
            unit->target = CONDOR_NO_UNIT;
            unit->opponent = CONDOR_NO_UNIT;
            unit->targeting = 0;
            place = CONDOR_PATH_PLACE(10, 2);
            path = unit->pathPos >> 8;
            if ((path & 0xF) == 6) {
                place = CONDOR_PATH_PLACE(2, 2);
            }
            unit->pathPos = place;
            CondorAdvancePath(unit);
            hit = -1;
            break;
        }
        CondorCheckMeleeStart(unit, unit - g_CondorUnits);
        hit = CondorLookAround(unit);
        break;
    default:
        hit = -1;
        break;
    }
    return hit;
}

// Forgets what the unit was doing.
static inline void CondorResetUnit(CondorUnit* unit) {
    unit->flags = CONDOR_UNIT_USED;
    unit->state = CONDOR_STANDS;
    unit->actionFlags = 0;
    unit->targetX = 0;
    unit->targetY = 0;
    unit->duelStep = CONDOR_DUEL_NONE;
    unit->damage = 0;
    unit->waitTimer = 0;
    unit->opponent = CONDOR_NO_UNIT;
    unit->target = CONDOR_NO_UNIT;
}

static inline void CondorChase(CondorUnit* unit, s32 target) {
    g_CondorGoal.x = g_CondorUnits[target].pos.vx;
    g_CondorGoal.y = g_CondorUnits[target].pos.vy;
    CondorStartPath(unit);
}

// Goes after the target. The result is its number, -1 when there is none and -2 when it is gone.
static inline s16 CondorFollowTarget(CondorUnit* unit) {
    s32 target;

    target = unit->target;
    if (target != -1) { // always: no target is 0xFF
        if (g_CondorUnits[target].flags != 0) {
            CondorChase(unit, target);
            return target;
        }
        CondorResetUnit(unit);
        return -2;
    }
    return -1;
}

// Goes back to its path, to a point that is still in front of it.
static inline void CondorFindPathAgain(CondorUnit* unit) {
    if (unit->pathPos & 0xFF) {
        unit->pathPos--;
    }
    CondorAdvancePath(unit);
    if (unit->targetY >= unit->pos.vy) {
        CondorAdvancePath(unit);
    }
}

s32 CondorUpdateEnemyUnit(CondorUnit* unit) {
    s16 changed;
    s16 target;
    s32 index;

    if (unit->type == CONDOR_BARBARIAN) {
        if (CondorUpdateShooting(unit) == 1) {
            return 0;
        }
    }
    changed = 0;
    switch (unit->state) {
    case CONDOR_STANDS:
        unit->state = CONDOR_WALKS;
        unit->actionFlags = CONDOR_MOVES;
        if (unit->anim != CONDOR_ANIM_STAND) {
            changed = 1;
            unit->anim = CONDOR_ANIM_STAND;
            unit->actionFlags = 0;
        }
        break;
    case CONDOR_WALKS:
        if (unit->searchTimer == 0) {
            target = CondorFindTarget(unit);
        } else {
            unit->searchTimer--;
            target = -1;
        }
        if (target == -1) {
            if (unit->anim != CONDOR_ANIM_WALK) {
                changed++;
                unit->anim = CONDOR_ANIM_WALK;
                unit->actionFlags |= CONDOR_MOVES;
            }
        } else {
            unit->target = target;
            unit->state = CONDOR_CHASES;
            unit->actionFlags |= CONDOR_FIGHTS;
            CondorChase(unit, target);
        }
        break;
    case CONDOR_SHOOTS:
        unit->actionFlags = CONDOR_FIGHTS;
        break;
    case CONDOR_CHASES:
        if (unit->flags & CONDOR_UNIT_OFF_GROUND) {
            if (unit->target != CONDOR_NO_UNIT) {
                unit->target = CONDOR_NO_UNIT;
                unit->state = CONDOR_WALKS;
                unit->searchTimer = unit->stepReload;
                CondorFindPathAgain(unit);
            }
        } else {
            if (CondorFollowTarget(unit) == -2) {
                CondorFindPathAgain(unit);
            }
        }
        break;
    }
    if (changed != 0) {
        CondorResetUnitAnim(unit);
    }
    index = unit - g_CondorUnits;
    if (unit->targetX | unit->targetY) {
        CondorUpdateUnitMove(unit);
    }
    if (CondorIsFighter(unit)) {
        CondorCheckMeleeStart(unit, index);
    }
    if (unit->navTri >= CONDOR_FORT_TRI && unit->navTri < CONDOR_FORT_TRI_END && g_CondorOutcome == 0) {
        g_CondorOutcome = CONDOR_LOST;
    }
    return 0;
}

void CondorUpdateMachineUnit(CondorUnit* unit) {
    u16 changed;
    s16 idx;

    changed = 0;
    switch (unit->state) {
    case CONDOR_STANDS:
        if (unit->waitTimer != 0) {
            unit->waitTimer--;
        } else {
            changed = 1;
            unit->state = CONDOR_SHOOTS;
            unit->anim = CONDOR_ANIM_ATTACK;
            unit->actionFlags |= CONDOR_FIGHTS;
        }
        break;
    case CONDOR_SHOOTS:
        if (unit->frameTimer == CONDOR_ANIM_OVER) {
            if (unit->damage == 0) {
                idx = CondorSpawnProjectile(unit, CONDOR_MISSILE);
                if (idx != -1) {
                    unit->damage = idx;
                }
            } else if (g_CondorUnits[unit->damage].flags == 0) {
                changed = 1;
                unit->state = CONDOR_WORKS;
                unit->anim = CONDOR_ANIM_LOAD;
                unit->damage = 0;
                unit->waitTimer = unit->recoverTime;
                unit->actionFlags &= ~CONDOR_FIGHTS;
            }
        }
        break;
    case CONDOR_WORKS:
        if (unit->waitTimer != 0) {
            unit->waitTimer--;
        } else {
            changed = 1;
            unit->state = CONDOR_STANDS;
            unit->anim = CONDOR_ANIM_STAND;
            unit->damage = 0;
            unit->waitTimer = unit->reloadTime;
        }
        break;
    }

    if (changed != 0) {
        CondorResetUnitAnim(unit);
    }
}

// Follows the unit that it was sent to, an enemy or a soldier to heal.
static inline void CondorFollowOrder(CondorUnit* unit) {
    s32 target;

    target = unit->target;
    if (target != -1) { // always: no target is 0xFF
        if (unit->state == CONDOR_CHASES || unit->state == CONDOR_GOES_TO_HEAL) {
            if (g_CondorUnits[target].flags != 0) {
                CondorChase(unit, target);
            } else {
                CondorResetUnit(unit);
            }
        }
    }
}

static inline void CondorShowWalk(CondorUnit* unit) {
    unit->anim = CONDOR_ANIM_WALK;
    unit->actionFlags |= CONDOR_MOVES;
}

void CondorUpdateUnitState(CondorUnit* unit) {
    s16 changed;

    changed = 0;
    switch (unit->state) {
    case CONDOR_STANDS:
        if (unit->anim != CONDOR_ANIM_STAND) {
            changed++;
            unit->anim = CONDOR_ANIM_STAND;
            unit->actionFlags = 0;
            unit->opponent = CONDOR_NO_UNIT;
            unit->vel.vx = unit->vel.vy = 0;
            unit->targetX = unit->targetY = 0;
        }
        break;
    case CONDOR_WALKS:
        if (unit->anim != CONDOR_ANIM_WALK) {
            changed++;
            CondorShowWalk(unit);
        }
        break;
    case CONDOR_SHOOTS:
        break;
    case CONDOR_CHASES:
        if (unit->anim != CONDOR_ANIM_WALK) {
            changed++;
            CondorShowWalk(unit);
        }
        CondorFollowOrder(unit);
        break;
    case CONDOR_WORKS:
        if (unit->anim != CONDOR_ANIM_WORK) {
            changed++;
            unit->anim = CONDOR_ANIM_WORK;
            unit->actionFlags |= CONDOR_HEALS;
        }
        break;
    case CONDOR_GOES_TO_HEAL:
        if (unit->anim != CONDOR_ANIM_WALK) {
            changed++;
            CondorShowWalk(unit);
        }
        CondorFollowOrder(unit);
        break;
    }
    if (changed != 0) {
        CondorResetUnitAnim(unit);
    }
}

// Acts on the state of a unit, moves it, and starts a duel if it has met an enemy.
static inline void CondorMoveSoldier(CondorUnit* unit) {
    s32 index;

    CondorUpdateUnitState(unit);
    index = unit - g_CondorUnits;
    if (unit->targetX | unit->targetY) {
        CondorUpdateUnitMove(unit);
    }
    if (CondorIsFighter(unit)) {
        CondorCheckMeleeStart(unit, index);
    }
}

void CondorUpdateFighterUnit(CondorUnit* unit) { CondorMoveSoldier(unit); }

// Throws something at a target. The result is 1 if it did.
s16 CondorShootAt(CondorUnit* unit, s32 index) {
    s16 thrown;
    CondorUnit* target;

    thrown = CondorSpawnProjectile(unit, CONDOR_MISSILE);
    if (thrown != -1) {
        target = &g_CondorUnits[index];
        unit->damage = thrown;
        CondorStartLine(unit->pos.vx, unit->pos.vy, target->pos.vx, target->pos.vy);
        unit->vel.vx = g_CondorLineStepX;
        unit->vel.vy = g_CondorLineStepY;
        unit->dir = CondorDirToAngle(&unit->vel);
        g_CondorUnits[thrown].vel.vx = g_CondorLineStepX;
        g_CondorUnits[thrown].vel.vy = g_CondorLineStepY;
        g_CondorUnits[thrown].angle.vx = 0x400;
        g_CondorUnits[thrown].angle.vy = unit->dir;
        unit->vel.vx = unit->vel.vy = 0;
        unit->targetX = unit->targetY = 0;
        return 1;
    }
    return 0;
}

// Lists the units of the other side that this one can throw at.
static inline void CondorFindInRange(CondorUnit* unit) {
    CondorUnit reach;

    setVector(&reach.pos, unit->pos.vx, unit->pos.vy, unit->pos.vz);
    reach.width = reach.height = unit->range;
    if (unit - g_CondorUnits < CONDOR_ALLIES) {
        CondorFindInReach(&reach, CONDOR_ALLIES, CONDOR_FIGHTERS);
    } else {
        CondorFindInReach(&reach, 0, CONDOR_ALLIES);
    }
}

static inline void CondorShowThrow(CondorUnit* unit) {
    unit->anim = CONDOR_ANIM_ATTACK;
    unit->actionFlags |= CONDOR_HAS_THROWN;
    unit->waitTimer = unit->recoverTime;
    CondorResetUnitAnim(unit);
}

// Throws at the target of the unit if it can be reached. The result is 1 if it did.
s16 CondorShootTarget(CondorUnit* unit) {
    s16 i;

    CondorFindInRange(unit);
    if (g_CondorHitCount != 0) {
        for (i = 0; i < g_CondorHitCount; i++) {
            if (g_CondorHits[i].unit == &g_CondorUnits[unit->target]) {
                if (CondorShootAt(unit, unit->target) == 1) {
                    CondorShowThrow(unit);
                    return 1;
                }
            }
        }
    }
    unit->waitTimer = unit->reloadTime;
    return 0;
}

// Looks for somebody to throw at from where the unit stands. The result is 1 if it did.
s16 CondorShootNearby(CondorUnit* unit) {
    CondorUnit* target;
    s16 i;

    CondorFindInRange(unit);
    if (g_CondorHitCount != 0) {
        for (i = 0; i < g_CondorHitCount; i++) {
            target = g_CondorHits[i].unit;
            if (CondorShootAt(unit, target - g_CondorUnits) == 1) {
                CondorShowThrow(unit);
                return 1;
            }
        }
    }
    unit->waitTimer = unit->reloadTime;
    return 0;
}

// Waits after a throw, then looks for the next target. The result is not 0 while the unit is busy.
s16 CondorUpdateShooting(CondorUnit* unit) {
    s16 busy;

    busy = 0;
    if (unit->actionFlags & CONDOR_HAS_THROWN) {
        if (unit->waitTimer != 0) {
            unit->waitTimer--;
        } else {
            unit->actionFlags &= ~CONDOR_HAS_THROWN;
            CondorResumeMove(unit);
        }
        busy++;
    } else if (unit->target != CONDOR_NO_UNIT) {
        if (unit->waitTimer != 0) {
            unit->waitTimer--;
        } else if (CondorShootTarget(unit) != 0) {
            busy = 1;
        } else {
            unit->targetX = g_CondorUnits[unit->target].pos.vx;
            unit->targetY = g_CondorUnits[unit->target].pos.vy;
            CondorResumeMove(unit);
        }
    } else if (unit->waitTimer != 0) {
        unit->waitTimer--;
    } else if (unit - g_CondorUnits >= CONDOR_ALLIES || unit->state == CONDOR_STANDS) {
        if (CondorShootNearby(unit) == 1) {
            busy = 1;
        }
    }
    return busy;
}

void CondorUpdateShooterUnit(CondorUnit* unit) {
    if (CondorUpdateShooting(unit)) {
        return;
    }
    CondorMoveSoldier(unit);
}

// Heals the unit that it was sent to when it stands next to it.
void CondorHealTarget(CondorUnit* unit) {
    s16 i;
    s16 healed;
    CondorUnit* other;

    if (!(unit->actionFlags & CONDOR_HEALS)) {
        return;
    }
    if (g_CondorUnits[unit->target].flags == 0) {
        unit->actionFlags = 0;
        unit->vel.vx = unit->vel.vy = 0;
        unit->targetX = unit->targetY = 0;
        g_CondorHitCount = 0;
    }
    CondorFindOverlaps(unit, 0, CONDOR_ALLIES - 1);
    healed = 0;
    if (g_CondorHitCount != 0) {
        for (i = 0; i < g_CondorHitCount; i++) {
            other = g_CondorHits[i].unit;
            if (other == &g_CondorUnits[unit->target]) {
                unit->state = CONDOR_WORKS;
                unit->vel.vx = unit->vel.vy = 0;
                unit->targetX = unit->targetY = 0;
                unit->actionFlags &= ~CONDOR_MOVES;
                if (other->hp < other->maxHp) {
                    other->flags |= CONDOR_UNIT_HEALED;
                    unit->stepTimer = unit->recoverTime * unit->stepReload;
                    healed++;
                } else {
                    unit->actionFlags = 0;
                }
            }
        }
    }
    if (healed == 0 && !(unit->actionFlags & CONDOR_MOVES)) {
        unit->actionFlags = 0;
        unit->state = CONDOR_STANDS;
        CondorResetUnitAnim(unit);
    }
}

void CondorUpdateRepairerUnit(CondorUnit* unit) {
    CondorHealTarget(unit);
    CondorMoveSoldier(unit);
}

// Sets a bomb when it was told to.
void CondorUpdateWorkerUnit(CondorUnit* unit) {
    s16 bomb;

    if (unit->state == CONDOR_SETS_BOMB) {
        if (unit->anim != CONDOR_ANIM_WORK) {
            unit->anim = CONDOR_ANIM_WORK;
            CondorResetUnitAnim(unit);
            return;
        }
        if (unit->frameTimer == CONDOR_ANIM_OVER) {
            unit->anim = CONDOR_ANIM_STAND;
            CondorResetUnitAnim(unit);
            unit->state = CONDOR_STANDS;
            bomb = CondorSpawnProjectile(unit, CONDOR_BOMB);
            if (bomb != -1) {
                unit->pathPos = CONDOR_BOMB_IS_SET;
                g_CondorUnits[bomb].angle.vx = 0x180;
                g_CondorUnits[bomb].opponent = unit - g_CondorUnits;
            }
        }
    } else {
        CondorMoveSoldier(unit);
    }
}
