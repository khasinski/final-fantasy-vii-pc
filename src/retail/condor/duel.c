//! PSYQ=3.3
#include "combat.h"
#include "notice.h"

void CondorPlayAttackSound(CondorUnit* unit) {
    switch (unit->type) {
    case CONDOR_BARBARIAN:
        CondorPlayUnitSound(CONDOR_SOUND_BARBARIAN, unit->pos.vx);
        break;
    case CONDOR_SHOOTER:
        CondorPlayUnitSound(CONDOR_SOUND_ARROW, unit->pos.vx);
        break;
    case CONDOR_REPAIRER:
    case CONDOR_WORKER:
    case CONDOR_BEAST:
        CondorPlayUnitSound(CONDOR_SOUND_HIT, unit->pos.vx);
        break;
    case CONDOR_WYVERN:
        CondorPlayUnitSound(CONDOR_SOUND_WYVERN, unit->pos.vx);
        break;
    default:
        CondorPlayUnitSound(CONDOR_SOUND_BLOW, unit->pos.vx);
        break;
    }
}

// The first version does not notice when the other one has died in the meantime.
#ifdef RETAIL_JP
#define CONDOR_IS_GONE(unit) 0
#else
#define CONDOR_IS_GONE(unit) ((unit)->flags == 0 || (unit)->deadTimer != 0)
#endif

static inline void CondorShowDuelDamage(CondorUnit* unit, CondorUnit* target) {
    s16 slot;
    s32 damage;

    slot = CondorFreePopup();
    if (slot != CONDOR_NO_POPUP) {
        g_CondorPopups[slot].timer = 1;
        damage = CondorCalcDamage(unit, target);
        g_CondorPopups[slot].value = damage;
        g_CondorPopups[slot].x = target->pos.vx;
        g_CondorPopups[slot].y = target->pos.vy;
        CondorInitPopupDigits(slot, g_CondorPopups[slot].value);
    }
}

// One step of the blow that a unit gives another.
s16 CondorDuel(s32 index, s32 other) {
    CondorUnit* unit;
    CondorUnit* target;
    CondorUnit* weapon;
    s16 slot;
    s16 value; // first the step and then what is left of the points

    unit = &g_CondorUnits[index];
    target = &g_CondorUnits[other];
    value = unit->duelStep;
    switch (value) {
    case CONDOR_DUEL_START:
        unit->anim = CONDOR_ANIM_ATTACK;
        unit->actionFlags |= CONDOR_FIGHTS;
        CondorResetUnitAnim(unit);
        unit->duelStep = CONDOR_DUEL_BLOW;
        CondorPlayAttackSound(unit);
        unit->weapon = CONDOR_NO_UNIT;
        slot = CondorSpawnMark(unit, unit->type);
        if (slot != -1) {
            unit->weapon = slot;
            weapon = &g_CondorUnits[slot];
            weapon->anim = CONDOR_ANIM_BLOW;
            weapon->stepReload = 1;
            weapon->stepTimer = 1;
            weapon->unitClass = index;
            if ((s16)CondorResetUnitAnim(weapon) == 0) {
                weapon->flags = 0;
            }
        }
        break;
    case CONDOR_DUEL_BLOW:
        if (unit->frameTimer == CONDOR_ANIM_OVER) {
            unit->anim = CONDOR_ANIM_STAND;
            CondorResetUnitAnim(unit);
            unit->duelStep = CONDOR_DUEL_HIT;
            if (CONDOR_IS_GONE(target)) {
                unit->duelStep = CONDOR_DUEL_COUNT;
            }
            if (g_CondorSubMode == CONDOR_MODE_DUEL && unit->weapon != CONDOR_NO_UNIT) {
                g_CondorUnits[unit->weapon].flags = 0;
            }
        } else if (g_CondorSubMode == CONDOR_MODE_DUEL && unit->weapon != CONDOR_NO_UNIT) {
            CondorUnit* thrown = &g_CondorUnits[unit->weapon];
            if (thrown->flags != 0) {
                CondorStepUnitAnim(thrown);
            }
        }
        break;
    case CONDOR_DUEL_HIT:
        CondorShowDuelDamage(unit, target);
        target->actionFlags |= CONDOR_FIGHTS;
        if (target->anim != CONDOR_ANIM_ATTACK && target->anim != CONDOR_ANIM_HURT) {
            target->anim = CONDOR_ANIM_HURT;
            CondorResetUnitAnim(target);
            unit->duelStep = CONDOR_DUEL_HURT;
        } else {
            unit->duelStep = CONDOR_DUEL_COUNT;
        }
        break;
    case CONDOR_DUEL_HURT:
        if (target->frameTimer == CONDOR_ANIM_OVER || target->anim != CONDOR_ANIM_HURT) {
            if (target->anim != CONDOR_ANIM_ATTACK && target->anim != CONDOR_ANIM_HURT) {
                target->anim = CONDOR_ANIM_STAND;
                CondorResetUnitAnim(target);
            }
            unit->duelStep = CONDOR_DUEL_COUNT;
        }
        break;
    case CONDOR_DUEL_COUNT:
        unit->duelStep = CONDOR_DUEL_NONE;
        unit->damage = 120;
        unit->anim = CONDOR_ANIM_STAND;
        CondorResetUnitAnim(unit);
        value = target->hp;
        value -= CondorCalcDamage(unit, target);
        if (value < 0) {
            value = 0;
        }
        target->hp = value;
        if (g_CondorCurUnit != -1) {
            CondorDrawUnitHpText();
        }
        if (!CONDOR_IS_GONE(target)) {
            if (value == 0) {
                if (target->type >= CONDOR_ENEMY) {
                    CondorShowNameOf(unit);
                    CondorShowNotice(CONDOR_NOTICE_BEATEN, CONDOR_TEXT_BEATEN, unit - g_CondorUnits);
                }
                if (target == &g_CondorUnits[unit->opponent]) {
                    unit->opponent = CONDOR_NO_UNIT;
                    unit->targetY = 0;
                    unit->targetX = 0;
                    unit->vel.vy = 0;
                    unit->vel.vx = 0;
                    unit->actionFlags &= 0xFF & ~(CONDOR_MOVES | CONDOR_FIGHTS);
                }
                CondorKillUnit(target);
                return CONDOR_DUEL_WON;
            }
            if (target->anim != CONDOR_ANIM_ATTACK && target->anim != CONDOR_ANIM_HURT) {
                target->anim = CONDOR_ANIM_STAND;
#ifdef RETAIL_JP
                CondorResetUnitAnim(unit); // the wrong one
#else
                CondorResetUnitAnim(target);
#endif
            }
            return CONDOR_DUEL_SURVIVED;
        }
        return CONDOR_DUEL_WON;
    }
    return CONDOR_DUEL_GOES_ON;
}

// Goes on with the battle. Opens the menu of the soldier of the duel if the player asked for it and he can fight.
void CondorEndMeleeDuel(s32 index, s32 other) {
    g_CondorSubMode = CONDOR_MODE_BATTLE;
    g_CondorPauseFlag = 0;
    g_CondorUnits[index].duelStep = CONDOR_DUEL_NONE;
    g_CondorUnits[other].duelStep = CONDOR_DUEL_NONE;

    if (g_CondorLeaveAfterDuel == 0) {
        g_CondorCurUnit = g_CondorFocusUnit;
        if (g_CondorUnits[g_CondorFocusUnit].flags != 0 && g_CondorUnits[g_CondorFocusUnit].deadTimer == 0) {
            g_CondorCursorMoved = 0;
            if (CondorCanFight(&g_CondorUnits[g_CondorFocusUnit]) != 0) {
                CondorOpenCommands();
            } else {
                CondorChangeLight(CONDOR_LIGHT_FULL);
            }
        } else {
            CondorChangeLight(CONDOR_LIGHT_FULL);
        }
    } else {
        g_CondorUiState = CONDOR_UI_MAP;
        g_CondorCurUnit = -1;
        CondorChangeLight(CONDOR_LIGHT_FULL);
    }

    g_CondorLeaveAfterDuel = 0;
}
